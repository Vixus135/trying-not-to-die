unit NDlg;

interface

uses Windows, SysUtils, Classes, Graphics, Forms, Controls, StdCtrls, 
  Buttons, ExtCtrls, Spin, Kernel;

type
  TNSensorDlg = class(TForm)
    OKBtn: TButton;
    CancelBtn: TButton;
    Bevel1: TBevel;
    Label1: TLabel;
    Label2: TLabel;
    SpinEdit1: TSpinEdit;
    Label3: TLabel;
    SpinEdit2: TSpinEdit;
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
    procedure OKBtnClick(Sender: TObject);
  private
    { Private declarations }
    Sensor : TNodeItem;
  public
    { Public declarations }
    constructor Create( ASensor : TNodeItem);
  end;

implementation

{$R *.DFM}
constructor TNSensorDlg.Create;
begin
  inherited Create(Application);
  Sensor:=ASensor;
  SpinEdit1.Value:=Sensor.RangeMin;
  SpinEdit2.Value:=Sensor.RangeMax;
end;

procedure TNSensorDlg.FormClose(Sender: TObject; var Action: TCloseAction);
begin
  Action:=caFree;
end;

procedure TNSensorDlg.OKBtnClick(Sender: TObject);
begin
  Sensor.RangeMin:=SpinEdit1.Value;
  Sensor.RangeMax:=SpinEdit2.Value;
  Close;
end;

end.
