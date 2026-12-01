program RSP;

uses
  Forms,
  main in 'main.pas' {MainForm},
  ClrDlg in 'ClrDlg.pas' {ColorSensorDlg},
  kernel in 'kernel.pas',
  NDlg in 'NDlg.pas' {NSensorDlg},
  About in 'About.pas' {AboutBox};

{$R *.RES}

begin
  Application.Initialize;
  Application.Title := 'Растущие пирамидальные сети';
  Application.CreateForm(TMainForm, MainForm);
  Application.Run;
end.
