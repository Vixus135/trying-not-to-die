unit main;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls, ExtCtrls, ComCtrls, Menus, Kernel, ClrDlg, NDlg, About;

type
  TMainForm = class(TForm)
    Panel1: TPanel;
    Label1: TLabel;
    ColorPaintBox: TPaintBox;
    Label2: TLabel;
    NTrackBar: TTrackBar;
    NLabel: TLabel;
    Label3: TLabel;
    SizeTrackBar: TTrackBar;
    SizeLabel: TLabel;
    PaintBox2: TPaintBox;
    MainMenu1: TMainMenu;
    N1: TMenuItem;
    NewItem: TMenuItem;
    OpenItem: TMenuItem;
    SaveItem: TMenuItem;
    SaveAsItem: TMenuItem;
    N2: TMenuItem;
    ExitItem: TMenuItem;
    N3: TMenuItem;
    N4: TMenuItem;
    PopupMenu1: TPopupMenu;
    DelNodeItem: TMenuItem;
    AddSensorItem: TMenuItem;
    CreateColorSensorItem: TMenuItem;
    CreateNSensorItem: TMenuItem;
    CreateSizeSensorItem: TMenuItem;
    N5: TMenuItem;
    NodePropertyItem: TMenuItem;
    Button1: TButton;
    PaintBox1: TPaintBox;
    OpenDialog: TOpenDialog;
    SaveDialog: TSaveDialog;
    LearnBtn: TButton;
    Shape1: TShape;
    Label5: TLabel;
    Shape2: TShape;
    Label6: TLabel;
    Shape3: TShape;
    Label7: TLabel;
    Edit1: TEdit;
    procedure ColorPaintBoxPaint(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure ColorPaintBoxMouseMove(Sender: TObject; Shift: TShiftState;
      X, Y: Integer);
    procedure ColorPaintBoxMouseDown(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure NTrackBarChange(Sender: TObject);
    procedure SizeTrackBarChange(Sender: TObject);
    procedure PaintBox2Paint(Sender: TObject);
    procedure ExitItemClick(Sender: TObject);
    procedure PaintBox1MouseDown(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure PaintBox1Paint(Sender: TObject);
    procedure PaintBox1MouseMove(Sender: TObject; Shift: TShiftState; X,
      Y: Integer);
    procedure PaintBox1MouseUp(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure CreateSizeSensorItemClick(Sender: TObject);
    procedure PopupMenu1Popup(Sender: TObject);
    procedure DelNodeItemClick(Sender: TObject);
    procedure FormKeyDown(Sender: TObject; var Key: Word;
      Shift: TShiftState);
    procedure NodePropertyItemClick(Sender: TObject);
    procedure PaintBox1DblClick(Sender: TObject);
    procedure Button1Click(Sender: TObject);
    procedure NewItemClick(Sender: TObject);
    procedure OpenItemClick(Sender: TObject);
    procedure SaveItemClick(Sender: TObject);
    procedure N4Click(Sender: TObject);
    procedure LearnBtnClick(Sender: TObject);
    procedure Edit1KeyPress(Sender: TObject; var Key: Char);
  private
    { Private declarations }
    IsDblClick : boolean;
    function GetColorTemp:Single;
    procedure SetColorTemp( A : Single );
  public
    { Public declarations }
    ColorPos : Integer;
    Nodes    : TNodeList;
    ClickX, ClickY : Integer;
    DragNode       : boolean;

    property ColorTemp : Single read GetColorTemp write SetColorTemp;
    function  NoSave:Boolean;
  end;

var
  MainForm: TMainForm;
implementation

{$R *.DFM}

procedure TMainForm.FormCreate(Sender: TObject);
begin
  ColorPos:=50;
  Nodes:=TNodeList.Create;
  DragNode:=False;
  IsDblClick:=False;
end;

function TMainForm.GetColorTemp;
begin
  Result:=(ColorPos-1)/(ColorPaintBox.Width-3);
end;

procedure TMainForm.SetColorTemp;
begin
  ColorPos:=round(1+A*ColorPaintBox.Width-3);
  ColorPaintBoxPaint(nil);
end;

procedure TMainForm.ColorPaintBoxPaint(Sender: TObject);
var
  i,W,H : Integer;
  A   : Single;
begin
  with ColorPaintBox.Canvas do
  begin
    W:=ColorPaintBox.Width;
    H:=ColorPaintBox.Height;
    for i:=1 to W-2 do
    begin
      A:=i/(W-3);
      Brush.Color:=GetColorTempColor(A);
      FillRect(Rect(i,1,i+1,H-1));
    end;
    Pen.Color:=0;
    Brush.Style:=bsClear;
    Rectangle(0,0,W,H);

    Brush.Color:=0;

    Polygon([POINT(ColorPos,H-8),POINT(ColorPos+4,H),POINT(ColorPos-4,H)]);
  end;
end;


procedure TMainForm.ColorPaintBoxMouseMove(Sender: TObject;
  Shift: TShiftState; X, Y: Integer);
begin
  if ssLeft in Shift then
  begin
    ColorPos:=X;
    if ColorPos<1 then ColorPos:=1;
    if ColorPos>ColorPaintBox.Width-2 then ColorPos:=ColorPaintBox.Width-2;
    ColorPaintBoxPaint(nil);
    PaintBox2Paint(nil);
  end;
end;

procedure TMainForm.ColorPaintBoxMouseDown(Sender: TObject;
  Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  ColorPaintBoxMouseMove(Sender,Shift,X,Y);
end;

procedure TMainForm.NTrackBarChange(Sender: TObject);
begin
  NLabel.Caption:=IntToStr(NTrackBar.Position);
  PaintBox2Paint(nil);
end;


procedure TMainForm.SizeTrackBarChange(Sender: TObject);
begin
  SizeLabel.Caption:=IntToStr(SizeTrackBar.Position);
  PaintBox2Paint(nil);
end;

procedure TMainForm.PaintBox2Paint(Sender: TObject);
var
  W,H : Integer;
  i,n : Integer;
  R,A : Single;
  Points : Array[0..100] of TPoint;
begin
  with PaintBox2.Canvas do
  begin
    W:=PaintBox2.Width; H:=PaintBox2.Height;
    n:=NTrackBar.Position;
    R:=(W/2-3)*SizeTrackBar.Position/SizeTrackBar.Max;

    Brush.Color:=clWhite;
    Pen.Color:=0;
    Rectangle(0,0,W,H);


    for i:=0 to n-1 do
    begin
      A:=2*pi*i/n;
      Points[i].x:=W div 2 + round(R*sin(A));
      Points[i].y:=H div 2 - round(R*cos(A));
    end;

    Brush.Color:=GetColorTempColor(ColorTemp);
    Polygon(Slice(Points,n));
  end;
end;

procedure TMainForm.ExitItemClick(Sender: TObject);
begin
  Close;
end;

procedure TMainForm.PaintBox1MouseDown(Sender: TObject;
  Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
var
  i : Integer;
begin
  NTrackBar.SetFocus;
  if IsDblClick then
  begin
    IsDblClick:=False;
    Exit;
  end;
  SelectedObj:=nil;
  for i:=0 to Nodes.Count-1 do
  begin
    if (abs(Nodes[i].X - X)<10) and
       (abs(Nodes[i].Y - Y)<10) then
    begin
      SelectedObj:=Nodes[i];
      break;
    end;
  end;

  if Button=mbLeft then DragNode:=true;
  ClickX:=X; ClickY:=Y;

  PaintBox1.Invalidate;
end;

procedure TMainForm.PaintBox1Paint(Sender: TObject);
begin
  Nodes.Paint(PaintBox1.Canvas);
end;

procedure TMainForm.PaintBox1MouseMove(Sender: TObject; Shift: TShiftState;
  X, Y: Integer);
begin
  if DragNode and (SelectedObj<>nil) then
  begin
    SelectedObj.X:=SelectedObj.X + X - ClickX;
    SelectedObj.Y:=SelectedObj.Y + Y - ClickY;
    ClickX:=X;
    ClickY:=Y;
    PaintBox1.Invalidate;
  end;
end;

procedure TMainForm.PaintBox1MouseUp(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  DragNode:=False;
end;


procedure TMainForm.CreateSizeSensorItemClick(Sender: TObject);
begin
  Nodes.Add(TNodeType(TMenuItem(Sender).Tag),ClickX,ClickY);
  PaintBox1Paint(nil);
end;

procedure TMainForm.PopupMenu1Popup(Sender: TObject);
begin
  NodePropertyItem.Enabled:=SelectedObj<>nil;
  DelNodeItem.Enabled:=SelectedObj<>nil;
end;

procedure TMainForm.DelNodeItemClick(Sender: TObject);
begin
  if SelectedObj <> nil then
  begin
    SelectedObj.Free;
    SelectedObj:=nil;
    PaintBox1.Invalidate;
    Nodes.Modified:=true;
  end;
end;

procedure TMainForm.FormKeyDown(Sender: TObject; var Key: Word;
  Shift: TShiftState);
begin
  if not Edit1.Focused and (Key = VK_DELETE) then
  begin
    DelNodeItemClick(nil);
  end;
end;

procedure TMainForm.NodePropertyItemClick(Sender: TObject);
begin
  if SelectedObj <> nil then
  case SelectedObj._type of
    ntNode:
      begin
        ShowMessage('m='+IntToStr(SelectedObj.ActiveCount)+'  l='+IntToStr(SelectedObj.Links.Count));
        //InputQuery('Свойства ассоциат.эл-та.','Введите название:',SelectedObj.Name);
      end;
    ntColorSensor:
      begin
        with TColorSensorDlg.Create(SelectedObj) do
          ShowModal;
      end;
    ntNSensor:
      begin
        with TNSensorDlg.Create(SelectedObj) do
        begin
          SpinEdit1.MaxValue:=20;
          SpinEdit2.MaxValue:=20;
          ShowModal;
        end;
      end;
    ntSizeSensor:
      begin
        with TNSensorDlg.Create(SelectedObj) do
        begin
          Caption:='Датчик размера';
          SpinEdit1.Increment:=10;
          SpinEdit2.Increment:=10;
          ShowModal;
        end;
      end;
  end;
end;

procedure TMainForm.PaintBox1DblClick(Sender: TObject);
begin
  DragNode:=False;
  IsDblClick:=true;
  NodePropertyItemClick(nil);
end;

procedure TMainForm.Button1Click(Sender: TObject);
var
  i : integer;
begin
  Nodes.Tick;

  PaintBox1Paint(nil);

  for i:=0 to Nodes.Count-1 do
    if (Nodes[i]._type = ntNode) and (Nodes[i].Active=1) then
  begin
    if Nodes[i].Name = '' then
      Edit1.Text:='без названия'
    else
      Edit1.Text:=Nodes[i].Name;
    Edit1.Color:=clYellow;
    exit;
  end;
  Edit1.Text:='-- не знаю --';
  Edit1.Color:=clSilver;
end;

procedure TMainForm.NewItemClick(Sender: TObject);
begin
  if NoSave then exit;
  Nodes.Clear;
  SaveDialog.FileName:='';
  PaintBox1.Invalidate;
end;

function TMainForm.NoSave;
begin
  result:=False;
  if Nodes.Modified then
  begin
    case Application.MessageBox('Проект не сохранен. Сохранить?','Внимание',MB_YESNOCancel) of
      idYes:;
      idNo:;
      idCancel:result:=True;
    end;
  end;
end;

procedure TMainForm.OpenItemClick(Sender: TObject);
var
  F : TFileStream;
  NodeCnt : Integer;
  LinkCnt : Integer;
  i,j,k   : Integer;
  N       : Integer;
  Node    : TNodeItem;
  w       : Word;
begin
  if NoSave then exit;
  if OpenDialog.Execute then
  begin
    Nodes.Clear;
    F:=TFileStream.Create(OpenDialog.FileName,$40);
    try
      F.Read(NodeCnt,4);
      for i:=0 to NodeCnt-1 do
      begin
        Node:=Nodes.Add(ntNode,0,0);
        F.Read(N,4);
        Node.UID:=N;
        F.Read(Node._type,1);
        F.Read(Node.X,4);
        F.Read(Node.Y,4);
        F.Read(Node.ActiveCount,4);
        if Node._type = ntNode then
        begin
          F.Read(w,2);
          SetLength(Node.Name,w);
          F.Read(Node.Name[1],w);
        end;
        F.Read(Node.RangeMin,4);
        F.Read(Node.RangeMax,4);
        F.Read(LinkCnt,4);
        for j:=0 to LinkCnt-1 do
        begin
          F.Read(N,4);
          Node.Links.Add(Pointer(N));
        end;
      end;

      for i:=0 to NodeCnt-1 do
      begin
        for j:=0 to Nodes[i].Links.Count-1 do
        begin
          for k:=0 to NodeCnt-1 do
          begin
            if Nodes[k].UID = Integer(Nodes[i].Links[j].Node) then
            begin
              Nodes[i].Links[j].Node:=Nodes[k];
              break;
            end;
          end;
        end;
      end;

      Nodes.Modified:=False;
      SaveDialog.FileName:=OpenDialog.FileName;
    finally
      F.Free;
    end;
    PaintBox1.Invalidate;
  end;
end;

procedure TMainForm.SaveItemClick(Sender: TObject);
var
  F : TFileStream;
  i,j : Integer;
  N  : Integer;
  w  : Word;
begin
  if (SaveDialog.FileName='') or (Sender=SaveAsItem) then
  begin
    if not SaveDialog.Execute then exit;
  end;

  F:=TFileStream.Create(SaveDialog.FileName,fmCreate);
  try
    N:=Nodes.Count;
    F.Write(N,4);
    for i:=0 to Nodes.Count-1 do
    begin
      N:=Nodes[i].ID;
      F.Write(N,4);
      F.Write(Nodes[i]._type,1);
      F.Write(Nodes[i].X,4);
      F.Write(Nodes[i].Y,4);
      F.Write(Nodes[i].ActiveCount,4);
      if Nodes[i]._type = ntNode then
      begin
        w:=Length(Nodes[i].Name);
        F.Write(w,2);
        F.Write(Nodes[i].Name[1],w);
      end;
      F.Write(Nodes[i].RangeMin,4);
      F.Write(Nodes[i].RangeMax,4);

      N:=Nodes[i].Links.Count;
      F.Write(N,4);
      for j:=0 to Nodes[i].Links.Count-1 do
      begin
        N:=Nodes[i].Links[j].Node.ID;
        F.Write(N,4);
      end;
    end;
    Nodes.Modified:=False;
  finally
    F.Free;
  end;
end;

procedure TMainForm.N4Click(Sender: TObject);
begin
  with TAboutBox.Create(Self) do ShowModal;
end;

procedure TMainForm.LearnBtnClick(Sender: TObject);
var
  i,j    : integer;
  Node   : TNodeItem;

  Count  : Integer;
  X,Y    : Integer;
begin
  Nodes.Tick;


  // Правило 1.
  for i:=0 to Nodes.Count-1 do
  if (Nodes[i]._type = ntNode) and (Nodes[i].Active = 0) then
  begin
    Count:=0;
    X:=0;
    Y:=0;
    for j:=0 to Nodes[i].Links.Count-1 do
      if Nodes[i].Links[j].Node.Active = 1 then
      begin
        inc(Count);
        inc(X,Nodes[i].Links[j].Node.X);
        inc(Y,Nodes[i].Links[j].Node.Y);
      end;
    if Count>=2 then
    begin
      inc(Count);
      inc(X,Nodes[i].X);
      inc(Y,Nodes[i].Y);
      Node:=Nodes.Add(ntNode,X div Count,Y div Count);
      for j:=Nodes[i].Links.Count-1 downto 0 do
      begin
        if Nodes[i].Links[j].Node.Active = 1 then
        begin
          Node.Links.Add(Nodes[i].Links[j].Node);
          Nodes[i].Links[j].Free;
        end;
      end;
      Nodes[i].Links.Add(Node);
    end;
  end;

  Nodes.Tick;

  // правило 2

  Count:=0;
  X:=0;
  Y:=0;
  for i:=0 to Nodes.Count-1 do
  begin
    if Nodes[i].Active=1 then
    begin
      inc(Count);
      inc(X,Nodes[i].X);
      inc(Y,Nodes[i].Y);
    end;
  end;

  if Count>=2 then
  begin
    Node:=Nodes.Add(ntNode,X div Count,Y div Count);
    for i:=0 to Nodes.Count-2 do
    begin
      if Nodes[i].Active=1 then
        Node.Links.Add(Nodes[i]);
    end;
  end;
  Nodes.Tick;

  for i:=0 to Nodes.Count-1 do
    if Nodes[i].Active=1 then
      Nodes[i].Name:=Edit1.Text;

  Edit1.Color:=$80FF80;

  for i:=0 to Nodes.Count-1 do
    if Nodes[i].Active > 0 then
      inc(Nodes[i].ActiveCount);



  PaintBox1.Invalidate;
end;



procedure TMainForm.Edit1KeyPress(Sender: TObject; var Key: Char);
begin
  Edit1.Color:=clWhite;
end;

end.
