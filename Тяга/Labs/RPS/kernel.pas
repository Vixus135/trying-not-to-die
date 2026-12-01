unit kernel;

interface
uses Windows,Classes, Graphics;

type
  TNodeItem = class;

  TNodeLink = class(TCollectionItem)
    public
      Node : TNodeItem;
  end;

  TNodeLinks = class(TCollection)
    private
      function GetLink( Index : Integer ) : TNodeLink;
    public
      property Links[ index : Integer ] : TNodeLink read GetLink; default;

      constructor Create;
      function    Add( Node : TNodeItem ):TNodeLink;
  end;

  TNodeType = (ntNode,ntColorSensor,ntNSensor,ntSizeSensor);
  TNodeItem = class(TCollectionItem)
    public
    _type             : TNodeType;
    UID               : Integer;
    Name              : string;
    X,Y               : Integer;
    RangeMin,RangeMax : Integer;
    Links             : TNodeLinks;
    Active            : Byte;
    ActiveCount       : Integer;

    constructor Create( Collection : TCollection); override;
    destructor  Destroy; override;
    procedure   Paint(Canvas : TCanvas);
    procedure   Tick;
  end;

  TNodeList = class(TCollection)
    public
      function GetNode(i:Integer):TNodeItem;
    public
      Modified : boolean;
      property Nodes[i:Integer] : TNodeItem read GetNode; default;
      constructor Create;
      procedure   Tick;
      function    Add(_type : TNodeType; X,Y:Integer):TNodeItem;
      procedure   Paint( Canvas : TCanvas);
      procedure   GetScrollRange(var RangeX, RangeY : Integer );
  end;

var
  ColorSensorBMP : TBitmap;
  NSensorBMP     : TBitmap;
  SizeSensorBMP  : TBitmap;
  SelectedObj    : TNodeItem = nil;

  function GetColorTempColor(A:Single):TColor;

implementation
uses Main;

function GetColorTempColor(A:Single):TColor;
begin
  A:=A*2*pi;
  result:=RGB(round($7F*cos(A)+$80),
                    round(-$7F*cos(A*2+0.8)+$80),
                    round(-$7F*cos(A*0.75)+$80));
end;

{ TNodeLinks }
function TNodeLinks.GetLink( Index : Integer ) : TNodeLink;
begin
  result:=TNodeLink(GetItem(Index));
end;

constructor TNodeLinks.Create;
begin
  inherited Create(TNodeLink);
end;

function    TNodeLinks.Add( Node : TNodeItem ):TNodeLink;
begin
  result:=TNodeLink(inherited Add);
  result.Node:=Node;
end;

{ TNodeItem }
constructor TNodeItem.Create( Collection : TCollection);
begin
  inherited;
  _type:=ntNode;
  X:=0; Y:=0;
  Name:='';
  RangeMin:=100; RangeMax:=500;
  Links:=TNodeLinks.Create;
  ActiveCount:=0;
end;

destructor  TNodeItem.Destroy;
var
  NodeList : TNodeList;
  i,j      : integer;
begin
  NodeList:=TNodeList(Collection);
  for i:=0 to NodeList.Count-1 do
  begin
    for j:=NodeList[i].Links.Count-1 downto 0 do
      if NodeList[i].Links[j].Node = Self then
        NodeList[i].Links[j].Free;
  end;
  Links.Free;
  inherited;
end;

procedure   TNodeItem.Paint(Canvas : TCanvas);
begin
  with Canvas do
  begin
    Pen.Color:=0;
    case Active of
      1:Brush.Color:=$80FF80;
      2:Brush.Color:=$8080FF;
      else
        Brush.Color:=clSilver;
    end;
    case _type of
      ntNode: Ellipse(X-10,Y-10,X+10,Y+10);
      ntColorSensor:
        begin
          Rectangle(X-10,Y-10,X+10,Y+10);
          Draw(X-6,Y-6,ColorSensorBMP);
        end;
      ntNSensor:
        begin
          Rectangle(X-10,Y-10,X+10,Y+10);
          Draw(X-6,Y-6,NSensorBMP);
        end;
      ntSizeSensor:
        begin
          Rectangle(X-10,Y-10,X+10,Y+10);
          Draw(X-6,Y-6,SizeSensorBMP);
        end;
    end;
    if Self = SelectedObj then DrawFocusRect(Rect(X-12,Y-12,X+12,Y+12));
  end;
end;

procedure   TNodeItem.Tick;
var
  i : Integer;
begin
  case _Type of
    ntNode:
      begin
        if Active=0 then
        begin
          Active:=ord(Links.Count>0);
          for i:=0 to Links.Count-1 do
            if Links[i].Node.Active=0 then
            begin
              Active:=0;
              break;
            end;
        end;
        if Active<>0 then
          for i:=0 to Links.Count-1 do
            if Links[i].Node.Active=1 then
               Links[i].Node.Active:=2;
      end;
    ntColorSensor:
        Active:=ord((RangeMin<=MainForm.ColorTemp*1000) and
           (MainForm.ColorTemp*1000<RangeMax));
    ntNSensor:
      Active:=ord((RangeMin<=MainForm.NTrackBar.Position) and
              (MainForm.NTrackBar.Position<=RangeMax));
    ntSizeSensor:
      Active:=ord((RangeMin<=MainForm.SizeTrackBar.Position) and
              (MainForm.SizeTrackBar.Position<=RangeMax));
  end;
end;


{ TNodeList }
function TNodeList.GetNode(i:Integer):TNodeItem;
begin
  result:=TNodeItem(GetItem(i));
end;

constructor TNodeList.Create;
begin
  inherited Create(TNodeItem);
  Modified:=False;
end;

procedure   TNodeList.Tick;
var
  i : integer;
begin
  for i:=0 to Count-1 do Nodes[i].Active:=0;
  for i:=0 to Count-1 do Nodes[i].Tick;
  for i:=0 to Count-1 do Nodes[i].Tick;
end;

function    TNodeList.Add(_type : TNodeType; X,Y:Integer):TNodeItem;
begin
  result:=TNodeItem(inherited Add);
  result._type:=_type;
  case _type of
    ntColorSensor:begin result.RangeMin:=100; result.RangeMax:=200; end;
    ntNSensor:begin result.RangeMin:=3; result.RangeMax:=3; end;
    ntSizeSensor:begin result.RangeMin:=50; result.RangeMax:=60; end;
  end;
  Modified:=true;
  result.X:=X;
  result.Y:=Y;
end;


procedure Cursor(Canvas:TCanvas; X1,Y1,X2,Y2,Spacing,W:Integer; dA:Single);
var
  Xo,Yo : Integer;
  X3,Y3 : Integer;
  X4,Y4 : Integer;
  A     : Single;

  X12,Y12 : Integer;
begin
  X12:=X2-X1;
  Y12:=Y2-Y1;
  asm
       FILD  Y12
       FILD  X12
       FPATAN
       FSTP  A
  end;
  Xo:=X2-round(Spacing*cos(A));
  Yo:=Y2-round(Spacing*sin(A));
  X3:=Xo-round(W*cos(A-dA));
  Y3:=Yo-round(W*sin(A-dA));
  X4:=Xo-round(W*cos(A+dA));
  Y4:=Yo-round(W*sin(A+dA));

  with Canvas do
  begin
    MoveTo(X1,Y1);
    LineTo(Xo,Yo);
    LineTo(X3,Y3);
    MoveTo(Xo,Yo);
    LineTo(X4,Y4);
  end;
end;

procedure   TNodeList.Paint( Canvas : TCanvas);
var
  i,j : Integer;
begin
  for i:=0 to Count-1 do
  begin
    for j:=0 to Nodes[i].Links.Count-1 do
    begin
      Cursor(Canvas,Nodes[i].Links[j].Node.X,
                    Nodes[i].Links[j].Node.Y,
                    Nodes[i].X,
                    Nodes[i].Y,
                    10,9,0.2);
    end;
  end;
  for i:=0 to Count-1 do
    Nodes[i].Paint(Canvas);
end;

procedure  TNodeList.GetScrollRange(var RangeX, RangeY : Integer );
var
  i : integer;
begin
  RangeX:=20;
  RangeY:=20;
  for i:=0 to Count-1 do
  begin
    if Nodes[i].X + 20 > RangeX then RangeX:=Nodes[i].X+20;
    if Nodes[i].Y + 20 > RangeY then RangeY:=Nodes[i].Y+20;
  end;
end;

{$R res.res}
initialization
  ColorSensorBMP :=TBitmap.Create;
  ColorSensorBMP.LoadFromResourceName(hInstance,'COLORSENSORBMP');
  ColorSensorBMP.Transparent:=true;

  NSensorBMP     :=TBitmap.Create;
  NSensorBMP.LoadFromResourceName(hInstance,'NSENSORBMP');
  NSensorBMP.Transparent:=true;

  SizeSensorBMP  := TBitmap.Create;
  SizeSensorBMP.LoadFromResourceName(hInstance,'SIZESENSORBMP');
  SizeSensorBMP.Transparent:=true;

end.
