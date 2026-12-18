unit SysMain;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls, ComCtrls, ExtCtrls, av_con;

const
  CFG_NUM = 30;
  FAIL_NUM = 8;
  MSG_LEN = 48;
  BUILD_LEN = 21;

  ISET_BAR_MAX = 50;
  PSET_BAR_MAX = 3500;

  MV_MODE  = 0;
  MV_GEN   = 1;
  MV_LINK  = 2;
  MV_READY = 3;
  MV_SETV  = 4;
  MV_SETI  = 5;
  MV_ISET  = 6;
  MV_PSET  = 7;
  MV_OFL   = 8;
  MV_SEQ   = 9;
  MV_RX    = 10;
  MV_VIN   = 11;
  MV_FIN   = 12;
  MV_IIN   = 13;
  MV_PIN   = 14;
  MV_VOUT  = 15;
  MV_IOUT  = 16;
  MV_POUT  = 17;
  MV_ILIM  = 18;
  MV_TIN   = 19;
  MV_TOUT  = 20;
  MV_EFF   = 21;
  MV_STAT  = 22;
  MV_HOURS = 23;
  MV_FCTL  = 24;
  MV_FSET  = 25;
  MV_FTGT  = 26;
  MV_FMIN  = 27;
  MV_FRPM  = 28;
  MV_FFAIL = 29;
  MV_NUM   = 30;

type
  TPsTel = packed record
    in_v: single;
    in_f: single;
    in_i: single;
    in_p: single;
    out_v: single;
    out_i: single;
    out_p: single;
    i_lim: single;
    t_in: single;
    t_out: single;
    eff: single;
    status: longword;
    hours: longword;
  end;

  TMonitor = packed record
    tel: TPsTel;
    set_v: single;
    set_i: single;
    iset: single;
    pset: single;
    link: byte;
    mode: byte;
    fails: byte;
    ready: byte;
    gen: byte;
    ofl: byte;
    seq: word;
    rx_cnt: longword;
    adj: byte;
    reg_mode: byte;
    psu_out: byte;
    res: byte;
    adj_val: single;
    fan_rpm: word;
    fan_set: byte;
    fan_tgt: byte;
    fan_min: byte;
    fan_fail: byte;
    fan_ok: byte;
    fan_res: byte;
  end;

  TCfg = packed record
    v_full: single;
    v_norm: single;
    i_max: single;
    i_def: single;
    p_max: single;
    p_def: single;
    i_start: single;
    ramp_step: single;
    i_ready: single;
    i_ready_hyst: single;
    bat_vlo: single;
    bat_vhi: single;
    gen_vlo: single;
    gen_vhi: single;
    gen_flo: single;
    gen_fhi: single;
    ps_tmax: single;
    ramp_period: word;
    ready_time: word;
    ps_timeout: word;
    fd_ps: word;
    fd_bat: word;
    fd_gen: word;
    v_sel: byte;
    reg_mode: byte;
    sound: byte;
    fan_ctrl: byte;
    fan_t1: word;
    fan_t2: word;
    fan_dmin: word;
    crc: word;
  end;

  TParDef = record
    Grp: string;
    Name: string;
    Units: string;
    List: string;
    Kind: byte;
    Dp: byte;
    Col: byte;
    Mn: double;
    Mx: double;
  end;

  TForm1 = class(TForm)
    Label1: TLabel;
    Label2: TLabel;
    Label3: TLabel;
    Label4: TLabel;
    ComboBox1: TComboBox;
    Button1: TButton;
    Button2: TButton;
    CheckBox1: TCheckBox;
    CheckBox2: TCheckBox;
    Edit1: TEdit;
    CheckBox3: TCheckBox;
    CheckBox5: TCheckBox;
    CheckBox4: TCheckBox;
    Button3: TButton;
    PageControl1: TPageControl;
    TabSheet1: TTabSheet;
    TabSheet2: TTabSheet;
    TabSheet3: TTabSheet;
    StatusBar1: TStatusBar;
    procedure FormCreate(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure Button1Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure Button3Click(Sender: TObject);
    procedure CheckBox3Click(Sender: TObject);
    procedure CheckBox4Click(Sender: TObject);
  private
    Avr: TAvr;
    RingBusy: boolean;
    MonValid: boolean;
    SysOk: boolean;
    BuildRead: boolean;
    Prev: TMonitor;
    MonVal: array[0..MV_NUM - 1] of TLabel;
    FailLbl: array[0..FAIL_NUM - 1] of TLabel;
    PbIset: TProgressBar;
    PbPset: TProgressBar;
    LbIset: TLabel;
    LbPset: TLabel;
    CtlMsg: TLabel;
    CanId: TEdit;
    CanData: TEdit;
    CanMemo: TMemo;
    Pars: array[0..CFG_NUM - 1] of TParDef;
    ParEdit: array[0..CFG_NUM - 1] of TEdit;
    ParCombo: array[0..CFG_NUM - 1] of TComboBox;
    CfgMsg: TLabel;
    CfgRd: TCfg;
    CfgValid: boolean;
    Memo1: TMemo;
    LogOn: boolean;
    LogF: TextFile;
    LogT0: cardinal;
    procedure DefPar(i: integer; aGrp, aName, aUnits: string; aKind, aDp, aCol: byte; aMn, aMx: double; aList: string);
    function AddGroup(aParent: TWinControl; x, y, w, h: integer; aCap: string): TGroupBox;
    function AddLabel(aParent: TWinControl; x, y: integer; aCap: string): TLabel;
    function AddButton(aParent: TWinControl; x, y, w: integer; aCap: string; aClick: TNotifyEvent): TButton;
    procedure AddRow(g: TGroupBox; row: integer; aCap, aUnits: string; idx: integer);
    procedure BuildMonitor;
    procedure BuildSettings;
    procedure BuildEvents;
    procedure PollMonitor;
    procedure ShowMonitor(const m: TMonitor);
    procedure AddEvent(s: string);
    procedure LogLine(const m: TMonitor; ev: string);
    procedure StartLog;
    procedure StopLog;
    procedure ReadBuild;
    function RxMsg: string;
    function ReadCfg: boolean;
    procedure CfgToUi(const c: TCfg);
    function UiToCfg(var c: TCfg): boolean;
    function AddBar(aParent: TWinControl; y, aMax: integer): TProgressBar;
    procedure ShowSet(const m: TMonitor);
    procedure SendKey(aKey: byte);
    procedure BtnUpClick(Sender: TObject);
    procedure BtnDnClick(Sender: TObject);
    procedure BuildCan;
    procedure CanSend(aId: longword; aData: string);
    procedure CanPreset(aId, aData: string);
    procedure BtnCanSendClick(Sender: TObject);
    procedure BtnFanMaxClick(Sender: TObject);
    procedure BtnFanAutoClick(Sender: TObject);
    procedure BtnFanDuty100Click(Sender: TObject);
    procedure BtnFanDutyAutoClick(Sender: TObject);
    procedure BtnFanReadClick(Sender: TObject);
    procedure BtnFailResetClick(Sender: TObject);
    procedure BtnNewDevClick(Sender: TObject);
    procedure BtnCfgReadClick(Sender: TObject);
    procedure BtnCfgWriteClick(Sender: TObject);
    procedure BtnCfgDefClick(Sender: TObject);
  public
  end;

var
  Form1: TForm1;

implementation

{$R *.DFM}

const
  MODE_NAMES: array[0..4] of string = ('WAIT', 'WORK', 'FAIL', 'MENU', 'PSU');
  FAIL_NAMES: array[0..FAIL_NUM - 1] of string = (
    'PS ALARM', 'BAT V HIGH', 'BAT V LOW', 'GEN V LOW',
    'GEN V HIGH', 'GEN F LOW', 'GEN F HIGH', 'PS NO LINK');
  OFL_NAMES: array[0..3] of string = ('-', 'writing', 'written', 'no answer');

function FmtF(v: double; dp: integer): string;
var
  s: string;
begin
  Str(v:0:dp, s);
  Result := s;
end;

function CsvF(v: double; dp: integer): string;
begin
  Result := StringReplace(FmtF(v, dp), '.', ',', []);
end;

function ParseF(s: string; var v: double): boolean;
var
  code: integer;
begin
  s := StringReplace(Trim(s), ',', '.', []);
  Result := false;
  if s = '' then exit;
  Val(s, v, code);
  Result := (code = 0);
end;

function YesNo(b: byte; sYes, sNo: string): string;
begin
  if b <> 0 then Result := sYes else Result := sNo;
end;

function ModeName(b: byte): string;
begin
  if b <= 4 then Result := MODE_NAMES[b] else Result := IntToStr(b);
end;

function FailsText(f: byte): string;
var
  i: integer;
begin
  Result := '';
  for i := 0 to FAIL_NUM - 1 do
    if (f and (1 shl i)) <> 0 then
    begin
      if Result <> '' then Result := Result + ', ';
      Result := Result + FAIL_NAMES[i];
    end;
  if Result = '' then Result := 'none';
end;

function CfgGet(const c: TCfg; i: integer): double;
begin
  case i of
    0: Result := c.v_full;
    1: Result := c.v_norm;
    2: Result := c.v_sel;
    3: Result := c.reg_mode;
    4: Result := c.i_max;
    5: Result := c.i_def;
    6: Result := c.p_max;
    7: Result := c.p_def;
    8: Result := c.i_start;
    9: Result := c.ramp_step;
    10: Result := c.ramp_period;
    11: Result := c.i_ready;
    12: Result := c.i_ready_hyst;
    13: Result := c.ready_time;
    14: Result := c.bat_vlo;
    15: Result := c.bat_vhi;
    16: Result := c.gen_vlo;
    17: Result := c.gen_vhi;
    18: Result := c.gen_flo;
    19: Result := c.gen_fhi;
    20: Result := c.sound;
    21: Result := c.ps_tmax;
    22: Result := c.ps_timeout;
    23: Result := c.fd_ps;
    24: Result := c.fd_bat;
    25: Result := c.fd_gen;
    26: Result := c.fan_ctrl;
    27: Result := c.fan_t1;
    28: Result := c.fan_t2;
    29: Result := c.fan_dmin;
  else
    Result := 0;
  end;
end;

procedure CfgSet(var c: TCfg; i: integer; v: double);
begin
  case i of
    0: c.v_full := v;
    1: c.v_norm := v;
    2: c.v_sel := Round(v);
    3: c.reg_mode := Round(v);
    4: c.i_max := v;
    5: c.i_def := v;
    6: c.p_max := v;
    7: c.p_def := v;
    8: c.i_start := v;
    9: c.ramp_step := v;
    10: c.ramp_period := Round(v);
    11: c.i_ready := v;
    12: c.i_ready_hyst := v;
    13: c.ready_time := Round(v);
    14: c.bat_vlo := v;
    15: c.bat_vhi := v;
    16: c.gen_vlo := v;
    17: c.gen_vhi := v;
    18: c.gen_flo := v;
    19: c.gen_fhi := v;
    20: c.sound := Round(v);
    21: c.ps_tmax := v;
    22: c.ps_timeout := Round(v);
    23: c.fd_ps := Round(v);
    24: c.fd_bat := Round(v);
    25: c.fd_gen := Round(v);
    26: c.fan_ctrl := Round(v);
    27: c.fan_t1 := Round(v);
    28: c.fan_t2 := Round(v);
    29: c.fan_dmin := Round(v);
  end;
end;

procedure TForm1.FormCreate(Sender: TObject);
begin
  RingBusy := false;
  MonValid := false;
  SysOk := false;
  BuildRead := false;
  CfgValid := false;
  LogOn := false;

  BuildMonitor;
  BuildSettings;
  BuildEvents;
  BuildCan;

  Avr := TAvr.Create;
  Avr.PortOpen := Button1;
  Avr.PortClose := Button2;
  Avr.lostButton := Button3;
  Avr.Ready := CheckBox1;
  Avr.Act := CheckBox2;
  Avr.Ring := CheckBox3;
  Avr.ComList := ComboBox1;
  Avr.Addr := Edit1;
  Avr.ppsLabel := Label4;
  Avr.StatusBar := StatusBar1;
  Avr.Init(16);
end;

procedure TForm1.FormDestroy(Sender: TObject);
begin
  StopLog;
  Avr.Free;
end;

procedure TForm1.Button1Click(Sender: TObject);
begin
  BuildRead := false;
  Avr.Open;
end;

procedure TForm1.Button2Click(Sender: TObject);
begin
  Avr.Close;
  BuildRead := false;
  CfgValid := false;
  StatusBar1.Panels[1].Text := '';
end;

procedure TForm1.Button3Click(Sender: TObject);
begin
  Avr.Lost;
end;

procedure TForm1.CheckBox3Click(Sender: TObject);
begin
  if not CheckBox3.Checked then exit;
  if RingBusy then exit;
  RingBusy := true;

  repeat
    if Button2.Enabled then
    begin
      if CheckBox5.Checked then PollMonitor else Sleep(20);
    end else Sleep(50);

    Application.ProcessMessages;
  until (not CheckBox3.Checked) or Application.Terminated;

  RingBusy := false;
end;

procedure TForm1.CheckBox4Click(Sender: TObject);
begin
  if CheckBox4.Checked then
  begin
    if not LogOn then StartLog;
  end else StopLog;
end;

procedure TForm1.DefPar(i: integer; aGrp, aName, aUnits: string; aKind, aDp, aCol: byte; aMn, aMx: double; aList: string);
begin
  Pars[i].Grp := aGrp;
  Pars[i].Name := aName;
  Pars[i].Units := aUnits;
  Pars[i].Kind := aKind;
  Pars[i].Dp := aDp;
  Pars[i].Col := aCol;
  Pars[i].Mn := aMn;
  Pars[i].Mx := aMx;
  Pars[i].List := aList;
end;

function TForm1.AddGroup(aParent: TWinControl; x, y, w, h: integer; aCap: string): TGroupBox;
var
  g: TGroupBox;
begin
  g := TGroupBox.Create(Self);
  g.Parent := aParent;
  g.SetBounds(x, y, w, h);
  g.Caption := aCap;
  Result := g;
end;

function TForm1.AddLabel(aParent: TWinControl; x, y: integer; aCap: string): TLabel;
var
  l: TLabel;
begin
  l := TLabel.Create(Self);
  l.Parent := aParent;
  l.Left := x;
  l.Top := y;
  l.Caption := aCap;
  if aCap = '' then l.Width := 8;
  Result := l;
end;

function TForm1.AddButton(aParent: TWinControl; x, y, w: integer; aCap: string; aClick: TNotifyEvent): TButton;
var
  b: TButton;
begin
  b := TButton.Create(Self);
  b.Parent := aParent;
  b.SetBounds(x, y, w, 23);
  b.Caption := aCap;
  b.OnClick := aClick;
  Result := b;
end;

procedure TForm1.AddRow(g: TGroupBox; row: integer; aCap, aUnits: string; idx: integer);
var
  y: integer;
  l: TLabel;
begin
  y := 20 + row * 18;
  AddLabel(g, 8, y, aCap);

  l := TLabel.Create(Self);
  l.Parent := g;
  l.AutoSize := false;
  l.Alignment := taRightJustify;
  l.SetBounds(84, y, 68, 13);
  l.Caption := '-';
  MonVal[idx] := l;

  if aUnits <> '' then AddLabel(g, 158, y, aUnits);
end;

procedure TForm1.BuildMonitor;
var
  g: TGroupBox;
  i: integer;
begin
  g := AddGroup(TabSheet1, 8, 8, 196, 222, 'State');
  AddRow(g, 0, 'Mode', '', MV_MODE);
  MonVal[MV_MODE].Font.Style := [fsBold];
  AddRow(g, 1, 'Generator', '', MV_GEN);
  AddRow(g, 2, 'Link PS', '', MV_LINK);
  AddRow(g, 3, 'Ready', '', MV_READY);
  AddRow(g, 4, 'PS set U', 'V', MV_SETV);
  AddRow(g, 5, 'PS set I', 'A', MV_SETI);
  AddRow(g, 6, 'Iset', 'A', MV_ISET);
  AddRow(g, 7, 'Pset', 'W', MV_PSET);
  AddRow(g, 8, 'Offline wr.', '', MV_OFL);
  AddRow(g, 9, 'Telemetry', '', MV_SEQ);
  AddRow(g, 10, 'CAN frames', '', MV_RX);

  g := AddGroup(TabSheet1, 212, 8, 196, 96, 'PS input (generator)');
  AddRow(g, 0, 'Voltage', 'V', MV_VIN);
  AddRow(g, 1, 'Frequency', 'Hz', MV_FIN);
  AddRow(g, 2, 'Current', 'A', MV_IIN);
  AddRow(g, 3, 'Power', 'W', MV_PIN);

  g := AddGroup(TabSheet1, 212, 110, 196, 96, 'PS output (battery)');
  AddRow(g, 0, 'Voltage', 'V', MV_VOUT);
  AddRow(g, 1, 'Current', 'A', MV_IOUT);
  AddRow(g, 2, 'Power', 'W', MV_POUT);
  AddRow(g, 3, 'Current limit', 'A', MV_ILIM);

  g := AddGroup(TabSheet1, 212, 212, 196, 114, 'PS');
  AddRow(g, 0, 'T input', 'C', MV_TIN);
  AddRow(g, 1, 'T output', 'C', MV_TOUT);
  AddRow(g, 2, 'Efficiency', '%', MV_EFF);
  AddRow(g, 3, 'Status', '', MV_STAT);
  AddRow(g, 4, 'Hours', 'h', MV_HOURS);

  g := AddGroup(TabSheet1, 212, 332, 196, 132, 'PS fan');
  AddRow(g, 0, 'Control', '', MV_FCTL);
  AddRow(g, 1, 'SYS duty', '%', MV_FSET);
  AddRow(g, 2, 'PS target', '%', MV_FTGT);
  AddRow(g, 3, 'PS min', '%', MV_FMIN);
  AddRow(g, 4, 'Speed', 'rpm', MV_FRPM);
  AddRow(g, 5, 'Fan fail', '', MV_FFAIL);

  g := AddGroup(TabSheet1, 416, 8, 184, 168, 'Fails');
  for i := 0 to FAIL_NUM - 1 do
  begin
    FailLbl[i] := AddLabel(g, 12, 20 + i * 18, FAIL_NAMES[i]);
    FailLbl[i].Font.Color := clGray;
  end;

  g := AddGroup(TabSheet1, 416, 182, 184, 230, 'Control');
  AddLabel(g, 8, 18, 'Iset, A');
  LbIset := AddLabel(g, 120, 18, '-');
  LbIset.Font.Style := [fsBold];
  PbIset := AddBar(g, 34, ISET_BAR_MAX * 10);
  AddLabel(g, 8, 56, 'Pset, W');
  LbPset := AddLabel(g, 120, 56, '-');
  LbPset.Font.Style := [fsBold];
  PbPset := AddBar(g, 72, PSET_BAR_MAX);
  AddButton(g, 8, 96, 80, 'UP', BtnUpClick);
  AddButton(g, 96, 96, 80, 'DOWN', BtnDnClick);
  AddLabel(g, 8, 122, 'Shift + click: x10 step').Font.Color := clGray;
  AddButton(g, 8, 140, 168, 'Fail reset', BtnFailResetClick);
  AddButton(g, 8, 168, 168, 'New device (offline to PS)', BtnNewDevClick);
  CtlMsg := AddLabel(g, 8, 200, '');
end;

function TForm1.AddBar(aParent: TWinControl; y, aMax: integer): TProgressBar;
var
  b: TProgressBar;
begin
  b := TProgressBar.Create(Self);
  b.Parent := aParent;
  b.SetBounds(8, y, 168, 16);
  b.Min := 0;
  b.Max := aMax;
  b.Position := 0;
  Result := b;
end;

procedure TForm1.ShowSet(const m: TMonitor);
var
  vi, vp: double;
  ci, cp: TColor;
  n: integer;
begin
  vi := m.iset;
  vp := m.pset;
  ci := clWindowText;
  cp := clWindowText;

  if m.reg_mode = 2 then
  begin
    ci := clGray;
    cp := clGray;
  end else
  if m.reg_mode = 0 then
  begin
    cp := clGray;
    if m.adj <> 0 then
    begin
      vi := m.adj_val;
      ci := clBlue;
    end;
  end else
  begin
    ci := clGray;
    if m.adj <> 0 then
    begin
      vp := m.adj_val;
      cp := clBlue;
    end;
  end;

  LbIset.Caption := FmtF(vi, 1);
  LbIset.Font.Color := ci;
  LbPset.Caption := FmtF(vp, 0);
  LbPset.Font.Color := cp;

  n := Round(vi * 10);
  if n < 0 then n := 0;
  if n > ISET_BAR_MAX * 10 then n := ISET_BAR_MAX * 10;
  PbIset.Position := n;

  n := Round(vp);
  if n < 0 then n := 0;
  if n > PSET_BAR_MAX then n := PSET_BAR_MAX;
  PbPset.Position := n;
end;

procedure TForm1.BuildSettings;
var
  i, c, x0, y, p: integer;
  ys: array[0..1] of integer;
  lastGrp: array[0..1] of string;
  l: TLabel;
  cb: TComboBox;
  e: TEdit;
  s: string;
begin
  DefPar(0,  'CHARGE', 'Vfull',        'V',  0, 1, 0, 48.0, 58.5, '');
  DefPar(1,  'CHARGE', 'Vnorm',        'V',  0, 1, 0, 48.0, 58.5, '');
  DefPar(2,  'CHARGE', 'Vsel',         '',   2, 0, 0, 0, 1, 'Norm,Full');
  DefPar(3,  'CHARGE', 'RegMode',      '',   2, 0, 0, 0, 2, 'I (current),P (power),PSU');
  DefPar(4,  'CHARGE', 'Imax',         'A',  0, 1, 0, 1.0, 75.0, '');
  DefPar(5,  'CHARGE', 'Idef',         'A',  0, 1, 0, 0.0, 75.0, '');
  DefPar(6,  'CHARGE', 'Pmax',         'W',  0, 0, 0, 100, 4000, '');
  DefPar(7,  'CHARGE', 'Pdef',         'W',  0, 0, 0, 0, 4000, '');
  DefPar(8,  'CHARGE', 'Istart',       'A',  0, 1, 0, 0.0, 20.0, '');
  DefPar(9,  'CHARGE', 'RampStep',     'A',  0, 1, 0, 0.1, 20.0, '');
  DefPar(10, 'CHARGE', 'RampPeriod',   's',  1, 0, 0, 1, 60, '');
  DefPar(11, 'CHARGE', 'Iready',       'A',  0, 1, 0, 0.5, 20.0, '');
  DefPar(12, 'CHARGE', 'IreadyHyst',   'A',  0, 1, 0, 0.5, 20.0, '');
  DefPar(13, 'CHARGE', 'ReadyTime',    's',  1, 0, 0, 5, 600, '');
  DefPar(14, 'BAT',    'BatVlo',       'V',  0, 1, 1, 40.0, 56.0, '');
  DefPar(15, 'BAT',    'BatVhi',       'V',  0, 1, 1, 50.0, 59.0, '');
  DefPar(16, 'GEN',    'GenVlo',       'V',  0, 0, 1, 100, 240, '');
  DefPar(17, 'GEN',    'GenVhi',       'V',  0, 0, 1, 220, 300, '');
  DefPar(18, 'GEN',    'GenFlo',       'Hz', 0, 1, 1, 40.0, 50.0, '');
  DefPar(19, 'GEN',    'GenFhi',       'Hz', 0, 1, 1, 50.0, 60.0, '');
  DefPar(20, 'SYS',    'Sound',        '',   2, 0, 1, 0, 1, 'Off,On');
  DefPar(21, 'SYS',    'PsTmax',       'C',  0, 0, 1, 40, 100, '');
  DefPar(22, 'SYS',    'PsTimeout',    's',  1, 0, 1, 2, 60, '');
  DefPar(23, 'SYS',    'FailDelayPs',  's',  1, 0, 1, 0, 60, '');
  DefPar(24, 'SYS',    'FailDelayBat', 's',  1, 0, 1, 0, 60, '');
  DefPar(25, 'SYS',    'FailDelayGen', 's',  1, 0, 1, 0, 60, '');
  DefPar(26, 'PS FAN', 'FanCtrl',      '',   2, 0, 0, 0, 1, 'PS (auto),SYS');
  DefPar(27, 'PS FAN', 'FanT1',        'C',  1, 0, 0, 20, 80, '');
  DefPar(28, 'PS FAN', 'FanT2',        'C',  1, 0, 0, 25, 90, '');
  DefPar(29, 'PS FAN', 'FanDmin',      '%',  1, 0, 0, 15, 100, '');

  ys[0] := 8;
  ys[1] := 8;
  lastGrp[0] := '';
  lastGrp[1] := '';

  for i := 0 to CFG_NUM - 1 do
  begin
    c := Pars[i].Col;
    x0 := 8 + c * 300;

    if Pars[i].Grp <> lastGrp[c] then
    begin
      if lastGrp[c] <> '' then ys[c] := ys[c] + 6;
      l := AddLabel(TabSheet2, x0, ys[c], Pars[i].Grp);
      l.Font.Style := [fsBold];
      lastGrp[c] := Pars[i].Grp;
      ys[c] := ys[c] + 20;
    end;

    y := ys[c];
    AddLabel(TabSheet2, x0 + 8, y + 3, Pars[i].Name);
    ParEdit[i] := nil;
    ParCombo[i] := nil;

    if Pars[i].Kind = 2 then
    begin
      cb := TComboBox.Create(Self);
      cb.Parent := TabSheet2;
      cb.Style := csDropDownList;
      cb.SetBounds(x0 + 96, y, 104, 21);
      s := Pars[i].List;
      while s <> '' do
      begin
        p := Pos(',', s);
        if p = 0 then
        begin
          cb.Items.Add(s);
          s := '';
        end else
        begin
          cb.Items.Add(Copy(s, 1, p - 1));
          Delete(s, 1, p);
        end;
      end;
      ParCombo[i] := cb;
    end else
    begin
      e := TEdit.Create(Self);
      e.Parent := TabSheet2;
      e.SetBounds(x0 + 96, y, 70, 21);
      ParEdit[i] := e;
      AddLabel(TabSheet2, x0 + 172, y + 3, Pars[i].Units);
      l := AddLabel(TabSheet2, x0 + 196, y + 3, FmtF(Pars[i].Mn, Pars[i].Dp) + ' .. ' + FmtF(Pars[i].Mx, Pars[i].Dp));
      l.Font.Color := clGray;
    end;

    ys[c] := ys[c] + 24;
  end;

  y := ys[0];
  if ys[1] > y then y := ys[1];
  y := y + 8;

  AddButton(TabSheet2, 16, y, 100, 'Read', BtnCfgReadClick);
  AddButton(TabSheet2, 124, y, 100, 'Write', BtnCfgWriteClick);
  AddButton(TabSheet2, 232, y, 120, 'Factory reset', BtnCfgDefClick);
  CfgMsg := AddLabel(TabSheet2, 368, y + 5, '');
end;

function ParseHex8(s: string; var b: array of byte): boolean;
var
  n, p, v, code: integer;
  t: string;
begin
  Result := false;
  n := 0;
  s := Trim(s) + ' ';
  while Trim(s) <> '' do
  begin
    s := TrimLeft(s);
    p := Pos(' ', s);
    t := Copy(s, 1, p - 1);
    Delete(s, 1, p);
    if n >= 8 then exit;
    Val('$' + t, v, code);
    if (code <> 0) or (v < 0) or (v > 255) then exit;
    b[n] := v;
    inc(n);
  end;
  Result := (n = 8);
end;

function BytesStr(const b: array of byte): string;
var
  i: integer;
begin
  Result := '';
  for i := 0 to High(b) do
  begin
    if i > 0 then Result := Result + ' ';
    Result := Result + IntToHex(b[i], 2);
  end;
end;

procedure TForm1.BuildCan;
var
  ts: TTabSheet;
begin
  ts := TTabSheet.Create(Self);
  ts.PageControl := PageControl1;
  ts.Caption := 'PS CAN';

  AddLabel(ts, 8, 12, 'CAN ID (hex)');
  CanId := TEdit.Create(Self);
  CanId.Parent := ts;
  CanId.SetBounds(80, 8, 80, 21);
  CanId.Text := '108180FE';

  AddLabel(ts, 172, 12, 'Data (8 bytes hex)');
  CanData := TEdit.Create(Self);
  CanData.Parent := ts;
  CanData.SetBounds(268, 8, 180, 21);
  CanData.Text := '01 34 00 01 00 00 00 00';

  AddButton(ts, 456, 7, 80, 'Send', BtnCanSendClick);

  AddButton(ts, 8, 40, 100, 'Fan MAX', BtnFanMaxClick);
  AddButton(ts, 114, 40, 100, 'Fan AUTO', BtnFanAutoClick);
  AddButton(ts, 220, 40, 110, 'Fan duty 100%', BtnFanDuty100Click);
  AddButton(ts, 336, 40, 110, 'Fan duty AUTO', BtnFanDutyAutoClick);
  AddButton(ts, 452, 40, 110, 'Read fan (0x87)', BtnFanReadClick);

  AddLabel(ts, 8, 72, 'Answers: frames of PS with the same register (data[1]) within 0.7 s. ' +
                      'Write ack: byte 0 low nibble 0 - ok, 2 - error.').Font.Color := clGray;

  CanMemo := TMemo.Create(Self);
  CanMemo.Parent := ts;
  CanMemo.SetBounds(8, 92, 672, 324);
  CanMemo.ScrollBars := ssVertical;
  CanMemo.ReadOnly := true;
  CanMemo.Font.Name := 'Courier New';
end;

procedure TForm1.CanSend(aId: longword; aData: string);
var
  b: array[0..7] of byte;
  r: array[0..7] of byte;
  t0: cardinal;
  n, i: integer;
  id: longword;
  s: string;
begin
  if not ParseHex8(aData, b) then
  begin
    ShowMessage('Data: 8 bytes hex, separated by spaces');
    exit;
  end;

  Move(aId, Avr.txDataBuf[0], 4);
  Move(b, Avr.txDataBuf[4], 8);
  CanMemo.Lines.Add(FormatDateTime('hh:nn:ss', Now) + '  TX ' + IntToHex(aId, 8) + ': ' + BytesStr(b));

  if not Avr.TxPack(11, 12, 2) then
  begin
    CanMemo.Lines.Add('  SYS no answer');
    exit;
  end;

  t0 := GetTickCount;
  repeat
    Sleep(20);
  until (GetTickCount - t0) >= 700;

  if not Avr.TxPack(12, 2, 52) then
  begin
    CanMemo.Lines.Add('  SYS no answer');
    exit;
  end;

  n := Avr.rxDataBuf[0];
  if n = 0 then CanMemo.Lines.Add('  no answer from PS');

  for i := 0 to n - 1 do
  begin
    Move(Avr.rxDataBuf[4 + i * 12], id, 4);
    Move(Avr.rxDataBuf[8 + i * 12], r, 8);
    s := '  RX ' + IntToHex(id, 8) + ': ' + BytesStr(r);
    if (r[0] and $0F) = 0 then s := s + '  ok';
    if (r[0] and $0F) = 2 then s := s + '  ERROR (parameter)';
    if r[1] = $87 then
      s := s + '  min duty ' + FmtF((r[2] * 256 + r[3]) / 256, 0) + '%' +
               ', target ' + FmtF((r[4] * 256 + r[5]) / 256, 0) + '%' +
               ', ' + IntToStr(r[6] * 256 + r[7]) + ' rpm';
    CanMemo.Lines.Add(s);
  end;
end;

procedure TForm1.BtnCanSendClick(Sender: TObject);
var
  v, code: integer;
begin
  Val('$' + Trim(CanId.Text), v, code);
  if code <> 0 then
  begin
    ShowMessage('CAN ID: hex');
    exit;
  end;
  CanSend(longword(v), CanData.Text);
end;

procedure TForm1.CanPreset(aId, aData: string);
begin
  CanId.Text := aId;
  CanData.Text := aData;
  BtnCanSendClick(nil);
end;

procedure TForm1.BtnFanMaxClick(Sender: TObject);
begin
  CanPreset('108180FE', '01 34 00 01 00 00 00 00');
end;

procedure TForm1.BtnFanAutoClick(Sender: TObject);
begin
  CanPreset('108180FE', '01 34 00 00 00 00 00 00');
end;

procedure TForm1.BtnFanDuty100Click(Sender: TObject);
begin
  CanPreset('108180FE', '01 14 64 00 00 00 00 00');
end;

procedure TForm1.BtnFanDutyAutoClick(Sender: TObject);
begin
  CanPreset('108180FE', '01 14 00 00 00 00 00 00');
end;

procedure TForm1.BtnFanReadClick(Sender: TObject);
begin
  CanPreset('108182FE', '01 87 00 00 00 00 00 00');
end;

procedure TForm1.BuildEvents;
begin
  Memo1 := TMemo.Create(Self);
  Memo1.Parent := TabSheet3;
  Memo1.Align := alClient;
  Memo1.ScrollBars := ssVertical;
  Memo1.ReadOnly := true;
  Memo1.Font.Name := 'Courier New';
end;

procedure TForm1.AddEvent(s: string);
begin
  if Memo1.Lines.Count > 2000 then Memo1.Lines.Delete(0);
  Memo1.Lines.Add(FormatDateTime('hh:nn:ss', Now) + '  ' + s);
end;

procedure TForm1.ReadBuild;
var
  s: string;
  i: integer;
begin
  if not Avr.TxPack(9, 2, BUILD_LEN) then exit;
  s := '';
  i := 0;
  while (i < BUILD_LEN) and (Avr.rxDataBuf[i] <> 0) do
  begin
    s := s + Chr(Avr.rxDataBuf[i]);
    inc(i);
  end;
  StatusBar1.Panels[1].Text := 'FW: ' + s;
  BuildRead := true;
end;

function TForm1.RxMsg: string;
var
  i: integer;
begin
  Result := '';
  i := 0;
  while (i < MSG_LEN) and (Avr.rxDataBuf[i] <> 0) do
  begin
    Result := Result + Chr(Avr.rxDataBuf[i]);
    inc(i);
  end;
end;

procedure TForm1.PollMonitor;
var
  m, m1, m2: TMonitor;
  ev: string;
begin
  if not Avr.TxPack(2, 2, SizeOf(TMonitor)) then
  begin
    if SysOk then AddEvent('SYS no answer');
    SysOk := false;
    exit;
  end;

  Move(Avr.rxDataBuf[0], m, SizeOf(TMonitor));

  if not SysOk then AddEvent('SYS answer');
  SysOk := true;

  if not BuildRead then ReadBuild;
  if not CfgValid then ReadCfg;

  ev := '';
  if MonValid then
  begin
    if m.mode <> Prev.mode then ev := ev + 'mode ' + ModeName(Prev.mode) + '>' + ModeName(m.mode) + ' ';
    if m.gen <> Prev.gen then ev := ev + YesNo(m.gen, 'gen on ', 'gen off ');
    if m.link <> Prev.link then ev := ev + YesNo(m.link, 'link ok ', 'link lost ');
    if m.ready <> Prev.ready then ev := ev + YesNo(m.ready, 'ready ', 'not ready ');
    if m.fails <> Prev.fails then ev := ev + 'fails: ' + FailsText(m.fails) + ' ';
    if m.iset <> Prev.iset then ev := ev + 'Iset=' + FmtF(m.iset, 1) + ' ';
    if m.pset <> Prev.pset then ev := ev + 'Pset=' + FmtF(m.pset, 0) + ' ';
    if (m.ofl <> Prev.ofl) and (m.ofl = 2) then ev := ev + 'PS offline written ';
    if (m.ofl <> Prev.ofl) and (m.ofl = 3) then ev := ev + 'PS offline no answer ';
    if m.fan_fail <> Prev.fan_fail then ev := ev + YesNo(m.fan_fail, 'FAN STOPPED ', 'fan ok ');
    if m.psu_out <> Prev.psu_out then ev := ev + YesNo(m.psu_out, 'PSU on ', 'PSU off ');
  end;
  ev := Trim(ev);
  if ev <> '' then AddEvent(ev);

  if (not MonValid) or (m.seq <> Prev.seq) or (ev <> '') then LogLine(m, ev);
  m1 := m;
  m1.rx_cnt := 0;
  m2 := Prev;
  m2.rx_cnt := 0;
  if (not MonValid) or (not CompareMem(@m1, @m2, SizeOf(TMonitor))) then ShowMonitor(m);
  MonVal[MV_RX].Caption := IntToStr(m.rx_cnt);

  Prev := m;
  MonValid := true;
end;

procedure TForm1.ShowMonitor(const m: TMonitor);
var
  i: integer;
  c: TColor;
begin
  MonVal[MV_MODE].Caption := ModeName(m.mode);
  if m.mode = 4 then MonVal[MV_MODE].Caption := 'PSU ' + YesNo(m.psu_out, 'on', 'off');
  c := clWindowText;
  if m.mode = 1 then c := clGreen;
  if m.mode = 2 then c := clRed;
  if m.mode = 3 then c := clBlue;
  if (m.mode = 4) and (m.psu_out <> 0) then c := clGreen;
  MonVal[MV_MODE].Font.Color := c;

  MonVal[MV_GEN].Caption := YesNo(m.gen, 'on', 'off');
  MonVal[MV_LINK].Caption := YesNo(m.link, 'ok', 'no');
  MonVal[MV_READY].Caption := YesNo(m.ready, 'yes', 'no');
  MonVal[MV_SETV].Caption := FmtF(m.set_v, 1);
  MonVal[MV_SETI].Caption := FmtF(m.set_i, 1);
  MonVal[MV_ISET].Caption := FmtF(m.iset, 1);
  MonVal[MV_PSET].Caption := FmtF(m.pset, 0);
  if m.ofl <= 3 then MonVal[MV_OFL].Caption := OFL_NAMES[m.ofl] else MonVal[MV_OFL].Caption := IntToStr(m.ofl);
  MonVal[MV_SEQ].Caption := IntToStr(m.seq);

  MonVal[MV_VIN].Caption := FmtF(m.tel.in_v, 1);
  MonVal[MV_FIN].Caption := FmtF(m.tel.in_f, 2);
  MonVal[MV_IIN].Caption := FmtF(m.tel.in_i, 2);
  MonVal[MV_PIN].Caption := FmtF(m.tel.in_p, 0);
  MonVal[MV_VOUT].Caption := FmtF(m.tel.out_v, 2);
  MonVal[MV_IOUT].Caption := FmtF(m.tel.out_i, 2);
  MonVal[MV_POUT].Caption := FmtF(m.tel.out_p, 0);
  MonVal[MV_ILIM].Caption := FmtF(m.tel.i_lim, 1);
  MonVal[MV_TIN].Caption := FmtF(m.tel.t_in, 0);
  MonVal[MV_TOUT].Caption := FmtF(m.tel.t_out, 0);
  MonVal[MV_EFF].Caption := FmtF(m.tel.eff, 1);
  MonVal[MV_STAT].Caption := '0x' + IntToHex(m.tel.status, 8);
  MonVal[MV_HOURS].Caption := IntToStr(m.tel.hours);

  if m.fan_set = 0 then MonVal[MV_FCTL].Caption := 'PS auto' else MonVal[MV_FCTL].Caption := 'SYS';
  MonVal[MV_FSET].Caption := IntToStr(m.fan_set);
  if m.fan_ok <> 0 then
  begin
    MonVal[MV_FTGT].Caption := IntToStr(m.fan_tgt);
    MonVal[MV_FMIN].Caption := IntToStr(m.fan_min);
    MonVal[MV_FRPM].Caption := IntToStr(m.fan_rpm);
  end else
  begin
    MonVal[MV_FTGT].Caption := '-';
    MonVal[MV_FMIN].Caption := '-';
    MonVal[MV_FRPM].Caption := '-';
  end;
  MonVal[MV_FFAIL].Caption := YesNo(m.fan_fail, 'YES', 'no');
  if m.fan_fail <> 0 then MonVal[MV_FFAIL].Font.Color := clRed else MonVal[MV_FFAIL].Font.Color := clWindowText;

  for i := 0 to FAIL_NUM - 1 do
  begin
    if (m.fails and (1 shl i)) <> 0 then
    begin
      FailLbl[i].Font.Color := clRed;
      FailLbl[i].Font.Style := [fsBold];
    end else
    begin
      FailLbl[i].Font.Color := clGray;
      FailLbl[i].Font.Style := [];
    end;
  end;

  ShowSet(m);
end;

procedure TForm1.StartLog;
var
  fn: string;
begin
  fn := ExtractFilePath(ParamStr(0)) + 'log_' + FormatDateTime('yyyymmdd_hhnnss', Now) + '.csv';
  AssignFile(LogF, fn);
  {$I-}
  Rewrite(LogF);
  {$I+}
  if IOResult <> 0 then
  begin
    ShowMessage('Cannot create ' + fn);
    CheckBox4.Checked := false;
    exit;
  end;

  {$I-}
  Writeln(LogF, 'time;t,s;mode;gen;link;ready;fails;Vin,V;Fin,Hz;Iin,A;Pin,W;Vout,V;Iout,A;Pout,W;Ilim,A;' +
                'SetU,V;SetI,A;Iset,A;Pset,W;Tin,C;Tout,C;Eff,%;status;' +
                'FanSet,%;FanTgt,%;FanRpm;FanFail;event');
  {$I+}
  IOResult;

  LogOn := true;
  LogT0 := GetTickCount;
  AddEvent('CSV log: ' + fn);
  if MonValid then LogLine(Prev, 'log start');
end;

procedure TForm1.StopLog;
begin
  if not LogOn then exit;
  LogOn := false;
  {$I-}
  CloseFile(LogF);
  {$I+}
  IOResult;
  AddEvent('CSV log stopped');
end;

procedure TForm1.LogLine(const m: TMonitor; ev: string);
var
  s: string;
begin
  if not LogOn then exit;

  s := FormatDateTime('hh:nn:ss.zzz', Now) + ';' +
       CsvF((GetTickCount - LogT0) / 1000.0, 1) + ';' +
       ModeName(m.mode) + ';' +
       IntToStr(m.gen) + ';' +
       IntToStr(m.link) + ';' +
       IntToStr(m.ready) + ';' +
       IntToStr(m.fails) + ';' +
       CsvF(m.tel.in_v, 1) + ';' +
       CsvF(m.tel.in_f, 2) + ';' +
       CsvF(m.tel.in_i, 2) + ';' +
       CsvF(m.tel.in_p, 0) + ';' +
       CsvF(m.tel.out_v, 2) + ';' +
       CsvF(m.tel.out_i, 2) + ';' +
       CsvF(m.tel.out_p, 0) + ';' +
       CsvF(m.tel.i_lim, 1) + ';' +
       CsvF(m.set_v, 1) + ';' +
       CsvF(m.set_i, 1) + ';' +
       CsvF(m.iset, 1) + ';' +
       CsvF(m.pset, 0) + ';' +
       CsvF(m.tel.t_in, 0) + ';' +
       CsvF(m.tel.t_out, 0) + ';' +
       CsvF(m.tel.eff, 1) + ';' +
       IntToHex(m.tel.status, 8) + ';' +
       IntToStr(m.fan_set) + ';' +
       IntToStr(m.fan_tgt) + ';' +
       IntToStr(m.fan_rpm) + ';' +
       IntToStr(m.fan_fail) + ';' +
       ev;

  {$I-}
  Writeln(LogF, s);
  Flush(LogF);
  {$I+}
  if IOResult <> 0 then
  begin
    AddEvent('CSV write error');
    StopLog;
    CheckBox4.Checked := false;
  end;
end;

procedure TForm1.SendKey(aKey: byte);
var
  s: string;
begin
  Avr.txDataBuf[0] := aKey;
  Avr.txDataBuf[1] := 0;
  if GetKeyState(VK_SHIFT) < 0 then Avr.txDataBuf[1] := 1;

  if not Avr.TxPack(7, 2, MSG_LEN) then
  begin
    CtlMsg.Caption := 'No answer';
    exit;
  end;

  s := RxMsg;
  CtlMsg.Caption := s;
end;

procedure TForm1.BtnUpClick(Sender: TObject);
begin
  SendKey(1);
end;

procedure TForm1.BtnDnClick(Sender: TObject);
begin
  SendKey(2);
end;

procedure TForm1.BtnFailResetClick(Sender: TObject);
var
  s: string;
begin
  if not Avr.TxPack(8, 2, MSG_LEN) then
  begin
    CtlMsg.Caption := 'No answer';
    exit;
  end;

  s := RxMsg;
  if s = '' then s := 'Fail reset';
  CtlMsg.Caption := s;
  AddEvent('Fail reset: ' + s);
end;

procedure TForm1.BtnNewDevClick(Sender: TObject);
var
  s: string;
begin
  if MessageDlg('Write offline set points (Vnorm, Istart) to EEPROM of PS?',
                mtConfirmation, [mbYes, mbNo], 0) <> mrYes then exit;

  if not Avr.TxPack(10, 2, MSG_LEN) then
  begin
    CtlMsg.Caption := 'No answer';
    exit;
  end;

  s := RxMsg;
  if s = '' then s := 'Writing to PS...';
  CtlMsg.Caption := s;
  AddEvent('New device: ' + s);
end;

function TForm1.ReadCfg: boolean;
begin
  Result := false;
  if not Avr.TxPack(3, 2, SizeOf(TCfg)) then
  begin
    CfgMsg.Caption := 'No answer';
    exit;
  end;

  Move(Avr.rxDataBuf[0], CfgRd, SizeOf(TCfg));
  CfgValid := true;
  CfgToUi(CfgRd);
  CfgMsg.Caption := 'Read  ' + TimeToStr(Time);
  Result := true;
end;

procedure TForm1.CfgToUi(const c: TCfg);
var
  i: integer;
  v: double;
begin
  for i := 0 to CFG_NUM - 1 do
  begin
    v := CfgGet(c, i);
    if Pars[i].Kind = 2 then
    begin
      if (v >= 0) and (v < ParCombo[i].Items.Count) then ParCombo[i].ItemIndex := Round(v)
      else ParCombo[i].ItemIndex := -1;
    end else ParEdit[i].Text := FmtF(v, Pars[i].Dp);
  end;
end;

function TForm1.UiToCfg(var c: TCfg): boolean;
var
  i: integer;
  v: double;
begin
  Result := false;

  for i := 0 to CFG_NUM - 1 do
  begin
    if Pars[i].Kind = 2 then
    begin
      v := ParCombo[i].ItemIndex;
      if v < 0 then
      begin
        ShowMessage(Pars[i].Name + ': not selected');
        exit;
      end;
    end else
    begin
      if not ParseF(ParEdit[i].Text, v) then
      begin
        ShowMessage(Pars[i].Name + ': wrong number');
        PageControl1.ActivePage := TabSheet2;
        ParEdit[i].SetFocus;
        exit;
      end;

      if Pars[i].Dp = 1 then v := Round(v * 10) / 10 else v := Round(v);

      if (v < Pars[i].Mn - 0.001) or (v > Pars[i].Mx + 0.001) then
      begin
        ShowMessage(Pars[i].Name + ': range ' + FmtF(Pars[i].Mn, Pars[i].Dp) + ' .. ' + FmtF(Pars[i].Mx, Pars[i].Dp));
        PageControl1.ActivePage := TabSheet2;
        ParEdit[i].SetFocus;
        exit;
      end;
    end;

    CfgSet(c, i, v);
  end;

  Result := true;
end;

procedure TForm1.BtnCfgReadClick(Sender: TObject);
begin
  ReadCfg;
end;

procedure TForm1.BtnCfgWriteClick(Sender: TObject);
var
  c: TCfg;
  s: string;
begin
  if not CfgValid then
  begin
    ShowMessage('Read settings first');
    exit;
  end;

  c := CfgRd;
  if not UiToCfg(c) then exit;

  Move(c, Avr.txDataBuf[0], SizeOf(TCfg));
  if not Avr.TxPack(4, SizeOf(TCfg), MSG_LEN) then
  begin
    CfgMsg.Caption := 'No answer';
    exit;
  end;

  s := RxMsg;
  if s <> '' then
  begin
    CfgMsg.Caption := 'Not written';
    ShowMessage('Not written:' + #13#10 + s);
    exit;
  end;

  AddEvent('Settings written');
  if ReadCfg then CfgMsg.Caption := 'Written and saved  ' + TimeToStr(Time);
end;

procedure TForm1.BtnCfgDefClick(Sender: TObject);
begin
  if MessageDlg('Restore factory defaults of all settings?',
                mtConfirmation, [mbYes, mbNo], 0) <> mrYes then exit;

  if not Avr.TxPack(6, 2, MSG_LEN) then
  begin
    CfgMsg.Caption := 'No answer';
    exit;
  end;

  AddEvent('Factory reset');
  if ReadCfg then CfgMsg.Caption := 'Defaults loaded  ' + TimeToStr(Time);
end;

end.
