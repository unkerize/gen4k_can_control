unit av_con;

interface

uses classes, stdctrls, comctrls, ComUtil, Dialogs ;

const
  tx_buf_size = 1024;
  rx_buf_size = 1024;
//----------------------------------------------------------------------------
// Error codes
//----------------------------------------------------------------------------
  ercNoError           = 0;
  ercCannotOpenPort    = 1;
  ercNoFreePorts       = 2;
  ercIncorrectFormat   = 3;
  ercConnectionTimeOut = 4;
  ercTAvrNotAssigned   = 5;

  ercNumber = 6;

  ErrorList:array[0..ercNumber-1]of string =
  (
    'No Errors',
    'Cannot open port',
    'No free ports found',
    'Incorrect Numeric format',
    'Connection with device timeout',
    'TAvr not assigned'
  );
//----------------------------------------------------------------------------
// AVR Conn Structures
//----------------------------------------------------------------------------
 type
//  TAvrConnParams = record
  TAvrConnCfg = record
    AutoConnect:boolean;
    PortIndex:integer;
    BaudRate :longword;
    WordSize:integer;
    StopBits:integer;
    Parity:integer;
    TimeOut  :word;
    TryNumber:integer;
    CrcCheck :byte;
    BusAddr:byte;
    RxTx:boolean;
  end;

  TAvr = class(TPersistent)
    // visual properties
    ComList:TComboBox;
    Ready:TCheckBox;
    Act:TCheckBox;
    Ring:TCheckBox;
    Addr:TEdit;
    ppsLabel:TLabel;

    lostButton:TButton;
    StatusBar:TStatusBar;
    PortOpen:TButton;
    PortClose:TButton;
    //-------------------------------------------------------------------------
    // Buffers
    //-------------------------------------------------------------------------
    public

    txDataBuf:packed array[0..tx_buf_size-1] of byte;
    rxDataBuf:packed array[0..rx_buf_size-1] of byte;

    Device:TSerialPacks;

    procedure Init(portsNum:byte);
    procedure Lost;

    constructor Create;
    destructor Destroy ;override;

    procedure RiseError(ercCode:integer);
    function  TxPack(aFunc:byte; aTxDataSize:word; aRxDataSize:word ):boolean;
    function  Open:boolean;
    procedure Close;

  private
    Status:integer;
    AvrConnParams:TAvrConnCfg;

    ppsPrevTime:cardinal;
    ppsPacks:word;
    lostPacks:longint;

//    BusAddr:byte;

    function  DetectComms(maxPortsNum:integer):boolean;
    procedure LoadConfig;
    //-------------------------------------------------------
    { Private declarations }
    //-------------------------------------------------------
  end;


implementation
 uses windows, sysutils;

constructor TAvr.Create;
begin
  PortOpen   := nil;
  PortClose  := nil;
  lostButton := nil;

  Ready := nil;
  Act   := nil;
  Ring  := nil;

  ComList := nil;

  Addr := nil;
  ppsLabel := nil;
  StatusBar := nil;
end;

destructor TAvr.Destroy;
begin
  inherited Destroy;

  Close;
end;

procedure TAvr.Init(portsNum:byte);
begin
  if (PortOpen = nil) or
     (PortClose = nil) or
     (lostButton = nil) or
     (Ready = nil) or
     (Act = nil) or
     (Ring = nil) or
     (ComList = nil) or
     (Addr = nil) or
     (ppsLabel = nil) or
     (StatusBar = nil)
     then begin RiseError(ercNoFreePorts); halt; end;

  PortOpen.Enabled := true;
  PortClose.Enabled := false;
  ComList.ItemIndex := 0;

  avrConnParams.AutoConnect := false;;
  avrConnParams.PortIndex := ComList.ItemIndex;

  avrConnParams.BaudRate  := 9600; //'115200';
  avrConnParams.WordSize  := 8;
  avrConnParams.StopBits  := ONESTOPBIT;
  avrConnParams.Parity    := NOPARITY;

  avrConnParams.TimeOut   := 10;
  avrConnParams.TryNumber := 3;
  avrConnParams.CrcCheck  := 0;
//  avrConnParams.CrcType   := false;
  avrConnParams.BusAddr   := strtoint(Addr.Text);

  if not DetectComms(portsNum) then
   begin
     RiseError(ercNoFreePorts);
     halt;
   end;

  Device := TSerialPacks.Create(TSerial.Create);

  LoadConfig;
end;


// avrc Group of methods
//--------------------------------------------------------------------------
procedure TAvr.RiseError(ercCode:integer);
begin
  ShowMessage('Error: '+ErrorList[ercCode]);
end;
//--------------------------------------------------------------------------
function TAvr.DetectComms(maxPortsNum:integer):boolean;
var
  DeviceStr:string;
  TestComDev:THandle;
  i:integer;
begin
  Status := ercNoError;
  DetectComms := false;

  if maxPortsNum <= 0 then exit;

  for i := 0 to maxPortsNum - 1 do
   begin
     DeviceStr := 'COM'+inttostr(i+1);

     TestComDev := CreateFile(PChar(DeviceStr),GENERIC_READ or GENERIC_WRITE,
                       0,nil,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL, 0);
     if TestComDev <> INVALID_HANDLE_VALUE then ComList.Items.Add(DeviceStr);

     CloseHandle(TestComDev);
   end;

  if ComList.Items.Count = 0 then

   begin
     Status := ercNoFreePorts;
     exit;
   end;

  ComList.ItemIndex := 0;
  DetectComms := true;
end;

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
function TAvr.Open:boolean;
var
  s, s1, s2:string;
begin
  Status := ercNoError;
  Open := false;

  avrConnParams.PortIndex := ComList.ItemIndex;

  Device.ComDev.Open(ComList.Items[avrConnParams.PortIndex], avrConnParams.BaudRate,
                     avrConnParams.WordSize, avrConnParams.StopBits, avrConnParams.Parity);

  Device.TimeOutValue := avrConnParams.TimeOut;
  Device.TryNumber    := avrConnParams.TryNumber;
  Device.CrcCheck     := avrConnParams.CrcCheck;
  Device.RxTx         := avrConnParams.RxTx;
  Addr.Text       := inttostr(avrConnParams.BusAddr);
//  BusAddr  := avrConnParams.BusAddr;

  StatusBar.Panels[0].Text := 'PORT='+ComList.Items[avrConnParams.PortIndex];
  StatusBar.Panels[0].Text := StatusBar.Panels[0].Text + ',  BR='+inttostr(avrConnParams.BaudRate);

  s1 := 'S=1';
  if avrConnParams.StopBits = ONE5STOPBITS then s1 := 'S=1.5';
  if avrConnParams.StopBits = TWOSTOPBITS then s1 := 'S=2';

  s2 := 'P=no';
  if avrConnParams.Parity = EVENPARITY then s2 := 'P=even';
  if avrConnParams.Parity = MARKPARITY then s2 := 'P=mark';
  if avrConnParams.Parity = ODDPARITY  then s2 := 'P=odd';

  s := ',  ASYNC:D=' + inttostr(avrConnParams.WordSize) + ':'+s1 + ':'+s2;
  StatusBar.Panels[0].Text := StatusBar.Panels[0].Text + s;


  StatusBar.Panels[0].Text := StatusBar.Panels[0].Text + ',  TIMEOUT='+inttostr(avrConnParams.TimeOut);
  StatusBar.Panels[0].Text := StatusBar.Panels[0].Text + ',  TRYNUM='+inttostr(avrConnParams.TryNumber);
  StatusBar.Panels[0].Text := StatusBar.Panels[0].Text + ',  CRCCHK='+inttostr(byte(avrConnParams.CrcCheck));
  StatusBar.Panels[0].Text := StatusBar.Panels[0].Text + ',  RxTx='+inttostr(byte(avrConnParams.RxTx));

  PortOpen.Enabled := false;
  PortClose.Enabled := true;
  ComList.Enabled := false;

  Open := true;
end;
//--------------------------------------------------------------------------
procedure TAvr.Close;
begin
  Device.ComDev.Close;

  StatusBar.Panels[0].Text := 'Detach done';

  PortOpen.Enabled := true;
  PortClose.Enabled := false;
  ComList.Enabled := true;
end;
//--------------------------------------------------------------------------
procedure TAvr.LoadConfig;
var cfgFile:TStringList;
    i:integer;
    PortFind:boolean;
begin
  if not FileExists('config.txt') then exit;

  cfgFile := TStringList.Create;
  cfgFile.LoadFromFile('config.txt');

  if cfgFile.Values['autoconnect'] = '' then exit;
  if cfgFile.Values['comport'] = '' then exit;
  if cfgFile.Values['baudrate'] = '' then exit;
  if cfgFile.Values['timeout'] = '' then exit;
  if cfgFile.Values['trynumber'] = '' then exit;
  if cfgFile.Values['crccheck'] = '' then exit;
  if cfgFile.Values['rxtx'] = '' then exit;
//  if cfgFile.Values['crctype'] = '' then exit;
  if cfgFile.Values['busaddr'] = '' then exit;

  avrConnParams.AutoConnect  := boolean(strtoint(cfgFile.Values['autoconnect']));

  avrConnParams.BaudRate  := strtoint(cfgFile.Values['baudrate']);
  avrConnParams.WordSize  := strtoint(cfgFile.Values['wordsize']);

  avrConnParams.StopBits := ONESTOPBIT;
  if cfgFile.Values['stopbits'] = '1.5' then avrConnParams.StopBits := ONE5STOPBITS;
  if cfgFile.Values['stopbits'] = '2' then avrConnParams.StopBits := TWOSTOPBITS;

  avrConnParams.Parity := NOPARITY;
  if cfgFile.Values['parity'] = 'odd' then avrConnParams.Parity := ODDPARITY;
  if cfgFile.Values['parity'] = 'even' then avrConnParams.Parity := EVENPARITY;
  if cfgFile.Values['parity'] = 'mark' then avrConnParams.Parity := MARKPARITY;

  avrConnParams.TimeOut   := strtoint(cfgFile.Values['timeout']);
  avrConnParams.TryNumber := strtoint(cfgFile.Values['trynumber']);
  avrConnParams.CrcCheck  := strtoint(cfgFile.Values['crccheck']);
  avrConnParams.BusAddr   := strtoint(cfgFile.Values['busaddr']);
  avrConnParams.RxTx      := boolean(strtoint(cfgFile.Values['rxtx']));

  Addr.Text       := inttostr(avrConnParams.BusAddr);
  PortFind := false;

  for i := 0 to ComList.Items.Count - 1 do
    if UpperCase(cfgFile.Values['comport']) = UpperCase(ComList.Items[i]) then
      begin
        ComList.ItemIndex := i;
        PortFind := true;
        break;
      end;

  if PortFind then avrConnParams.PortIndex := ComList.ItemIndex;

  if avrConnParams.AutoConnect then Open;

  cfgFile.Free;
end;
//--------------------------------------------------------------------------
function TAvr.TxPack(aFunc:byte; aTxDataSize:word; aRxDataSize:word ):boolean;
var
  ppsTime:cardinal;
  ppsRate:cardinal;
  i:integer;
  aTxSize,aRxSize:word;
begin
  TxPack := false;

  if not PortClose.Enabled then exit;

  Device.ComDev.txBuffer[0] := strtoint(Addr.Text);  // Addr
  Device.ComDev.txBuffer[1] := aFunc;                // Func

  aTxSize := aTxDataSize + 2;
  aRxSize := aRxDataSize + 2;

  move(txDataBuf,Device.ComDev.txBuffer[2],aTxDataSize);

//  Device.ComDev.setDTR;
//  Device.ComDev.clrRTS;
  Ready.Checked := Device.SendPacket(aTxSize,aRxSize);
//  Device.ComDev.clrDTR;
//  Device.ComDev.setRTS;

  TxPack := Ready.Checked;

  if Ready.Checked then move(Device.ComDev.rxBuffer[2],rxDataBuf,aRxDataSize)
                       else for i:=0 to aRxDataSize-1 do rxDataBuf[i]:=255;

  if Ready.Checked then Act.Checked := not Act.Checked;

  if not Ready.Checked then inc(lostPacks);
  lostButton.Caption := 'Lost: '+ inttostr(lostPacks);

  if not Ready.Checked then exit;

  inc(ppsPacks);

  if ppsPacks < 100 then exit;

  ppsTime := (GetTickCount - ppsPrevTime);
  if ppsTime <> 0 then ppsRate := 1000*100 div ppsTime
    else ppsRate := 0;
  ppsPacks := 0;
  ppsPrevTime := GetTickCount;
  ppsLabel.Caption := inttostr(ppsRate);
end;


procedure TAvr.Lost;
begin
  lostPacks := 0;
  lostButton.Caption := 'Lost: '+ inttostr(lostPacks);
end;


END.
