unit ClrDlg;

interface

uses Windows, SysUtils, Classes, Graphics, Forms, Controls, StdCtrls, 
  Buttons, ExtCtrls, Kernel;

type
  {$WARNINGS OFF}
  TColorSensorDlg = class(TForm)
    OKBtn: TButton;
    CancelBtn: TButton;
    Bevel1: TBevel;
    ColorPaintBox: TPaintBox;
    Label1: TLabel;
    procedure ColorPaintBoxPaint(Sender: TObject);
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
    procedure ColorPaintBoxMouseDown(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure ColorPaintBoxMouseMove(Sender: TObject; Shift: TShiftState;
      X, Y: Integer);
    procedure ColorPaintBoxMouseUp(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure OKBtnClick(Sender: TObject);
  private
    { Private declarations }
    Drag              : Integer;
    function A1000toPxl(A:Integer):Integer;
    function PxlToA1000(R:Integer):Integer;
  public
    { Public declarations }
    RangeMin,RangeMax : Integer;
    Sensor            : TNodeItem;

    constructor       Create( ASensor : TNodeItem );
  end;
  {$WARNINGS ON}

implementation
uses Main;

{$R *.DFM}

function TColorSensorDlg.A1000toPxl(A:Integer):Integer;
begin
  result:=1+(ColorPaintBox.Width-3)*A div 1000;
end;

function TColorSensorDlg.PxlToA1000(R:Integer):Integer;
begin
  result:=(R-1)*1000 div (ColorPaintBox.Width-3);
end;

constructor TColorSensorDlg.Create;
begin
  inherited Create(Application);
  Drag:=0;
  Sensor:=ASensor;
  RangeMin:=A1000toPxl(Sensor.RangeMin);
  RangeMax:=A1000toPxl(Sensor.RangeMax);
end;


procedure TColorSensorDlg.ColorPaintBoxPaint(Sender: TObject);
var
  i,W,H : Integer;
  A   : Single;
  Color : TColor;
begin
  with ColorPaintBox.Canvas do
  begin
    W:=ColorPaintBox.Width;
    H:=ColorPaintBox.Height;
    for i:=1 to W-2 do
    begin
      A:=i/(W-3);
      Color:=GetColorTempColor(A);
      if (i<RangeMin) or (i>RangeMax) then
        Color:=RGB(Color and $FF shr 1,
                   Color shr 8 and $FF shr 1,
                   Color shr 16 and $FF shr 1);
      Brush.Color:=Color;
      FillRect(Rect(i,1,i+1,H-1));
    end;
    Pen.Color:=0;
    Brush.Style:=bsClear;
    Rectangle(0,0,W,H);

    Brush.Color:=clWhite;

    Polygon([POINT(RangeMin,H-8),POINT(RangeMin+4,H),POINT(RangeMin-4,H)]);
    Polygon([POINT(RangeMax,H-8),POINT(RangeMax+4,H),POINT(RangeMax-4,H)]);
  end;
end;

procedure TColorSensorDlg.FormClose(Sender: TObject;
  var Action: TCloseAction);
begin
  Action:=caFree;
end;

procedure TColorSensorDlg.ColorPaintBoxMouseDown(Sender: TObject;
  Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  if abs(X - RangeMin)<=4 then Drag:=1
  else
  if abs(X - RangeMax)<=4 then Drag:=2
  else
    Drag:=0;
end;

procedure TColorSensorDlg.ColorPaintBoxMouseMove(Sender: TObject;
  Shift: TShiftState; X, Y: Integer);
begin
  case Drag of
    1:begin
        RangeMin:=X;
        if RangeMin<1 then RangeMin:=1
        else
        if RangeMin>RangeMax then RangeMin:=RangeMax;
        ColorPaintBoxPaint(nil);
      end;
    2:begin
        RangeMax:=X;
        if RangeMax>ColorPaintBox.Width-2 then RangeMax:=ColorPaintBox.Width-2
        else
        if RangeMax<RangeMin then RangeMax:=RangeMin;
        ColorPaintBoxPaint(nil);
      end;
  end;
end;

procedure TColorSensorDlg.ColorPaintBoxMouseUp(Sender: TObject;
  Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  Drag:=0;
end;

procedure TColorSensorDlg.OKBtnClick(Sender: TObject);
begin
  Sensor.RangeMin:=PxlToA1000(RangeMin);
  Sensor.RangeMax:=PxlToA1000(RangeMax);
end;

end.
