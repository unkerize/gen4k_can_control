unit hdutils;

interface
 //-------------------------------------------------------------------------------
 // Utils
 //-------------------------------------------------------------------------------
  function MakeCrcBuf(aBuffer:pointer;aSize:longint):byte;
  function MakeCrc16Buf(aBuffer:array of byte;aSize:longint):word;
  function CalcCRC(CRCin,Ain:byte):byte;

  function Hex2StrWord ( w : word) : string;
  function Hex2StrByte ( w : byte) : string;
  function Str2HEX (s:string):word;
  function BIN2Str ( b : byte) : string;
  function Str2BIN (s:string):byte;

  function ValidateByte(aStr:string; aMinValue, aMaxValue:byte; var aValue:byte):boolean;
  function ValidateWord(aStr:string; aMinValue, aMaxValue:word; var aValue:word):boolean;
  function ValidateInteger(aStr:string; aMinValue, aMaxValue:integer; var aValue:integer):boolean;
  function ValidateFloat(aStr:string; aMinValue, aMaxValue:double; var aValue:double):boolean;

implementation
  uses Windows;

 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
function CalcCRC(CRCin,Ain:byte):byte;
var  A,CRC:byte;
     i:byte;
     Bits:byte;
     C:byte;

 procedure RRC(var x:byte);
 var F:byte;
 begin
   F := C;
   C := x and 1;
   x := x shr 1;
   if F = 1 then x := x or 128;
 end;

begin
  C := 0;
  A := Ain;
  CRC := CRCIn;
  Bits := A;
  for i := 1 to 8 do
    begin
      A := A xor CRC;
      rrc(A);
      A := CRC;
      if C = 1 then A := A xor $18;
      rrc(A);
      CRC := A;
      A := Bits;
      A := A shr 1;
      Bits := A;
   end;
   CalcCRC := CRC;
end;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
function MakeCrcBuf(aBuffer:pointer;aSize:longint):byte;
var
  RunCrc :byte;
  BufCounter :longint;
begin
  MakeCrcBuf := 0;
  RunCrc := 0;
  if (aSize = 0) or (aBuffer = nil) then exit;
  for BufCounter := 0 to aSize -  1 do
    RunCrc := CalcCRC(RunCrc,byte(pointer(longint(aBuffer)+BufCounter)^));

  MakeCrcBuf := RunCrc;
end;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
function MakeCrc16Buf(aBuffer:array of byte;aSize:longint):word;
var
  RunCrcLo :byte;
  RunCrcHi :byte;
  Carry1, Carry2:byte;
  i,j:integer;
begin
  MakeCrc16Buf := 0;
  RunCrcLo := 255;
  RunCrcHi := 255;

  if (aSize = 0) then exit;

  for i := 0 to aSize -  1 do
   begin
     RunCrcLo := RunCrcLo xor aBuffer[i];
     for j := 0 to 7 do
       begin
         Carry1 := (RunCrcHi and 1);
         Carry2 := (RunCrcLo and 1);
         RunCrcHi := (RunCrcHi shr 1);
         RunCrcLo := (RunCrcLo shr 1) or (Carry1 shl 7) ;
         if (Carry2 = 1) then
          begin
            RunCrcLo := RunCrcLo xor 1;
            RunCrcHi := RunCrcHi xor $a0;
          end;
       end;
   end;

  MakeCrc16Buf := (RunCrcHi shl 8) or RunCrcLo;
end;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
 function Hex2StrWord ( w : word) : string;
 const Hex : array [0..15] of char = ( '0','1','2','3','4','5','6','7',
                                       '8','9','A','B','C','D','E','F' ) ;
 var S : string;
     I : byte;
 Begin
   S:='';
   for I:=3 downto 0 do S:=S+Hex [ w shr (i shl 2) and $f ];
   Hex2StrWord:='0x'+S;
 End;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
 function Hex2StrByte ( w : byte) : string;
 const Hex : array [0..15] of char = ( '0','1','2','3','4','5','6','7',
                                       '8','9','A','B','C','D','E','F' ) ;
 var S : string;
     I : byte;
 Begin
   S:='';
   for I:=1 downto 0 do S:=S+Hex [ w shr (i shl 2) and $f ];
   Hex2StrByte:='0x'+S;
 End;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
 function Str2HEX (s:string):word;
 var a:word;
     l,i:byte;
     b:byte;
     sh:byte;
 begin
   b := 0;
   Str2HEX := 0;
   l := length(s);
   a := 0;
   if not l in [1..4] then  exit;
   for i := l  downto  1 do
     begin
       s[i] := UpCase(s[i]);
       if s[i] in ['0'..'9'] then b := (byte(s[i])-48) else
       if s[i] in ['A'..'F'] then b := (byte(s[i])-55) else exit;
       sh := (l-i) shl 2;
       a := a or (b shl sh);
     end;
   Str2HEX := a;
 end;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
 function BIN2Str ( b : byte) : string;
 const BIN : array [0..1] of char = ( '0','1') ;
 var S : string;
     I : byte;
 Begin
   S:='';
   for I:=7 downto 0 do
       s := s + BIN [(b shr i) and 1];
   BIN2Str:=S+'B';
 End;
 //---------------------------------------------------------------------------
 //
 //---------------------------------------------------------------------------
 function Str2BIN (s:string):byte;
 var a:word;
     l,i:byte;
     b:byte;
 begin
   b := 0;
   Str2BIN := 0;
   l := length(s);
   a := 0;
   if not l in [1..8] then  exit;
   for i := 1  to  l do
     begin
       if s[i] in ['0'..'1'] then b := (byte(s[i])-48);
       a := a or (b shl (l-i));
     end;
   Str2BIN := a;
 end;
//---------------------------------------------------------------------------
//
//---------------------------------------------------------------------------
function ValidateByte(aStr:string; aMinValue, aMaxValue:byte; var aValue:byte):boolean;
var
  Code:integer;
begin
  ValidateByte := false;
  val(aStr,aValue,Code);
  if Code <> 0 then exit;

  if (aValue < aMinValue) or (aValue > aMaxValue) then exit;

  ValidateByte := true;
end;
//---------------------------------------------------------------------------
function ValidateWord(aStr:string; aMinValue, aMaxValue:word; var aValue:word):boolean;
var
  Code:integer;
begin
  ValidateWord := false;
  val(aStr,aValue,Code);
  if Code <> 0 then exit;

  if (aValue < aMinValue) or (aValue > aMaxValue) then exit;

  ValidateWord := true;
end;
//---------------------------------------------------------------------------
function ValidateInteger(aStr:string; aMinValue, aMaxValue:integer; var aValue:integer):boolean;
var
  Code:integer;
begin
  ValidateInteger := false;
  val(aStr,aValue,Code);
  if Code <> 0 then exit;

  if (aValue < aMinValue) or (aValue > aMaxValue) then exit;

  ValidateInteger := true;
end;
//---------------------------------------------------------------------------

function ValidateFloat(aStr:string; aMinValue, aMaxValue:double; var aValue:double):boolean;
var
  Code:integer;
begin
  ValidateFloat := false;
  val(aStr,aValue,Code);
  if Code <> 0 then exit;

  if (aValue < aMinValue) or (aValue > aMaxValue) then exit;

  ValidateFloat := true;
end;
//---------------------------------------------------------------------------
// <process Prio>
// HIGH_PRIORITY_CLASS
// IDLE_PRIORITY_CLASS
// NORMAL_PRIORITY_CLASS
// REALTIME_PRIORITY_CLASS
// <thread Prio>
// THREAD_PRIORITY_ABOVE_NORMAL
// THREAD_PRIORITY_BELOW_NORMAL
// THREAD_PRIORITY_HIGHEST
// THREAD_PRIORITY_IDLE
// THREAD_PRIORITY_LOWEST
// THREAD_PRIORITY_NORMAL
// THREAD_PRIORITY_TIME_CRITICAL


function RisePriority(processPrio, threadPrio:dword):boolean;
var
  ThreadHandle:dword;
  ProcessHandle:dword;
begin
  RisePriority := false;
  
  ThreadHandle := GetCurrentThread;
  ProcessHandle := GetCurrentProcess;

  if not SetPriorityClass(ProcessHandle, processPrio) then
   begin
     RisePriority := false;
     exit;
   end;

  if not SetThreadPriority(ThreadHandle, threadPrio) then
   begin
     RisePriority := false;
     exit;
   end;
end;

end.
