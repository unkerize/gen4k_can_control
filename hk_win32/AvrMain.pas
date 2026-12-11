//
// avr_main
unit AvrMain;
interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  ComUtil, av_con, StdCtrls, ComCtrls, ExtCtrls, hdUtils, Grids;
//----------------------------------------------------------------------------
type
  TCanRx = packed record
    id:longword;
    rx_timestamp:word;
    id_type:byte;
    rx_frame_type:byte;
    data_len:byte;
    error_state_indy:byte;
    bit_rate_switch:byte;
    fd_format:byte;
    rx_filter_indx:byte;
    is_filter_match:byte;

    buf:array[0..7] of byte;
end;


//type
//  TCanPack = packed record
//  header:TCanRxHeader;
//  rx_buf: packed array[0..7] of byte;
//  trig:byte;
//end;

type
  TInvMonitor = record
    run_mode:byte;

    grid_voltage:single;
    inv_voltage:single;
    inv_current:single;

    bat_voltage:single;
    charge_current:single;
    load_current:single;

    temp1:byte;
    temp2:byte;

    power:word;

    warn_flags:byte;
    off_grid_freq:byte;

    fault1:byte;
    fault2:byte;
    fault3:byte;
end;

type
  TMonitor = record
    invMonitor:TInvMonitor;

    value:array[0..1] of single;
    adc_buf:array[0..1] of smallint;

    invr_rx_conn:byte;
    invr_tx_err_cnt:byte;
    invr_tx_fail:byte;

    res3:byte;
  end;


type
  TInvCfg = record
    ac_overvoltage_protection:single;  //220..258 [258]
    ac_undervoltage_protection:single; //182..220 [182]

    ac_overvoltage_alarm:single;  //220..258 [253]
    ac_undervoltage_alarm:single; //182..220 [187]

    bat_charge_voltage:single;  //20..30 [24]
    bat_charge_current:single;  //5..100 [5]
    bat_load_current:single;    //5..100 [5]

    bat_overvoltage_protection:single;  //20..30.5 [30.5]
    bat_undervoltage_protection:single; //19.5..30 [19.5]

    bat_overvoltage_alarm:single;  //20..30 [30]
    bat_undervoltage_alarm:single; //20..30 [20]
end;

type
  TSysCfg = record
    bat_empty_v:single;  //20..30 [30]
    bat_full_v:single;   //20..30 [20]

    auto_start:byte;
    sound_on:byte;
end;


type
  TCfg = record
  invCfg:TInvCfg;
  sys_cfg:TSysCfg;

  crc:word;
end;

type
  TInvParam = record
    indx:word;
    state:word;
    value:array[0..1] of single;
  end;


type
  TForm1 = class(TForm)
    Label1: TLabel;
    Label2: TLabel;
    Label3: TLabel;
    Label4: TLabel;

    Button1: TButton;
    Button2: TButton;
    Button3: TButton;

    CheckBox1: TCheckBox;
    CheckBox2: TCheckBox;
    CheckBox3: TCheckBox;

    Edit1: TEdit;
    ComboBox1: TComboBox;

    StatusBar1: TStatusBar;
    PageControl1: TPageControl;
    TabSheet1: TTabSheet;
    TabSheet2: TTabSheet;
    TabSheet3: TTabSheet;
    Memo1: TMemo;
    Button8: TButton;
    CheckBox6: TCheckBox;
    Bevel1: TBevel;
    Label13: TLabel;
    Label9: TLabel;
    Label10: TLabel;
    Label11: TLabel;
    Label12: TLabel;
    Label14: TLabel;
    Label15: TLabel;
    Label16: TLabel;
    Label17: TLabel;
    Label18: TLabel;
    Label19: TLabel;
    Label20: TLabel;
    Label21: TLabel;
    Label22: TLabel;
    Label23: TLabel;
    Label25: TLabel;
    Label26: TLabel;
    Label27: TLabel;
    Label28: TLabel;
    Label29: TLabel;
    Label30: TLabel;
    Label31: TLabel;
    Label32: TLabel;
    Label33: TLabel;
    Label34: TLabel;
    Label35: TLabel;
    Label36: TLabel;
    Label37: TLabel;
    Label38: TLabel;
    Label39: TLabel;
    Label40: TLabel;
    CheckBox5: TCheckBox;
    Button6: TButton;
    Bevel2: TBevel;
    Label41: TLabel;
    Label42: TLabel;
    Label43: TLabel;
    Edit2: TEdit;
    Edit3: TEdit;
    Label44: TLabel;
    Label45: TLabel;
    Edit4: TEdit;
    Edit5: TEdit;
    Label46: TLabel;
    Edit6: TEdit;
    Label47: TLabel;
    Edit7: TEdit;
    Label48: TLabel;
    Edit8: TEdit;
    Label5: TLabel;
    Label6: TLabel;
    Edit9: TEdit;
    Edit10: TEdit;
    Label7: TLabel;
    Label8: TLabel;
    Edit11: TEdit;
    Edit12: TEdit;
    Button5: TButton;
    Button7: TButton;
    Button9: TButton;
    Label49: TLabel;
    Bevel3: TBevel;
    Button4: TButton;
    RadioGroup1: TRadioGroup;
    Label24: TLabel;
    Bevel4: TBevel;
    Label50: TLabel;
    Label51: TLabel;
    Button10: TButton;
    Button11: TButton;
    Button12: TButton;
    RadioGroup2: TRadioGroup;
    Button13: TButton;
    Button14: TButton;
    Button15: TButton;
    Label52: TLabel;
    Bevel5: TBevel;
    Label53: TLabel;
    Label54: TLabel;
    Edit13: TEdit;
    Edit14: TEdit;
    Label55: TLabel;
    CheckBox4: TCheckBox;
    Label56: TLabel;
    Label57: TLabel;
    Button16: TButton;
    Bevel6: TBevel;
    Button17: TButton;
    Button18: TButton;
    Button19: TButton;
    Button20: TButton;
    Label58: TLabel;
    Bevel7: TBevel;
    Bevel8: TBevel;
    Label59: TLabel;
    Label60: TLabel;
    Label61: TLabel;
    Label62: TLabel;
    Label63: TLabel;
    Label64: TLabel;
    Label65: TLabel;
    Label66: TLabel;
    Label67: TLabel;
    Bevel9: TBevel;
    Label68: TLabel;
    Label69: TLabel;
    Label70: TLabel;
    Label71: TLabel;
    CheckBox7: TCheckBox;
    Label72: TLabel;
    Label73: TLabel;
    Label74: TLabel;
    Label75: TLabel;
    Label76: TLabel;
    Label77: TLabel;



    procedure FormCreate(Sender: TObject);
    procedure FormDestroy(Sender: TObject);

    procedure Button1Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure CheckBox3Click(Sender: TObject);
    procedure Button3Click(Sender: TObject);
    procedure Button6Click(Sender: TObject);
    procedure Button4Click(Sender: TObject);
    procedure Button8Click(Sender: TObject);
    procedure Button5Click(Sender: TObject);
    procedure Button7Click(Sender: TObject);
    procedure Button9Click(Sender: TObject);
    procedure Button10Click(Sender: TObject);
    procedure Button11Click(Sender: TObject);
    procedure Button12Click(Sender: TObject);
    procedure Button13Click(Sender: TObject);
    procedure Button14Click(Sender: TObject);
    procedure Button15Click(Sender: TObject);
    procedure Button16Click(Sender: TObject);
    procedure Button17Click(Sender: TObject);
    procedure Button18Click(Sender: TObject);
    procedure Button19Click(Sender: TObject);
    procedure Button20Click(Sender: TObject);
  public
    Avr:TAvr;

  private
    //-------------------------------------------------------
    can_pack_cnt:longint;

  public
    { Public declarations }
  end;

const
  ADC_CHAN_NUM = 1;

var
  Form1: TForm1;

implementation
{$R *.DFM}

const

  INV_CMD_SET_CONTROL = 1;
  INV_CMD_SET_MODE    = 2;
  INV_CMD_SET_SWITCH  = 3;
  INV_CMD_SET_FREQ    = 4;
  INV_CMD_SET_AC_NORM = 5;
  INV_CMD_SET_CHRG    = 6;
  INV_CMD_SET_DISCHRG   = 7;
  INV_CMD_SET_AC_PROTEC = 8;
  INV_CMD_SET_AC_ALARM  = 9;
  INV_CMD_SET_DC_PROTEC = 10;
  INV_CMD_SET_DC_ALARM  = 11;

//--------------------------------------------------------------------------
// Form Create/Detsroy
//--------------------------------------------------------------------------


procedure TForm1.FormCreate(Sender: TObject);
begin
//  Label24.Caption := IntToHex($12345678,8);

  can_pack_cnt := 0;
  Memo1.Clear;
  //------------------------------------------------------------------------
  // Create and Init AVR device
  //------------------------------------------------------------------------
  Avr :=  TAvr.Create;

//SetThreadPriority
//  SetThreadPriority

  Avr.PortOpen   := Button1;
  Avr.PortClose  := Button2;
  Avr.lostButton := Button3;

  Avr.Ready := CheckBox1;
  Avr.Act   := CheckBox2;
  Avr.Ring  := CheckBox3;

  Avr.ComList := ComboBox1;

  Avr.Addr := Edit1;
  Avr.ppsLabel := Label4;
  Avr.StatusBar := StatusBar1;
  //------------------------------------------------------------------------

  Avr.Init(6);

  Label76.Caption := inttostr(sizeof(TMonitor));

//  Avr.TxRx := true;
end;
//--------------------------------------------------------------------------
procedure TForm1.FormDestroy(Sender: TObject);
begin
  Avr.Free;
end;
//--------------------------------------------------------------------------
procedure TForm1.Button1Click(Sender: TObject);
begin
  Avr.Open;
end;
//--------------------------------------------------------------------------
procedure TForm1.Button2Click(Sender: TObject);   // Reset Lost packs
begin
  Avr.Close;
end;
//--------------------------------------------------------------------------
procedure TForm1.Button3Click(Sender: TObject);
begin
  Avr.Lost;
end;
//--------------------------------------------------------------------------
procedure TForm1.CheckBox3Click(Sender: TObject); // Online Monitor
begin
  if not CheckBox3.Checked then exit;

  repeat
    if CheckBox5.Checked then Button6Click(self);

//    if CheckBox4.Checked then Button4Click(self);
//    Button4Click(self);

    if CheckBox6.Checked then Button8Click(self);


    Application.ProcessMessages;
  until (not CheckBox3.Checked) or Application.Terminated;
end;
//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
// Signature
//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
//
//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

const run_mode_list:array[0..5] of string =
(
  'Init', 'StandBy', 'Grid-Charging', 'Grid-DisCharging', 'Inverter', 'Fault'
);

procedure TForm1.Button6Click(Sender: TObject);
var
  monitor:TMonitor;
  s:string;
begin
  if not Avr.TxPack(2,2,sizeof(TMonitor)) then exit;
  move(Avr.rxDataBuf[0], monitor, sizeof(TMonitor));

  Label10.Caption := inttostr(monitor.invMonitor.run_mode);

  if monitor.invMonitor.run_mode < 6 then
   begin
     Label55.Caption := run_mode_list[monitor.invMonitor.run_mode];
   end;

  str(monitor.invMonitor.grid_voltage:0:1, s);
  Label12.Caption := s;

  str(monitor.invMonitor.inv_voltage:0:1, s);
  Label15.Caption := s;

  str(monitor.invMonitor.inv_current:0:1, s);
  Label17.Caption := s;

  str(monitor.invMonitor.bat_voltage:0:1, s);
  Label19.Caption := s;

  str(monitor.invMonitor.charge_current:0:1, s);
  Label21.Caption := s;

  str(monitor.invMonitor.load_current:0:1, s);
  Label23.Caption := s;

  Label26.Caption := inttostr(monitor.invMonitor.temp1);
  Label28.Caption := inttostr(monitor.invMonitor.temp2);
  Label30.Caption := inttostr(monitor.invMonitor.power);

  Label32.Caption := inttostr(monitor.invMonitor.warn_flags);
  Label34.Caption := inttostr(monitor.invMonitor.off_grid_freq);

  Label36.Caption := inttostr(monitor.invMonitor.fault1);
  Label38.Caption := inttostr(monitor.invMonitor.fault2);
  Label40.Caption := inttostr(monitor.invMonitor.fault3);
  //-------------
  Label51.Caption := inttostr(monitor.invr_rx_conn);
  Label69.Caption := inttostr(monitor.invr_tx_err_cnt);
  Label71.Caption := inttostr(monitor.invr_tx_fail);
  //-------------
  //ADC/VIn
  Label73.Caption := inttostr(monitor.adc_buf[0]);

  str(monitor.value[0]:0:1, s);
  Label75.Caption := s;

end;

procedure TForm1.Button4Click(Sender: TObject);
var
  params:TInvParam;
begin
  params.indx := INV_CMD_SET_CONTROL;
  params.state := 1; //ON

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;




procedure TForm1.Button8Click(Sender: TObject);
var
  CanPack:TCanRx;
  s:string;
  i:integer;
begin
  if not Avr.TxPack(7, 2, 2) then exit;

  if Avr.rxDataBuf[0] = 0 then exit;

  if not Avr.TxPack(8, 2, sizeof(TCanRx)) then exit;

  move(Avr.rxDataBuf[0], CanPack, sizeof(TCanRx));

  Memo1.Lines.Add('----------------------------');
  Memo1.Lines.Add('0x'+IntToHex(CanPack.id,8)+' | '+inttostr(CanPack.data_len));
  s := '';
  for i := 0 to 7 do
   begin
     s := s + '0x'+ IntToHex(CanPack.buf[i], 2) + ' | ';
   end;
  Memo1.Lines.Add(s);

  can_pack_cnt := can_pack_cnt + 1;

  Label57.Caption := inttostr(can_pack_cnt);
end;

procedure TForm1.Button5Click(Sender: TObject);
var
  cfg:TCfg;
  s:string;
begin
  if not Avr.TxPack(3,2,sizeof(TCfg)) then exit;
  move(Avr.rxDataBuf[0], cfg, sizeof(TCfg));

  str(cfg.invCfg.ac_overvoltage_protection:0:1, s);
  Edit2.Text := s;

  str(cfg.invCfg.ac_undervoltage_protection:0:1, s);
  Edit3.Text := s;

  str(cfg.invCfg.ac_overvoltage_alarm:0:1, s);
  Edit4.Text := s;

  str(cfg.invCfg.ac_undervoltage_alarm:0:1, s);
  Edit5.Text := s;

  str(cfg.invCfg.bat_charge_voltage:0:1, s);
  Edit6.Text := s;

  str(cfg.invCfg.bat_charge_current:0:1, s);
  Edit7.Text := s;

  str(cfg.invCfg.bat_load_current:0:1, s);
  Edit8.Text := s;

  str(cfg.invCfg.bat_overvoltage_protection:0:1, s);
  Edit9.Text := s;

  str(cfg.invCfg.bat_undervoltage_protection:0:1, s);
  Edit10.Text := s;

  str(cfg.invCfg.bat_overvoltage_alarm:0:1, s);
  Edit11.Text := s;

  str(cfg.invCfg.bat_undervoltage_alarm:0:1, s);
  Edit12.Text := s;

  //sys+_cfg
  str(cfg.sys_cfg.bat_empty_v:0:1, s);
  Edit13.Text := s;
  str(cfg.sys_cfg.bat_full_v:0:1, s);
  Edit14.Text := s;

  CheckBox4.Checked := (cfg.sys_cfg.auto_start = 1);
  CheckBox7.Checked := (cfg.sys_cfg.sound_on = 1);
end;

procedure TForm1.Button7Click(Sender: TObject);
var
  cfg:TCfg;
  cod:integer;
begin
  val(Edit2.Text, cfg.invCfg.ac_overvoltage_protection, cod);
  val(Edit3.Text, cfg.invCfg.ac_undervoltage_protection, cod);
  val(Edit4.Text, cfg.invCfg.ac_overvoltage_alarm, cod);
  val(Edit5.Text, cfg.invCfg.ac_undervoltage_alarm, cod);

  val(Edit6.Text, cfg.invCfg.bat_charge_voltage, cod);
  val(Edit7.Text, cfg.invCfg.bat_charge_current, cod);
  val(Edit8.Text, cfg.invCfg.bat_load_current, cod);

  val(Edit9.Text, cfg.invCfg.bat_overvoltage_protection, cod);
  val(Edit10.Text, cfg.invCfg.bat_undervoltage_protection, cod);
  val(Edit11.Text, cfg.invCfg.bat_overvoltage_alarm, cod);
  val(Edit12.Text, cfg.invCfg.bat_undervoltage_alarm, cod);

  //sys+_cfg
  val(Edit13.Text, cfg.sys_cfg.bat_empty_v, cod);
  val(Edit14.Text, cfg.sys_cfg.bat_full_v, cod);

  cfg.sys_cfg.auto_start := 0;
  if CheckBox4.Checked then cfg.sys_cfg.auto_start := 1;

  cfg.sys_cfg.sound_on := 0;
  if CheckBox7.Checked then cfg.sys_cfg.sound_on := 1;

  move(cfg, Avr.txDataBuf[0], sizeof(TCfg));
  if not Avr.TxPack(4,sizeof(TCfg), 2) then exit;
end;

procedure TForm1.Button9Click(Sender: TObject);
begin
  if not Avr.TxPack(5,2, 2) then exit;
end;

procedure TForm1.Button10Click(Sender: TObject);
var
  params:TInvParam;
begin
  params.indx := INV_CMD_SET_CONTROL;
  params.state := 0; //OFF

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button11Click(Sender: TObject);
var
  params:TInvParam;
begin
  params.indx := INV_CMD_SET_CONTROL;
  params.state := 2; //RESET

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button12Click(Sender: TObject);
var
  params:TInvParam;
begin
  params.indx := INV_CMD_SET_MODE;
  params.state := RadioGroup1.ItemIndex; //0:grid-chrg, 1-grid-dischrg

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button13Click(Sender: TObject);
var
  params:TInvParam;
begin
  params.indx := INV_CMD_SET_SWITCH;
  params.state := RadioGroup2.ItemIndex; //switch

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;


procedure TForm1.Button14Click(Sender: TObject);
var
  params:TInvParam;
  cod:integer;
begin
  params.indx := INV_CMD_SET_CHRG;

  val(Edit6.Text, params.value[0], cod);
  val(Edit7.Text, params.value[1], cod);

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;


procedure TForm1.Button15Click(Sender: TObject);
var
  params:TInvParam;
  cod:integer;
begin
  params.indx := INV_CMD_SET_DISCHRG;

  val(Edit8.Text, params.value[0], cod);

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button16Click(Sender: TObject);
begin
  can_pack_cnt := 0;
  Label57.Caption := inttostr(can_pack_cnt);
end;

procedure TForm1.Button17Click(Sender: TObject);
var
  params:TInvParam;
  cod:integer;
begin
  params.indx := INV_CMD_SET_AC_PROTEC;

  val(Edit2.Text, params.value[0], cod);
  val(Edit3.Text, params.value[1], cod);

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button18Click(Sender: TObject);
var
  params:TInvParam;
  cod:integer;
begin
  params.indx := INV_CMD_SET_AC_ALARM;

  val(Edit4.Text, params.value[0], cod);
  val(Edit5.Text, params.value[1], cod);

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button19Click(Sender: TObject);
var
  params:TInvParam;
  cod:integer;
begin
  params.indx := INV_CMD_SET_DC_PROTEC;

  val(Edit9.Text, params.value[0], cod);
  val(Edit10.Text, params.value[1], cod);

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

procedure TForm1.Button20Click(Sender: TObject);
var
  params:TInvParam;
  cod:integer;
begin
  params.indx := INV_CMD_SET_DC_ALARM;

  val(Edit11.Text, params.value[0], cod);
  val(Edit12.Text, params.value[1], cod);

  move(params, Avr.txDataBuf[0], sizeof(TInvParam));

  if not Avr.TxPack(6, sizeof(TInvParam), 2) then exit;
end;

end.



