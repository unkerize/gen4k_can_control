unit comutil;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls,ExtCtrls, hdutils;

//-----------------------------------------------------------------------------
//TSerial class
//-----------------------------------------------------------------------------
const
 serial_tx_buf_size = 1024;
 serial_rx_buf_size = 1024;

 SERIAL_OK = 0;
 SERIAL_PORT_STR_INCORRECT = 1;
 SERIAL_PORT_OPEN_ERROR    = 2;
 SERIAL_GET_PARAMS_ERROR   = 3;
 SERIAL_SET_PARAMS_ERROR   = 4;
 SERIAL_SET_TIMEOUTS_ERROR = 5;

 SERIALPACKS_OK = 0;
 SERIALPACKS_CRC_ERROR     = 1;
 SERIALPACKS_TIMEOUT_ERROR = 2;
 SERIALPACKS_RXSIZE_ERROR  = 3;


// StopBits
// ONESTOPBIT
// ONE5STOPBITS
// TWOSTOPBITS

// Parity
// EVENPARITY
// MARKPARITY
// NOPARITY
// ODDPARITY

type
 TSerial = class (TObject)

  txBuffer:packed array[0..serial_tx_buf_size-1] of byte;
  rxBuffer:packed array[0..serial_rx_buf_size-1] of byte;

  PortNum:string;

  BaudRate:dword;
  WordSize:integer; // 4..8
  StopBits:integer; //
  Parity:integer;   //

  Status:integer;
  devHandle:THandle;

  CharTimeOut:word;

  OpenStatus:boolean;

  constructor Create;

  function Open(aPortNum:string; aBaudRate:dword; aWordSize:integer; aStopBits:integer; aParity:integer):boolean;
  procedure Close;

  destructor Destroy; override;

  function Send(Size:word):boolean;
  function Recieve(Size:word):word;

  function Reset:boolean;
  function ControlRTS(state:integer):boolean;
  function ControlDTR(state:integer):boolean;
  function setRTS:boolean;
  function clrRTS:boolean;
  function setDTR:boolean;
  function clrDTR:boolean;
  function getCTS:integer;  // 0/1, if err:-1
  function getDSR:integer;  // 0/1, if err:-1
  function getRING:integer; // 0/1, if err:-1
  function getCD:integer;   // 0/1, if err:-1
 end;

//************************************************

const
 stAllOk = 0;
 stError = 1;

//Possible baude rates
//'50','110','150','300','600','1200','1800','2000',
//'2400','3600','4800','7200','9600','19200','38400','115200','230400'
type
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
TSerialPacks = class(TObject)
    Status:integer;

    CrcCheck:integer;
    txCrc,rxCrc:word;

    RxTx:boolean;

    ComDev:TSerial;

    TimeOutValue:longword;
    AckTimeOut:longword;

    TryNumber:integer;

    TxSize:word;
    RxSize:word;

    constructor Create(aSerial:TSerial);
    destructor Destroy; override;

    function SendPacket(TxPacketSize:word; RxPacketSize:word):boolean;
    procedure SetCfg(aCrcCheck:integer; aAckTimeOut:integer; aTryNum:integer);
  end;
 //-------------------------------------------------------------------------------
 // Unit details
 //-------------------------------------------------------------------------------

implementation
//--- TComDevice -- implementation----------------------
constructor TSerial.Create;
begin
  inherited Create;

  OpenStatus := false;
end;

function TSerial.Open(aPortNum:string; aBaudRate:dword; aWordSize:integer; aStopBits:integer; aParity:integer):boolean;
var
  comStr:pchar;
  DCBList:TDCB;
  TimeOuts:TCommTimeOuts;
begin
  Status := SERIAL_OK;
  Open := false;

  if OpenStatus then
  begin
   Open := false;
   exit;
  end;

  PortNum := aPortNum;
  BaudRate := aBaudRate;
  WordSize := aWordSize;
  StopBits := aStopBits;
  Parity := aParity;

  CharTimeOut := 1000 div (BaudRate div 10) + 1;

  if not (length(PortNum) in [4..5]) then
   begin
     Status := SERIAL_PORT_STR_INCORRECT;
     exit;
   end;

  comStr := StrAlloc(5);
  StrPCopy(comStr,PortNum);

  devHandle := CreateFile(comStr,GENERIC_READ or GENERIC_WRITE,
                       0,nil,OPEN_EXISTING,0, 0);

  if devHandle = INVALID_HANDLE_VALUE then
   begin
     Status := SERIAL_PORT_OPEN_ERROR;
     exit;
   end;

  if not GetCommState(devHandle, DCBList) then
   begin
     Status := SERIAL_GET_PARAMS_ERROR;
     exit;
   end;

  DCBList.BaudRate := BaudRate;
  DCBList.ByteSize := WordSize;
  DCBList.StopBits := StopBits;
  DCBList.Parity   := Parity;

  if not SetCommState(devHandle, DCBList) then
   begin
     Status := SERIAL_SET_PARAMS_ERROR;
     exit;
   end;

  TimeOuts.ReadIntervalTimeout := 0;//CharTimeOut+1;
  TimeOuts.ReadTotalTimeoutMultiplier := CharTimeOut+5;//5
  TimeOuts.ReadTotalTimeoutConstant := 10;//CharTimeOut*2;

  TimeOuts.WriteTotalTimeoutMultiplier := 0;
  TimeOuts.WriteTotalTimeoutConstant := 0;
  if not SetCommTimeOuts(devHandle, TimeOuts) then
   begin
     Status := SERIAL_SET_TIMEOUTS_ERROR;
     exit;
   end;

  OpenStatus := true;

  Open := true;
end;

procedure TSerial.Close;
begin
  if not OpenStatus then exit;

  CloseHandle(devHandle);

  OpenStatus := false;
end;


function TSerial.Send(Size:word):boolean;
var
  tmp:boolean;
  written:dword;
begin
  tmp := WriteFile(devHandle, txBuffer, Size, Written, nil);
  tmp := tmp and (Written = Size);
  Send := tmp;
end;

function TSerial.Recieve(Size:word):word;
var
  Read:dword;
begin
  ReadFile(devHandle, rxBuffer, Size, Read, nil);
  Recieve := Read;
end;

function TSerial.Reset:boolean;
var
  res:longbool;
begin
  res := PurgeComm(devHandle,
              PURGE_TXABORT or PURGE_RXABORT or
              PURGE_TXCLEAR or PURGE_RXCLEAR);
  Reset := res;
end;

function TSerial.ControlRTS(state:integer):boolean;
var
  res:longbool;
begin
  if state = 0 then res := EscapeCommFunction(devHandle, 4)   //CLRRTS = 4;
               else res := EscapeCommFunction(devHandle, 3);  //SETRTS = 3;
  ControlRTS := res;
end;

function TSerial.ControlDTR(state:integer):boolean;
var
  res:longbool;
begin
  if state = 0 then res := EscapeCommFunction(devHandle, 6)  //CLRDTR = 6;
               else res := EscapeCommFunction(devHandle, 5); //SETDTR = 5;
  ControlDTR := res;
end;

function TSerial.setRTS:boolean;
var
  res:longbool;
begin
  res := EscapeCommFunction(devHandle, 3); //SETRTS = 3;
  setRTS := res;
end;

function TSerial.clrRTS:boolean;
var
  res:longbool;
begin
  res := EscapeCommFunction(devHandle, 4); //CLRRTS = 4;

  clrRTS := res;
end;

function TSerial.setDTR:boolean;
var
  res:longbool;
begin
  res := EscapeCommFunction(devHandle, 5); //SETDTR = 5;
  setDTR := res;
end;

function TSerial.clrDTR:boolean;
var
  res:longbool;
begin
  res := EscapeCommFunction(devHandle, 6); //CLRDTR = 6;
  clrDTR := res;
end;


function TSerial.getCTS:integer;
var
  res:longbool;
  state:dword;
begin
  getCTS := -1;

  res := GetCommModemStatus(devHandle, state);

  if not res then exit;

  if (state and MS_CTS_ON) <> 0 then getCTS := 1 else getCTS := 0;
end;

function TSerial.getDSR:integer;
var
  res:longbool;
  state:dword;
begin
  getDSR := -1;

  res := GetCommModemStatus(devHandle, state);

  if not res then exit;

  if (state and MS_DSR_ON) <> 0 then getDSR := 1 else getDSR := 0;
end;

function TSerial.getRING:integer;
var
  res:longbool;
  state:dword;
begin
  getRING := -1;

  res := GetCommModemStatus(devHandle, state);

  if not res then exit;

  if (state and MS_RING_ON) <> 0 then getRING := 1 else getRING := 0;
end;

function TSerial.getCD:integer;
var
  res:longbool;
  state:dword;
begin
  getCD := -1;

  res := GetCommModemStatus(devHandle, state);

  if not res then exit;

  if (state and MS_RLSD_ON) <> 0 then getCD := 1 else getCD := 0;
end;




destructor TSerial.Destroy;
begin
  CloseHandle(devHandle);

  inherited Destroy;
end;


constructor TSerialPacks.Create(aSerial:TSerial);
begin
  Status := SERIALPACKS_OK;

  CrcCheck := 0;
  TimeOutValue := 500;
  AckTimeOut   := 500;
  TryNumber := 3;

  RxTx := false;

  ComDev := aSerial;
end;

procedure TSerialPacks.SetCfg(aCrcCheck:integer; aAckTimeOut:integer; aTryNum:integer);
begin
  CrcCheck := aCrcCheck;
  AckTimeOut := aAckTimeOut;
  TryNumber := aTryNum;
end;

destructor TSerialPacks.Destroy;
begin
  inherited Destroy;

  ComDev.Destroy;
end;

{*************************************************************************}
function TSerialPacks.SendPacket(TxPacketSize:word; RxPacketSize:word):boolean;
var
   TryCount:integer;
   StartTimeOut:longword;
   ExpectedRxSize:word;
begin
  SendPacket := false;
  TxSize := TxPacketSize;

  ExpectedRxSize := RxPacketSize;

  case CrcCheck of
  0: begin
     end;

  1: begin
       ExpectedRxSize := RxPacketSize + 1;
       TxCrc := MakeCrcBuf(@ComDev.txBuffer,TxSize);
       ComDev.txBuffer[TxSize] := TxCrc;
       TxSize := TxSize + 1;
     end;

  2: begin
       ExpectedRxSize := RxPacketSize + 2;
       txCrc := MakeCrc16Buf(ComDev.txBuffer,TxSize);
       ComDev.txBuffer[TxSize]   := lo(txCrc);
       ComDev.txBuffer[TxSize+1] := hi(txCrc);
       TxSize := TxSize + 2;
     end;
  end;

  TryCount := 0;

  TimeOutValue := ComDev.CharTimeOut*(RxPacketSize+4); // ~~~ 10

  repeat
    ComDev.Reset;
    ComDev.Send(TxSize);
    if RxTx then ComDev.Recieve(TxSize);

    RxSize := 0;
    StartTimeOut := GetTickCount;

    repeat
      RxSize := ComDev.Recieve(ExpectedRxSize);
    until (RxSize <> 0) or ((GetTickCount - StartTimeOut) > TimeOutValue);

    inc(TryCount);
  until (RxSize <> 0) or (TryCount = TryNumber);

  if RxSize = 0 then
  begin
    Status := SERIALPACKS_TIMEOUT_ERROR;
    exit;
  end;

  case CrcCheck of
  0: begin
       if (RxSize < 1) then
        begin
          Status := SERIALPACKS_RXSIZE_ERROR;
          exit;
        end;
     end;

  1: begin
       if (RxSize < 2) then
        begin
          Status := SERIALPACKS_RXSIZE_ERROR;
          exit;
        end;

       rxCrc := MakeCrcBuf(@ComDev.rxBuffer,RxSize-1);
       
       if rxCrc <> ComDev.rxBuffer[RxSize-1] then
        begin
          Status := SERIALPACKS_CRC_ERROR;
          exit;
        end;

       RxSize := RxSize - 1;
     end;
  2: begin
       if (RxSize < 3) then
        begin
          Status := SERIALPACKS_RXSIZE_ERROR;
          exit;
        end;

       rxCrc := MakeCrc16Buf(ComDev.rxBuffer,RxSize-2);

       if rxCrc <> (ComDev.rxBuffer[RxSize-2] or (ComDev.rxBuffer[RxSize-1] shl 8)) then
        begin
          Status := SERIALPACKS_CRC_ERROR;
          exit;
        end;
        
       RxSize := RxSize - 2;
     end;
  end;

  if RxPacketSize <> RxSize then
   begin
     Status := SERIALPACKS_RXSIZE_ERROR;
     exit;
   end;

  Status := SERIALPACKS_OK;
  SendPacket := true;
end;

end.

