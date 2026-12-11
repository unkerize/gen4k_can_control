program AvrLt;

uses
  Forms,
  AvrMain in 'AvrMain.pas' {Form1},
  hdutils in 'hdutils.pas';

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TForm1, Form1);
  Application.Run;
end.
