//---------------------------------------------------------------------------
// charge algorithm, modes and fails (task_cld.txt sections 4, 5, 6)
//---------------------------------------------------------------------------
#include "system.h"
#include "appcfg.h"
#include "ps.h"
#include "chg.h"
//---------------------------------------------------------------------------
#define CHG_TICK_MS 100      // chg_task 10 Hz
#define CHG_P_MIN_V 40.0f    // power mode: I = P / max(Vbat, CHG_P_MIN_V)

static const char* const chg_fail_names[CHG_F_NUM] = {
  "PS ALARM",
  "BAT V HIGH",
  "BAT V LOW",
  "GEN V LOW",
  "GEN V HIGH",
  "GEN F LOW",
  "GEN F HIGH",
  "PS NO LINK"
};

static uint8_t chg_md;
static uint8_t chg_gen_on;
static uint32_t chg_gen_ms;
static uint8_t chg_menu;
static uint8_t chg_fl;
static uint32_t chg_ft[CHG_F_NUM]; // ms, time of fail condition
static uint8_t chg_block;
static uint32_t chg_block_start;

static float chg_iset;
static float chg_pset;
static uint8_t chg_p_recalc;
static float chg_itarget;
static float chg_ips;
static uint32_t chg_ramp_ms;

static uint8_t chg_rdy;
static uint8_t chg_rdy_ev;
static uint32_t chg_rdy_ms;
static uint8_t chg_vsel_prev;
static uint8_t chg_out; // PSU: 1 - output on (Imax), 0 - off (current 0)

//---------------------------------------------------------------------------
static uint8_t chg_psu(void)
{
  return cfg.reg_mode == CFG_REG_PSU;
}

static float chg_vset(void)
{
  if (chg_psu()) return cfg.v_norm;
  return (cfg.v_sel == CFG_VSEL_FULL) ? cfg.v_full : cfg.v_norm;
}

static void chg_start_work(void)
{
  chg_ips = cfg.i_start;
  chg_ramp_ms = 0;
  chg_p_recalc = 1;
  chg_rdy = 0;
  chg_rdy_ms = 0;
}

// generator on / off with confirmation GEN_DET_MS, no link - off at once
static void chg_gen_check(uint8_t link)
{
  uint8_t on;

  if (link == 0)
  {
    chg_gen_on = 0;
    chg_gen_ms = 0;
    return;
  }

  on = (ps_tel.in_v >= GEN_ON_V);
  if (on == chg_gen_on) { chg_gen_ms = 0; return; }

  chg_gen_ms += CHG_TICK_MS;
  if (chg_gen_ms < GEN_DET_MS) return;

  chg_gen_ms = 0;
  chg_gen_on = on;
}

// gen = 1: fails of generator are controlled (WORK); PSU: only PS ALARM, no link is not fail
static uint32_t chg_fail_cond(uint8_t link, uint8_t gen)
{
  uint32_t c;
  float t;

  if (link == 0) return chg_psu() ? 0 : CHG_F_NO_LINK; // telemetry is not valid

  c = 0;

  t =(ps_tel.t_in > ps_tel.t_out) ? ps_tel.t_in : ps_tel.t_out;
  if ( (ps_tel.status & PS_STATUS_ALARM_MASK) || (t > cfg.ps_tmax) ) c |= CHG_F_PS_ALARM;

  if (chg_psu()) return c;

  if (ps_tel.out_v > cfg.bat_vhi) c |= CHG_F_BAT_VHI;
  if (ps_tel.out_v < cfg.bat_vlo) c |= CHG_F_BAT_VLO;

  if (gen == 0) return c;

  if (ps_tel.in_v < cfg.gen_vlo) c |= CHG_F_GEN_VLO;
  if (ps_tel.in_v > cfg.gen_vhi) c |= CHG_F_GEN_VHI;
  if (ps_tel.in_f < cfg.gen_flo) c |= CHG_F_GEN_FLO;
  if (ps_tel.in_f > cfg.gen_fhi) c |= CHG_F_GEN_FHI;

  return c;
}

static uint32_t chg_fail_delay_ms(uint8_t n)
{
  uint16_t s;

  if ( (n == 0) || (n == 7) ) s = cfg.fd_ps;
  else if (n <= 2) s = cfg.fd_bat;
  else s = cfg.fd_gen;

  return (uint32_t) s * 1000;
}

static void chg_fail_check(uint8_t link, uint8_t gen)
{
  uint32_t c;
  uint8_t n;

  if (chg_block)
  {
    if ( (tick_get_count() - chg_block_start) < (uint32_t) FAIL_BLOCK_MS * 1000 )
    {
      for (n = 0; n < CHG_F_NUM; n++) chg_ft[n] = 0;
      return;
    }
    chg_block = 0;
  }

  c = chg_fail_cond(link, gen);

  for (n = 0; n < CHG_F_NUM; n++)
  {
    if (c & (1UL << n))
    {
      chg_ft[n] += CHG_TICK_MS;
      if (chg_ft[n] >= chg_fail_delay_ms(n)) chg_fl |= (1 << n);
    } else
    {
      chg_ft[n] = 0;
    }
  }
}

static void chg_regulate(void)
{
  float v;
  uint8_t tick;

  chg_ramp_ms += CHG_TICK_MS;
  tick = (chg_ramp_ms >= (uint32_t) cfg.ramp_period * 1000);
  if (tick) chg_ramp_ms = 0;

  if (cfg.reg_mode == CFG_REG_P)
  {
    if (chg_p_recalc || tick) // I = P / Vbat, recalculated each RampPeriod
    {
      v = ps_tel.out_v;
      if (v < CHG_P_MIN_V) v = CHG_P_MIN_V;
      chg_itarget = chg_pset / v;
    }
  } else
  {
    chg_itarget = chg_iset;
  }
  chg_p_recalc = 0;

  if (chg_itarget > cfg.i_max) chg_itarget = cfg.i_max;
  if (chg_itarget < 0.0f) chg_itarget = 0.0f;

  if (chg_ips > chg_itarget) chg_ips = chg_itarget; // decrease at once

  if (tick && (chg_ips < chg_itarget)) // increase by steps
  {
    chg_ips += cfg.ramp_step;
    if (chg_ips > chg_itarget) chg_ips = chg_itarget;
  }

  ps_set_online(chg_vset(), chg_ips);
}

static void chg_ready_check(void)
{
  uint32_t lim;
  uint8_t cond;

  if (cfg.v_sel != chg_vsel_prev)
  {
    chg_vsel_prev = cfg.v_sel;
    chg_rdy = 0;
    chg_rdy_ms = 0;
  }

  lim = (uint32_t) cfg.ready_time * 1000;

  if (chg_rdy == 0) cond = (ps_tel.out_i < cfg.i_ready) && (ps_tel.out_v >= chg_vset() - CHG_READY_DV);
  else cond = (ps_tel.out_i > cfg.i_ready + cfg.i_ready_hyst);

  if (cond == 0) { chg_rdy_ms = 0; return; }

  chg_rdy_ms += CHG_TICK_MS;
  if (chg_rdy_ms < lim) return;

  chg_rdy_ms = 0;
  chg_rdy = ! chg_rdy;
  if (chg_rdy) chg_rdy_ev = 1;
}

static void chg_restart(void)
{
  uint8_t n;

  chg_fl = 0;
  for (n = 0; n < CHG_F_NUM; n++) chg_ft[n] = 0;
  chg_block = 1;
  chg_block_start = tick_get_count();
  chg_rdy = 0;
  chg_md = chg_psu() ? CHG_MODE_PSU : CHG_MODE_WAIT; // generator is on - WORK at next tick, ramp from Istart
}

static void chg_task(uint32_t tag)
{
  uint8_t link;

  ps_set_timeout(cfg.ps_timeout * 1000);
  link = ps_link();
  chg_gen_check(link);

  if (chg_psu() == 0) chg_out = 0; // PSU starts with output off

  if (chg_menu) // PS output 0, fails are not controlled
  {
    chg_md = CHG_MODE_MENU;
    chg_fl = 0;
    chg_rdy = 0;
    chg_ips = 0.0f;
    ps_set_online(chg_vset(), 0.0f);
    return;
  }

  if (chg_md == CHG_MODE_MENU) chg_restart();

  if ( (chg_md != CHG_MODE_FAIL) && (chg_psu() != (chg_md == CHG_MODE_PSU)) ) chg_restart(); // RegMode changed by NTS

  switch (chg_md) {
    case CHG_MODE_PSU: {
      chg_rdy = 0;
      chg_fail_check(link, 0);
      if (chg_fl)
      {
        chg_out = 0;
        chg_md = CHG_MODE_FAIL;
        break;
      }

      chg_ips = chg_out ? cfg.i_max : 0.0f; // set points are kept without link, sent at once on link
      ps_set_online(cfg.v_norm, chg_ips);
      break;
    }

    case CHG_MODE_WAIT: {
      chg_rdy = 0;
      if (chg_gen_on == 0) // new charge starts with default set points
      {
        chg_iset = cfg.i_def;
        chg_pset = cfg.p_def;
      }

      chg_fail_check(link, 0);
      if (chg_fl)
      {
        chg_md = CHG_MODE_FAIL;
        break;
      }

      chg_ips = cfg.i_start; // generator appears - PS starts with Istart
      ps_set_online(chg_vset(), chg_ips);

      if (chg_gen_on)
      {
        chg_start_work();
        chg_md = CHG_MODE_WORK;
      }
      break;
    }

    case CHG_MODE_WORK: {
      if (chg_gen_on == 0) // generator is off or link is lost (fail from WAIT)
      {
        chg_rdy = 0;
        chg_ips = cfg.i_start;
        ps_set_online(chg_vset(), chg_ips);
        chg_md = CHG_MODE_WAIT;
        break;
      }

      chg_fail_check(link, 1);
      if (chg_fl)
      {
        chg_rdy = 0;
        chg_md = CHG_MODE_FAIL;
        break;
      }

      chg_regulate();
      chg_ready_check();
      break;
    }

    case CHG_MODE_FAIL: {
      chg_fail_check(link, chg_gen_on); // count of fails can grow
      chg_ips = ( chg_psu() || (chg_fl & CHG_F_BAT_VHI) ) ? 0.0f : cfg.i_start;
      ps_set_online(cfg.v_norm, chg_ips);
      break;
    }

    default: {
      chg_md = CHG_MODE_WAIT;
      break;
    }
  }
}

//---------------------------------------------------------------------------
uint8_t chg_mode(void)
{
  return chg_md;
}

uint8_t chg_gen(void)
{
  return chg_gen_on;
}

uint8_t chg_fails(void)
{
  return chg_fl;
}

uint8_t chg_fail_count(void)
{
  uint8_t n;
  uint8_t cnt;

  cnt = 0;
  for (n = 0; n < CHG_F_NUM; n++) if (chg_fl & (1 << n)) cnt++;
  return cnt;
}

const char* chg_fail_text(void)
{
  uint8_t n;

  if (chg_fl & CHG_F_NO_LINK) return chg_fail_names[CHG_F_NUM - 1];
  for (n = 0; n < CHG_F_NUM; n++) if (chg_fl & (1 << n)) return chg_fail_names[n];
  return "";
}

void chg_fail_reset(void)
{
  if (chg_md != CHG_MODE_FAIL) return;
  chg_restart();
}

void chg_set_menu(uint8_t on)
{
  chg_menu = on;
}

uint8_t chg_ready(void)
{
  return chg_rdy;
}

uint8_t chg_ready_event(void)
{
  uint8_t ev;

  ev = chg_rdy_ev;
  chg_rdy_ev = 0;
  return ev;
}

float chg_get_iset(void)
{
  return chg_iset;
}

float chg_get_pset(void)
{
  return chg_pset;
}

void chg_set_iset(float i)
{
  chg_iset = i;
}

void chg_set_pset(float p)
{
  chg_pset = p;
  chg_p_recalc = 1;
}

float chg_get_ips(void)
{
  return chg_ips;
}

float chg_get_vset(void)
{
  return chg_vset();
}

uint8_t chg_get_out(void)
{
  return chg_out;
}

void chg_toggle_out(void)
{
  if (chg_md != CHG_MODE_PSU) return;
  chg_out = ! chg_out;
}

void chg_init(void)
{
  chg_md = chg_psu() ? CHG_MODE_PSU : CHG_MODE_WAIT;
  chg_block = 1; // time for PS to answer after power on
  chg_block_start = tick_get_count();
  chg_iset = cfg.i_def;
  chg_pset = cfg.p_def;
  chg_vsel_prev = cfg.v_sel;
  st_add_task(chg_task, SYS_STF_10Hz);
}

//---------------------------------------------------------------------------
