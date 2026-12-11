program SysMon;

uses
  Forms,
  SysMain in 'SysMain.pas' {Form1},
  hdutils in 'hdutils.pas',
  ComUtil in 'ComUtil.pas',
  av_con in 'av_con.pas';

{$R *.RES}

begin
  Application.Initialize;
  Application.Title := 'SysMon';
  Application.CreateForm(TForm1, Form1);
  Application.Run;
end.
