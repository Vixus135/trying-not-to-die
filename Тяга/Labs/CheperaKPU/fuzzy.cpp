#include "CheperaKPU.h"
#include "game.h"
#include "fuzzy.h"
#include "genetic.h"

////////переменные для правил//////////
std::vector<TYP_LINESTR> regulation;//список правил
WORD RegulationQuantity=0; //количество правил
UINT indexText=0;//количество символов

#define kolLP 6
char *regLP[kolLP]={"Dat","AngleError","Rotate","Obstacle","Move","VectorError"};
int FuzzyFitParam[kolLP];

int FuzzyMethod=0;
double ReturnFuz=0;//возвращаемое значение нечеткой функции пригодности
double StartVector=1;

///////////////////
std::vector<TYP_FUZZY_GRAPH> InputOutputFunc;
TYP_FUZZY_GRAPH WorkFunk;
double OutPutFunc[DXY];

WORD NGraphIn=0;
WORD NGraphOut=0;

HINSTANCE fuzgame_hInstance;
HWND FuzzyWND;
int FuzzyWndOpen=0;
HWND MainFuzzy;
HWND OutputFuncWnd;

HWND FuzzyGraphWnd;
HDC  hGraphDC,hMemWorkDC,hMemGraphDC;
HBITMAP GraphBitmap,FuzzyBitmap,WorkBitmap;
RECT Graph_rect;
HBRUSH  Graph_hbrush;
HPEN	Graph_hPen;

//переменные для окна с кнопками
#define BUTTON_WINDOW_CLASS_NAME "ButtonWindowName"  // class name
HWND ButtonWND1,ButtonWND2;
WNDCLASS Buttonwinclass; // this will hold the class we create
WORD Button1Pos,Button2Pos;

char DefaultPath[256];

#define ButtonSize 83

//для вывода выходного графика
HWND OutFuzzyGraphWnd;
HDC OuthGraphDC,OuthMemGraphDC;
HBRUSH OutGraph_hbrush;
HPEN OutGraph_hPen;
HBITMAP OutFuzzyBitmap,OutGraphBitmap;
RECT OutGraph_rect;


int FuzClick=0;//номер выбранного окна

//NewLine
int drawline=0;//еслирисуется новая линия, установить в 1
int recordline=0;//если все ОК и надо эту линию записать, то установить в 1
int x_line1,y_line1,x_line2,y_line2;//координаты новой линии
RECT DialogPos;
DWORD xyPos;
int bErase=0;   //если нажата правая кнопка мыши, начать стирать(=1)
int brefresh=1;//если требуется перерисовать график - установить в 1


///переменные для сохранения и чтения файлов
OPENFILENAME fuzzyofn;
char fuzzyszFile[256];
char fuzzyszFileTitle[256];
char fuzzyCustomFilter[256];
char fuzzyszFilter[256]="Файлы функицй (*.fuz)\0*.fuz\0";

void ShowOutWindow(int show)
{
	if (show){OutputFuncWnd=CreateDialog(fuzgame_hInstance,MAKEINTRESOURCE(IDD_FUZZY_GRAPHOUT),FuzzyWND,OutFuzzyGraph);/*SendMessage( OutputFuncWnd,WM_USER,0,0);*/}
	else if (OutputFuncWnd) SendMessage( OutputFuncWnd,WM_COMMAND,IDOK,0);
}


void TranslateRegulation(int N)
{
	double AlphaLevel;
	int Nperem,NfuncIn,NfuncOut;
	int counter,i;
	TYP_BUFFER Text,Text1;

if (regulation[N].Text[0]=='*') return;

//РАЗБОР ПРАВИЛА
sprintf(Text1,"%s",regulation[N].Text);
//пропускаем слово IF
sprintf(Text,"%s",strchr(Text1,' ')+1);


sprintf(Text1,"%s",Text);
//лингв. переменная
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
for(i=0;i<kolLP;i++)
if (strncmp(regLP[i],Text1,counter)==0){Nperem=i;break;}


sprintf(Text1,"%s",Text);
//пропускаем слово IS
sprintf(Text,"%s",strchr(Text1,' ')+1);


sprintf(Text1,"%s",Text);
//входная функция
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
for(i=0;i<NGraphIn;i++)
{if (strncmp(InputOutputFunc[i].Name,Text1,counter)==0){NfuncIn=i;break;}}



sprintf(Text1,"%s",Text);
//пропускаем слово THEN
sprintf(Text,"%s",strchr(Text1,' ')+1);

sprintf(Text1,"%s",Text);
//выходная функция
counter=strlen(Text1);
for(i=NGraphIn;i<NGraphIn+NGraphOut;i++)
{if (strncmp(InputOutputFunc[i].Name,Text1,counter)==0){NfuncOut=i;break;}}

//ОПРЕДЕЛЕНИЕ УРОВНЯ СРЕЗА	
AlphaLevel=InputOutputFunc[NfuncIn].coord[FuzzyFitParam[Nperem]];

WORD TempFuzzyFunc[DXY];

//ПРИМЕНЕНИЕ МЕТОДА MIN-x
for (i=0;i<DXY;i++)
{
	if (FuzzyMethod==0)
	{
		if (InputOutputFunc[NfuncOut].coord[i]<=AlphaLevel) TempFuzzyFunc[i]=InputOutputFunc[NfuncOut].coord[i];
		else TempFuzzyFunc[i]=AlphaLevel;
	}
	else
	{
		TempFuzzyFunc[i]=InputOutputFunc[NfuncOut].coord[i]*(AlphaLevel/DXY);
	}
}

for (i=0;i<DXY;i++)
//прифигачивание к итоговой функции
if (OutPutFunc[i]<TempFuzzyFunc[i])OutPutFunc[i]=TempFuzzyFunc[i];
}



double Fuzzy()
{
int i;
double A,B;
for (i=0;i<DXY;i++)OutPutFunc[i]=0;
for(i=0;i<RegulationQuantity;i++)
{
	TranslateRegulation(i);
}
//дефуззификация методом центра масс
A=0;B=0;
for (i=0;i<DXY;i++)OutPutFunc[i]/=DXY;
for (i=0;i<DXY;i++)
{
	A+=(OutPutFunc[i]*(double)i/(double)DXY);
	B+=(OutPutFunc[i]);
}

//SendMessage( OutputFuncWnd,WM_USER,0,0);


if (B==0)ReturnFuz=0;
else ReturnFuz=(A/B);
return ReturnFuz;

}


void InitFuzzy(HWND hWnd,HINSTANCE hInstance)
{
	fuzgame_hInstance=hInstance;
	FuzzyWND=hWnd;
// first fill in the window class stucture
	Buttonwinclass.style		= CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
	Buttonwinclass.lpfnWndProc	= ButtonWindowProc;
	Buttonwinclass.cbClsExtra	= 0;
	Buttonwinclass.cbWndExtra	= 0;
	Buttonwinclass.hInstance	= fuzgame_hInstance;
	Buttonwinclass.hIcon		= NULL;
	Buttonwinclass.hCursor		= LoadCursor(NULL, IDC_ARROW); 
	Buttonwinclass.hbrBackground= (HBRUSH)GetStockObject(GRAY_BRUSH);
	Buttonwinclass.lpszMenuName	= NULL;
	Buttonwinclass.lpszClassName= BUTTON_WINDOW_CLASS_NAME;

// register the window class
if (!RegisterClass(&Buttonwinclass))
{
	MessageBox(NULL,"Не хватает памяти","Ошибка!",MB_OK);
	//return(0);
}

	//ОТКРЫТЬ И СЧИТАТЬ ФАЙЛ DEFAULT
	char ProgramPath[256];

	GetModuleFileName(fuzgame_hInstance,ProgramPath,255);
	//проверка - в дебаге это все или нет. потом можно проверку убрать и оставить то, что после else
	/*if (ProgramPath[strlen(ProgramPath)-20]=='D')ProgramPath[strlen(ProgramPath)-20]=0;
	else
	if (ProgramPath[strlen(ProgramPath)-22]=='R')ProgramPath[strlen(ProgramPath)-22]=0;
	else*/ ProgramPath[strlen(ProgramPath)-14]=0;
	sprintf(DefaultPath,"%s%s",ProgramPath,"default.fuz");

}

void SetStartVector(double newvector)
{
	StartVector=newvector;
}

int CloseFuzzyDLG()
{
	return FuzzyWndOpen;
}

void SetFitnesFuzzyParam(TYP_FUZZY_FIT Param)
{
	FuzzyFitParam[0]=(int)(DXY*Param.Dat/8);
	FuzzyFitParam[1]=(int)(DXY*(-Param.AngleError+M_PI)/(2*M_PI));
	FuzzyFitParam[2]=(int)(DXY*(Param.Rotate+1)/2);
	FuzzyFitParam[3]=(int)(DXY*Param.Obstacle);
	FuzzyFitParam[4]=(int)(DXY*Param.Move);
	FuzzyFitParam[5]=(int)(DXY*Param.VectorError/StartVector);
	int i;
	for(i=0;i<kolLP;i++)
	{
		if (FuzzyFitParam[i]<0)FuzzyFitParam[i]=0;
		if (FuzzyFitParam[i]>=DXY)FuzzyFitParam[i]=DXY-1;
	}
}



//////ФУНКЦИИ РАБОТЫ С ГРАФИКОЙ////////
void FuzzyDialog(HWND hwnd)
{
	//FuzzyWND=hwnd;
	DialogBox(fuzgame_hInstance,MAKEINTRESOURCE(IDD_FITNESS_FUZZY),FuzzyWND,PopulFuzzyProc);
}


void RefreshPictures(int i)
{
int j;
HDC  hRefreshDC,hMemRefreshDC;
RECT Refresh_rect;
HBRUSH  Refresh_hbrush;
HBITMAP RefreshFuzzyBitmap;
HPEN	Refresh_hPen;

	hRefreshDC=GetDC( InputOutputFunc[i].ButtonWND );//получаем контекст
	hMemRefreshDC=CreateCompatibleDC( hRefreshDC );//получаем контекст
	GetClientRect( InputOutputFunc[i].ButtonWND, &Refresh_rect );//получаем размеры
	RefreshFuzzyBitmap=CreateCompatibleBitmap(hRefreshDC,DXY, DXY);//создаем совместимый битмап
    SelectObject(hMemRefreshDC,RefreshFuzzyBitmap);//присоединяем битмап

	Refresh_hbrush = (HBRUSH)GetStockObject(WHITE_BRUSH);//создаем кисть
	 SelectObject(hMemRefreshDC, Refresh_hbrush);//применяем кисть к поверхности
	Refresh_hPen=(HPEN)GetStockObject(WHITE_PEN);//создаем перо
	 SelectObject(hMemRefreshDC, Refresh_hPen);//применяем перо к поверхности
	PatBlt(hMemRefreshDC, 0, 0, DXY, DXY,PATCOPY);//рисуем прямоугольник выбранной кистью
	DeleteObject( Refresh_hPen );
	//
	Refresh_hPen=CreatePen(PS_SOLID,4,RGB(0,0,255));//создаем перо
	 SelectObject(hMemRefreshDC, Refresh_hPen);//применяем перо к поверхности
	///здесь заполнить изображение из массива////////
	for(j=1;j<DXY;j++)
	{
		MoveToEx(hMemRefreshDC,j,DXY-InputOutputFunc[i].coord[j-1],NULL);
		LineTo(hMemRefreshDC,j,DXY-InputOutputFunc[i].coord[j]);
	}
	///
	if (InputOutputFunc[i].FuzzyBitmapIcon) DeleteObject( InputOutputFunc[i].FuzzyBitmapIcon );
	InputOutputFunc[i].FuzzyBitmapIcon=(HBITMAP)CopyImage((HANDLE)RefreshFuzzyBitmap,IMAGE_BITMAP,Refresh_rect.right,Refresh_rect.bottom,0);
	DeleteObject( Refresh_hbrush );
	DeleteObject( Refresh_hPen );
	DeleteObject( RefreshFuzzyBitmap );
	DeleteDC( hMemRefreshDC );
	ReleaseDC( InputOutputFunc[i].ButtonWND, hRefreshDC );

	SendMessage( InputOutputFunc[i].ButtonWND,BM_SETIMAGE,0,0);
	SendMessage( InputOutputFunc[i].ButtonWND,BM_SETIMAGE,0,(LONG)InputOutputFunc[i].FuzzyBitmapIcon);
}


void AddButton(WORD N)
{
	HWND ButtonWND;
	int YPos;
//NGraphIn и NGraphOut должны быть изменены ранее!!
	if (N<NGraphIn)
	{
		InputOutputFunc[N].ButtonID=N;
		ButtonWND=ButtonWND1;
		YPos=3+(3+ButtonSize)*N;
	}
	else
	{
		InputOutputFunc[N].ButtonID=255+N-NGraphIn;
		ButtonWND=ButtonWND2;
		YPos=3+(3+ButtonSize)*(N-NGraphIn);
	}

	InputOutputFunc[N].ButtonWND=CreateWindow("button",NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_BITMAP|WS_TABSTOP|BS_FLAT,7,YPos,ButtonSize,ButtonSize,ButtonWND,(HMENU)(InputOutputFunc[N].ButtonID),fuzgame_hInstance,NULL);
	if (NGraphIn>4)	SetScrollRange(ButtonWND1,SB_VERT,0,NGraphIn-4,0);
	else SetScrollRange(ButtonWND1,SB_VERT,0,NGraphIn,0);
	if (NGraphOut>4)SetScrollRange(ButtonWND2,SB_VERT,0,NGraphOut-4,0);
	else SetScrollRange(ButtonWND2,SB_VERT,0,NGraphOut,0);
	ShowWindow(InputOutputFunc[N].ButtonWND, SW_SHOW);
}

///функции работы с файлами
int ReadFuzzyFile(char * filename)
{
	char FileBuffer[3];
	HANDLE hFile;
	DWORD dwBytes;
	int k,m,i;
	WORD NameLen;
	if ((hFile=CreateFile( filename,GENERIC_READ,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL))!=INVALID_HANDLE_VALUE)
	{
		//стираем предыдущие функции
		InputOutputFunc.erase(InputOutputFunc.begin(),InputOutputFunc.end());
		//читаем из файла количество входных и выходных функций
		ReadFile(hFile,FileBuffer,2,&dwBytes,NULL);
		NGraphIn=FileBuffer[0];
		NGraphOut=FileBuffer[1];
		for(k=0;k<(NGraphIn+NGraphOut);k++)
		{
			//считываем координаты графиков
			for(m=0;m<DXY;m++)
			{
				ReadFile(hFile,FileBuffer,2,&dwBytes,NULL);
				WorkFunk.coord[m]=(((WORD)FileBuffer[0])<<8)|(((WORD)FileBuffer[1])&(0xff));
			}
			///считать длину названия
			ReadFile(hFile,FileBuffer,1,&dwBytes,NULL);
			NameLen=FileBuffer[0];
			
			///считать название
			for(i=0;i<NAMELENG;i++)WorkFunk.Name[i]=0;

			ReadFile(hFile,WorkFunk.Name,NameLen,&dwBytes,NULL);
			InputOutputFunc.push_back(WorkFunk);
		}
		//читаем правила
		TYP_LINESTR TextBuffer;
		indexText=0;
		//количество правил
		ReadFile(hFile,FileBuffer,1,&dwBytes,NULL);
		RegulationQuantity=FileBuffer[0];
		//правила
		regulation.erase(regulation.begin(),regulation.end());//стираем предыдущее
		for(k=0;k<RegulationQuantity;k++)
		{	
			//длина текста правила
			ReadFile(hFile,FileBuffer,1,&dwBytes,NULL);
			TextBuffer.LengthText=FileBuffer[0];
			//текст правила
			ReadFile(hFile,TextBuffer.Text,TextBuffer.LengthText,&dwBytes,NULL);
			TextBuffer.Text[TextBuffer.LengthText]=0;
			regulation.push_back(TextBuffer);
			indexText+=TextBuffer.LengthText+2;
		}


		CloseHandle(hFile);
		return 1;
	}
	return 0;
}

int WriteFuzzyFile(char * filename)
{
	char FileBuffer[3];
	HANDLE hFile;
	DWORD dwBytes;
	int k,m;
	WORD NameLen;
	if ((hFile=CreateFile( filename,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL))!=INVALID_HANDLE_VALUE)
	{	
		sprintf(FileBuffer,"%c%c",NGraphIn,NGraphOut);
		WriteFile(hFile,FileBuffer,2,&dwBytes,NULL);
		
		for(k=0;k<(NGraphIn+NGraphOut);k++)
		{
			for(m=0;m<DXY;m++)
			{
				sprintf(FileBuffer,"%c%c",(InputOutputFunc[k].coord[m])>>8,(InputOutputFunc[k].coord[m])&(0xff));
				WriteFile(hFile,FileBuffer,2,&dwBytes,NULL);
			}
			///записать название()
			NameLen=strlen(InputOutputFunc[k].Name);
			sprintf(FileBuffer,"%c",NameLen);
			WriteFile(hFile,FileBuffer,1,&dwBytes,NULL);

			WriteFile(hFile,InputOutputFunc[k].Name,NameLen,&dwBytes,NULL);
		}
		//записываем правила
		//количество правил
		sprintf(FileBuffer,"%c",RegulationQuantity);
		WriteFile(hFile,FileBuffer,1,&dwBytes,NULL);
		//правила
		for(k=0;k<RegulationQuantity;k++)
		{	
			//длина текста правила
			sprintf(FileBuffer,"%c",regulation[k].LengthText);
			WriteFile(hFile,FileBuffer,1,&dwBytes,NULL);
			//текст правила
			WriteFile(hFile,regulation[k].Text,regulation[k].LengthText,&dwBytes,NULL);
		}

		CloseHandle(hFile);
		return 1;
	}
	return 0;
}



void FuzzyFileOpen(HWND hwnd)
{
fuzzyofn.Flags=OFN_PATHMUSTEXIST|OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOREADONLYRETURN;
fuzzyofn.lpstrTitle="Выбор имени открываемого файла";
fuzzyszFileTitle[0]='\0';
fuzzyszFile[0]='\0';
if (GetOpenFileName(&fuzzyofn))
ReadFuzzyFile(fuzzyszFile);
//MessageBox(hwnd,fuzzyszFile,"Выбранный файл",MB_OK);
}

void FuzzyFileSaveAs(HWND hwnd)
{
fuzzyofn.Flags=OFN_HIDEREADONLY|OFN_NOREADONLYRETURN|OFN_OVERWRITEPROMPT;
fuzzyofn.lpstrTitle="Выбор имени файла для сохранения";
fuzzyszFileTitle[0]='\0';
fuzzyszFile[0]='\0';
if (GetSaveFileName(&fuzzyofn)) 
WriteFuzzyFile(fuzzyszFile);
//MessageBox(hwnd,fuzzyszFile,"Выбранный файл",MB_OK);
}
///

LRESULT CALLBACK ButtonWindowProc(HWND hWnd,UINT msg,WPARAM wparam,LPARAM lparam)
{
	int i;
	switch (msg)
	{
	case WM_CREATE:
		{
			//SetScrollPos(hWnd,SB_VERT,2,0);
			//NGraphIn
		}break;
	case WM_VSCROLL:
		{
			if (hWnd==ButtonWND1)
			{
				switch(LOWORD(wparam))
				{
					case SB_LINELEFT: {if (Button1Pos>0       )Button1Pos--;}break;
					case SB_LINERIGHT:{if (Button1Pos<NGraphIn-4)Button1Pos++;}break;
					case SB_PAGELEFT: {if (Button1Pos>1       )Button1Pos-=2;}break;
					case SB_PAGERIGHT:{if (Button1Pos<NGraphIn-4)Button1Pos+=2;}break;
					case SB_THUMBPOSITION:
					case SB_THUMBTRACK:{Button1Pos=HIWORD(wparam);}break;
					default:break;
				}
				SetScrollPos(hWnd,SB_VERT,Button1Pos,0);
				for(i=0;i<NGraphIn;i++)
				{
					ShowWindow(InputOutputFunc[i].ButtonWND, SW_HIDE);
					MoveWindow(InputOutputFunc[i].ButtonWND,
								7, // x position
								3+(3+ButtonSize)*(i-Button1Pos), // y position
								ButtonSize, // width
								ButtonSize, // height
								FALSE);
					ShowWindow(InputOutputFunc[i].ButtonWND, SW_SHOW);
				}
			}
			if (hWnd==ButtonWND2)
			{
				switch(LOWORD(wparam))
				{
					case SB_LINELEFT: {if (Button2Pos>0       )Button2Pos--;}break;
					case SB_LINERIGHT:{if (Button2Pos<NGraphOut-4)Button2Pos++;}break;
					case SB_PAGELEFT: {if (Button2Pos>1       )Button2Pos-=2;}break;
					case SB_PAGERIGHT:{if (Button2Pos<NGraphOut-4)Button2Pos+=2;}break;
					case SB_THUMBPOSITION:
					case SB_THUMBTRACK:{Button2Pos=HIWORD(wparam);}break;
					default:break;
				}
				SetScrollPos(hWnd,SB_VERT,Button2Pos,0);
				for(i=0;i<NGraphOut;i++)
				{
					ShowWindow(InputOutputFunc[NGraphIn+i].ButtonWND, SW_HIDE);
					MoveWindow(InputOutputFunc[NGraphIn+i].ButtonWND,
								7, // x position
								3+(3+ButtonSize)*(i-Button2Pos), // y position
								ButtonSize, // width
								ButtonSize, // height
								FALSE);
					ShowWindow(InputOutputFunc[NGraphIn+i].ButtonWND, SW_SHOW);
				}
			}

		}break;
	case WM_PAINT:
		{
		HDC  ButtonDC,ButtonMemDC;
		HBITMAP ButtonBitmap, ButtonMemBitmap;
		HBRUSH ButtonBrush;
		PAINTSTRUCT PaintStruct;
		
		ButtonDC=BeginPaint( hWnd,  &PaintStruct);//получаем контекст
		ButtonMemDC=CreateCompatibleDC( ButtonDC );//получаем контекст
		ButtonBitmap=CreateCompatibleBitmap(ButtonDC,PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom);//создаем совместимый битмап
		 SelectObject(ButtonDC,ButtonBitmap);//присоединяем битмап
		ButtonMemBitmap=CreateCompatibleBitmap(ButtonDC,PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom);//создаем совместимый битмап
		 SelectObject(ButtonMemDC,ButtonMemBitmap);//присоединяем битмап

		//ButtonBrush = CreateSolidBrush(RGB(210,210,210));//создаем кисть
		 ButtonBrush =(HBRUSH)GetStockObject(GRAY_BRUSH);
		 SelectObject(ButtonMemDC, ButtonBrush);//применяем кисть к поверхности
		PatBlt(ButtonMemDC, PaintStruct.rcPaint.left, PaintStruct.rcPaint.top, PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom,PATCOPY);//рисуем прямоугольник выбранной кистью
		BitBlt(ButtonDC, 0, 0, PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom, ButtonMemDC, 0, 0,SRCCOPY);

		DeleteDC( ButtonMemDC );
		EndPaint( hWnd, &PaintStruct );
		DeleteObject( ButtonBrush );
		DeleteObject( ButtonBitmap );
		DeleteObject( ButtonMemBitmap );
		///
		}break;
	case WM_COMMAND:
		{
			if ((LOWORD(wparam)>=0)&&(LOWORD(wparam)<=NGraphIn))
			{	
				FuzClick=LOWORD(wparam);
				/*DestroyWindow(InputOutputFunc[FuzClick].ButtonWND);
				AddButton(FuzClick);
				RefreshPictures(FuzClick);*/
				DialogBox(fuzgame_hInstance,MAKEINTRESOURCE(IDD_FUZZY_GRAPH),hWnd,PopulFuzzyGraph);
			}
			if ((LOWORD(wparam)>=255)&&(LOWORD(wparam)<=255+NGraphOut))
			{
				FuzClick=LOWORD(wparam)-255+NGraphIn;
				/*DestroyWindow(InputOutputFunc[FuzClick].ButtonWND);
				AddButton(FuzClick);
				RefreshPictures(FuzClick);*/
				DialogBox(fuzgame_hInstance,MAKEINTRESOURCE(IDD_FUZZY_GRAPH),hWnd,PopulFuzzyGraph);
			}
		}break;
	default:break;

    } // end switch
	return (DefWindowProc(hWnd, msg, wparam, lparam));
}


BOOL CALLBACK PopulFuzzyProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
int i;
int OK=0;

switch(msg)
{
case WM_INITDIALOG: 
{
	SetFocus(GetDlgItem(hDlg,IDOK));
	MainFuzzy=hDlg;
	FuzzyWndOpen=1;

	if (!ReadFuzzyFile(DefaultPath))
	{
		MessageBox(NULL,"Не найден файл default.\nФункции необходимо создать заново.","Ошибка!",MB_OK);
		NGraphIn=0;
		NGraphOut=0;
	}
	//создать окно!
	

// create the window
if (!(ButtonWND1 = CreateWindow(BUTTON_WINDOW_CLASS_NAME, // class
						       "OK", // title
						       (WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL), 
					 	       11,27,	  // initial x,y
						       116,350,  // initial width, height
						       hDlg,	  // handle to parent 
						       NULL,	  // handle to menu
						       fuzgame_hInstance,// instance of this application
						       NULL)))   // extra creation parms
{
	MessageBox(NULL,"Ошибка создания окна","Ошибка!",MB_OK);
	//return(0);
}


if (!(ButtonWND2 = CreateWindow(BUTTON_WINDOW_CLASS_NAME, // class
						       "OK", // title
						       (WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL), 
					 	       140,27,	  // initial x,y
						       116,350,  // initial width, height
						       hDlg,	  // handle to parent 
						       NULL,	  // handle to menu
						       fuzgame_hInstance,// instance of this application
						       NULL)))   // extra creation parms
{
	MessageBox(NULL,"Ошибка создания окна","Ошибка!",MB_OK);
	//return(0);
}

Button1Pos=0;
Button2Pos=0;
ShowWindow(ButtonWND1, SW_SHOW);
ShowWindow(ButtonWND2, SW_SHOW);

if (FuzzyMethod==0)SendDlgItemMessage(hDlg,IDC_RADIO1,BM_CLICK,0,0);
if (FuzzyMethod==1)SendDlgItemMessage(hDlg,IDC_RADIO2,BM_CLICK,0,0);

	//
	for(i=0;i<NGraphIn+NGraphOut;i++)
	{
		AddButton(i);
		RefreshPictures(i);
	}
	
	//конфигурируем парметры открытия/сохранения файлов
	fuzzyofn.lStructSize=sizeof(OPENFILENAME);
	fuzzyofn.hwndOwner=hDlg;
	fuzzyofn.nFilterIndex=1;
	fuzzyofn.lpstrFile=fuzzyszFile;
	fuzzyofn.nMaxFile=sizeof(fuzzyszFile);
	fuzzyofn.lpstrFileTitle=fuzzyszFileTitle;
	fuzzyofn.nMaxFileTitle=sizeof(fuzzyszFileTitle);
	fuzzyofn.lpstrCustomFilter=fuzzyCustomFilter;
	fuzzyofn.nMaxCustFilter=sizeof(fuzzyCustomFilter);
	fuzzyofn.lpstrFilter=fuzzyszFilter;
	fuzzyofn.lpstrDefExt="fuz";

}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDC_LINGVO: DialogBox(fuzgame_hInstance,MAKEINTRESOURCE(IDD_LINGVO),hDlg,EditFuncWnd);break;
	case IDC_ADDINPUT:
			{
				NGraphIn++;

				InputOutputFunc.push_back(WorkFunk);

				for(i=NGraphIn+NGraphOut-1;i>NGraphIn-1;i--)
				InputOutputFunc[i]=InputOutputFunc[i-1];


				for(i=0;i<DXY;i++)InputOutputFunc[NGraphIn-1].coord[i]=0;
				sprintf(InputOutputFunc[NGraphIn-1].Name,"%s","");

				AddButton(NGraphIn-1);
				for(i=0;i<NGraphIn+NGraphOut;i++)
				{
					RefreshPictures(i);
				}
				SendMessage(ButtonWND1,WM_VSCROLL,SB_LINERIGHT,0);
				SendMessage(ButtonWND1,WM_VSCROLL,SB_LINELEFT,0);
			}break;

	case IDC_ADDOUTPUT:
		{
				NGraphOut++;
				for(i=0;i<DXY;i++)WorkFunk.coord[i]=0;
				for(i=0;i<NAMELENG;i++)WorkFunk.Name[i]=0;

				InputOutputFunc.push_back(WorkFunk);

				AddButton(NGraphIn+NGraphOut-1);

				for(i=0;i<NGraphIn+NGraphOut;i++)
				{
					RefreshPictures(i);
				}

				SendMessage(ButtonWND2,WM_VSCROLL,SB_LINERIGHT,0);
				SendMessage(ButtonWND2,WM_VSCROLL,SB_LINELEFT,0);
			
			}break;
	case IDSAVE_GRAPH:FuzzyFileSaveAs(hDlg); break;
	case IDLOAD_GRAPH:
		{
			for(i=0;i<NGraphIn+NGraphOut;i++) 
			{
				if (InputOutputFunc[i].ButtonWND) DestroyWindow(InputOutputFunc[i].ButtonWND);
			}

			FuzzyFileOpen(hDlg);

			for(i=0;i<NGraphIn+NGraphOut;i++) 
			{
				AddButton(i);
				RefreshPictures(i);
			}
		}break;
	case IDOK:
		{
			OK=1;
			int regOK=1;
			for(int i=0;i<RegulationQuantity;i++)
			{
				if (regulationOK(regulation[i])==0)
				{
					regOK=0;
					MessageBox(hDlg,"Отредактируйте правильно правила","Ошибка в правилах",MB_OK);
					break;
				}
			}
			///////записать массивы в файл default
			if (regOK)
			{
				if(!WriteFuzzyFile(DefaultPath)) MessageBox(NULL,"Не удалось создать файл","Ошибка!",MB_OK);
				if (SendDlgItemMessage(hDlg,IDC_RADIO1,BM_GETCHECK,0,0)==BST_CHECKED)FuzzyMethod=0;
				if (SendDlgItemMessage(hDlg,IDC_RADIO2,BM_GETCHECK,0,0)==BST_CHECKED)FuzzyMethod=1;
				HMENU fuz_menu=GetMenu(FuzzyWND);
				CheckMenuItem(fuz_menu,ID_MENU_FITNESS,MF_BYCOMMAND|MFS_UNCHECKED);
				CheckMenuItem(fuz_menu,ID_MENU_FITNESS_FUZZY,MF_BYCOMMAND|MFS_CHECKED);
				SetFitFunc(1);
			}
			else break;
			///////////////////////////////////////////////
		}//break не нужен
	case IDCANCEL:
		{
			//for (i=0;i<NGraphIn+NGraphOut;i++)DeleteObject( InputOutputFunc[i].FuzzyBitmapIcon );
			if (OK==0)
			{
				///////считать массивы из файла default
				if(!ReadFuzzyFile(DefaultPath)) MessageBox(NULL,"Не удалось открыть файл","Ошибка!",MB_OK);
			}
			//UnregisterClass( BUTTON_WINDOW_CLASS_NAME,fuzgame_hInstance);
			FuzzyWndOpen=0;
			EndDialog( hDlg, 0 );
		}break;
	default:break;
	}
default:break;
}

return 0;
}


BOOL CALLBACK OutFuzzyGraph(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
int j;
switch(msg)
{
case WM_INITDIALOG:
	{
		SetFocus(GetDlgItem(hDlg,IDOK));
		OutFuzzyGraphWnd=GetDlgItem(hDlg,IDC_STATIC_GRAPH);//получаем дескриптор элемента
		OuthGraphDC=GetDC( OutFuzzyGraphWnd );//получаем контекст
		OuthMemGraphDC=CreateCompatibleDC( OuthGraphDC );//получаем контекст
		GetClientRect( OutFuzzyGraphWnd, &OutGraph_rect );//получаем размеры
		OutFuzzyBitmap=CreateCompatibleBitmap(OuthGraphDC,DXY, DXY);//создаем совместимый битмап
		OutGraphBitmap=CreateCompatibleBitmap(OuthGraphDC,DXY, DXY);//создаем совместимый битмап
		SetBkMode(OuthMemGraphDC,TRANSPARENT);
		 SelectObject(OuthGraphDC,OutGraphBitmap);//присоединяем битмап
		 SelectObject(OuthMemGraphDC,OutFuzzyBitmap);//присоединяем битмап
		SetTimer(hDlg,5,30,NULL);
	}break;
case WM_TIMER:
	{	//в этом месте рисуется изображение заново
		//перерисовываем изображение
		OutGraph_hbrush = (HBRUSH)GetStockObject(WHITE_BRUSH);//создаем кисть
		 SelectObject(OuthMemGraphDC, OutGraph_hbrush);//применяем кисть к поверхности
		OutGraph_hPen=CreatePen(PS_SOLID,2,RGB(0,0,255));//создаем перо
		 SelectObject(OuthMemGraphDC, OutGraph_hPen);//применяем перо к поверхности
		PatBlt(OuthMemGraphDC, 0, 0, DXY, DXY,PATCOPY);//рисуем прямоугольник выбранной кистью
			///здесь заполнить изображение из массива////////
			for(j=1;j<DXY;j++)
			{	
				MoveToEx(OuthMemGraphDC,j,DXY-OutPutFunc[j-1]*DXY,NULL);
				LineTo(OuthMemGraphDC,j,DXY-OutPutFunc[j]*DXY);
			}
		
		///
			DeleteObject( OutGraph_hbrush );
			DeleteObject( OutGraph_hPen );
		
		OutGraph_hPen=CreatePen(PS_DOT,1,RGB(0,0,0));//создаем перо
		 SelectObject(OuthMemGraphDC, OutGraph_hPen);//применяем перо к поверхности
		for(j=30;j<300;j+=30)
		{
			MoveToEx(OuthMemGraphDC,j,0,NULL);
			LineTo(OuthMemGraphDC,j,DXY);
			MoveToEx(OuthMemGraphDC,0,j,NULL);
			LineTo(OuthMemGraphDC,DXY,j);
		}
		DeleteObject( OutGraph_hPen );
		char buffer[255];
		sprintf(buffer,"%s%1.3f","Выходное значение: ",ReturnFuz);
		TextOut(OuthMemGraphDC,10,2,buffer,strlen(buffer));
		BitBlt(OuthGraphDC, OutGraph_rect.left+1, OutGraph_rect.top+1, OutGraph_rect.right, OutGraph_rect.bottom, 
				OuthMemGraphDC, 0, 0,SRCCOPY);
	}break;
case WM_PAINT:
	{
		HWND FuzzyDekartWnd;
		HDC  hDekartDC, hMemDekartDC;
		HBITMAP DekartBitmap, DekartMemBitmap;
		PAINTSTRUCT PaintStruct;
		COLORREF OldColor;
		char buffer[100];
		double f;
		FuzzyDekartWnd=GetDlgItem(hDlg,IDC_STATIC_DEKART);//получаем дескриптор элемента
		hDekartDC=BeginPaint( FuzzyDekartWnd,  &PaintStruct);//получаем контекст
		hMemDekartDC=CreateCompatibleDC( hDekartDC );//получаем контекст
		DekartBitmap=CreateCompatibleBitmap(hDekartDC,PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom);//создаем совместимый битмап
		 SelectObject(hDekartDC,DekartBitmap);//присоединяем битмап
		DekartMemBitmap=CreateCompatibleBitmap(hDekartDC,PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom);//создаем совместимый битмап
		 SelectObject(hMemDekartDC,DekartMemBitmap);//присоединяем битмап

		Graph_hbrush = CreateSolidBrush(RGB(210,210,210));//создаем кисть
		 SelectObject(hMemDekartDC, Graph_hbrush);//применяем кисть к поверхности
		Graph_hPen=(HPEN)GetStockObject(BLACK_PEN);//создаем перо
		 SelectObject(hMemDekartDC, Graph_hPen);//применяем перо к поверхности
		PatBlt(hMemDekartDC, PaintStruct.rcPaint.left, PaintStruct.rcPaint.top, PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom,PATCOPY);//рисуем прямоугольник выбранной кистью
		///
		OldColor=SetBkColor(hMemDekartDC,RGB(201,210,210));
		sprintf(buffer,"0");
		TextOut(hMemDekartDC,13,322,buffer,strlen(buffer));
		for (f=0.1;f<1;f+=0.1)
		{
			sprintf(buffer,"%1.1f",f);
			TextOut(hMemDekartDC, 13+f*300,322,buffer,strlen(buffer));
			TextOut(hMemDekartDC,2,314-f*300,buffer,strlen(buffer));
		}
		SetBkColor(hMemDekartDC,OldColor);
		///
		DeleteObject( Graph_hPen );
		DeleteObject( Graph_hbrush );

		BitBlt(hDekartDC, 0, 0, PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom, hMemDekartDC, 0, 0,SRCCOPY);

		DeleteDC( hMemDekartDC );
		EndPaint( FuzzyDekartWnd, &PaintStruct );
		DeleteObject( DekartBitmap );
		DeleteObject( DekartMemBitmap );
		SendMessage( OutputFuncWnd,WM_USER,0,0);
	}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDOK:
	case IDCANCEL:
		{
			KillTimer(hDlg,5);
			DeleteDC( OuthMemGraphDC );
			ReleaseDC( OutFuzzyGraphWnd, OuthGraphDC );
			DeleteObject( OutGraphBitmap );
			DeleteObject( OutFuzzyBitmap );
			ViewFuzFunc();
			DestroyWindow(hDlg);
		}break;
	default:break;
	}
default:break;
}
return 0;
}






///редактирование графиков
BOOL CALLBACK PopulFuzzyGraph(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
int j;
switch(msg)
{
case WM_INITDIALOG:
	{
		SetFocus(GetDlgItem(hDlg,IDOK));
		WorkFunk=InputOutputFunc[FuzClick];
		FuzzyGraphWnd=GetDlgItem(hDlg,IDC_STATIC_GRAPH);//получаем дескриптор элемента
		hGraphDC=GetDC( FuzzyGraphWnd );//получаем контекст
		hMemGraphDC=CreateCompatibleDC( hGraphDC );//получаем контекст
		hMemWorkDC=CreateCompatibleDC( hGraphDC );//получаем контекст
		GetClientRect( FuzzyGraphWnd, &Graph_rect );//получаем размеры
		FuzzyBitmap=CreateCompatibleBitmap(hGraphDC,DXY, DXY);//создаем совместимый битмап
		GraphBitmap=CreateCompatibleBitmap(hGraphDC,DXY, DXY);//создаем совместимый битмап
		WorkBitmap=CreateCompatibleBitmap(hGraphDC,DXY, DXY);//создаем совместимый битмап
		SetBkMode(hMemWorkDC,TRANSPARENT);
		 SelectObject(hGraphDC,GraphBitmap);//присоединяем битмап
		 SelectObject(hMemGraphDC,FuzzyBitmap);//присоединяем битмап
		 SelectObject(hMemWorkDC,WorkBitmap);//присоединяем битмап
		brefresh=1;
		SendDlgItemMessage(hDlg,IDC_EDIT_NAME,EM_LIMITTEXT,NAMELENG,0);
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_NAME),WorkFunk.Name);
		SetTimer(hDlg,2,10,NULL);
	}break;
case WM_TIMER:
	{	//в этом месте рисуется изображение заново
		if (brefresh==1)
		{
		//перерисовываем изображение
		Graph_hbrush = (HBRUSH)GetStockObject(WHITE_BRUSH);//создаем кисть
		 SelectObject(hMemGraphDC, Graph_hbrush);//применяем кисть к поверхности
		Graph_hPen=CreatePen(PS_SOLID,2,RGB(0,0,255));//создаем перо
		 SelectObject(hMemGraphDC, Graph_hPen);//применяем перо к поверхности
		PatBlt(hMemGraphDC, 0, 0, DXY, DXY,PATCOPY);//рисуем прямоугольник выбранной кистью
			///здесь заполнить изображение из массива////////
			for(j=1;j<DXY;j++)
			{	
				MoveToEx(hMemGraphDC,j,DXY-WorkFunk.coord[j-1],NULL);
				LineTo(hMemGraphDC,j,DXY-WorkFunk.coord[j]);
			}
			brefresh=0;
		
		///
			DeleteObject( Graph_hbrush );
			DeleteObject( Graph_hPen );
		}
		BitBlt(hMemWorkDC, Graph_rect.left, Graph_rect.top, Graph_rect.right, Graph_rect.bottom, 
				hMemGraphDC, 0, 0,SRCCOPY);
		///если надо рисовать новую линию, то рисуем
		if (drawline==1)
		{
			xyPos=GetMessagePos();
			
			drawline=1;
			GetWindowRect(GetDlgItem(hDlg,IDC_STATIC_GRAPH),&DialogPos);
		
			x_line2=LOWORD(xyPos)-DialogPos.left;
			y_line2=HIWORD(xyPos)-DialogPos.top;

			Graph_hPen=CreatePen(PS_SOLID,2,RGB(0,0,255));//создаем перо
			 SelectObject(hMemWorkDC, Graph_hPen);//применяем перо к поверхности
		
			MoveToEx(hMemWorkDC,x_line1,y_line1,NULL);
			LineTo(hMemWorkDC,x_line2,y_line2);

		
			DeleteObject(Graph_hPen);
			//записываем координаты линии
			if (recordline==1)
			{
				int xx1,xx2,xx,yy;
				recordline=0;
				drawline=0;
				brefresh=1;
				if(x_line1<x_line2) {xx1=x_line1;xx2=x_line2;}
				else				{xx2=x_line1;xx1=x_line2;}
				
				if (xx1<0)xx1=0;
				if (xx2>=DXY)xx2=DXY;

				if ((x_line1!=x_line2)&&(y_line1!=y_line2))
				{
					for(xx=xx1;xx<xx2;xx++)
					{
						yy=((xx-x_line1)*(y_line1-y_line2)/(x_line2-x_line1))+(DXY-y_line1);
						if ((yy>=0)&&(yy<DXY-1))
						WorkFunk.coord[xx]=yy;
						else
						{
							if (yy<0)WorkFunk.coord[xx]=0;
							if (yy>DXY-1)WorkFunk.coord[xx]=DXY-1;
						}
					}
				}
				else 
				{
					for(xx=xx1;xx<=xx2;xx++)
					{
						yy=DXY-y_line2;
						if ((yy>=0)&&(yy<DXY))
						WorkFunk.coord[xx]=yy;
						else
						{
							if (yy<0)WorkFunk.coord[xx]=0;
							if (yy>DXY-1)WorkFunk.coord[xx]=DXY-1;
						}
					}
				}
				ReleaseCapture();//освобождаем мышь
			}
		}
		///если надо, стираем
		if (bErase==1)
		{
			int xx,yy;
			xyPos=GetMessagePos();
			GetWindowRect(GetDlgItem(hDlg,IDC_STATIC_GRAPH),&DialogPos);

			xx=LOWORD(xyPos)-DialogPos.left;
			yy=HIWORD(xyPos)-DialogPos.top;

			if ((LOWORD(xyPos)-5>=DialogPos.left)&&(HIWORD(xyPos)>DialogPos.top)&&(LOWORD(xyPos)+5<DialogPos.right)&&(HIWORD(xyPos)<DialogPos.bottom))
			{
				int ii;
				HPEN hPen1;
				//ластик - линия
				Graph_hPen=CreatePen(PS_SOLID,10,RGB(255,255,128));//создаем перо
				 SelectObject(hMemWorkDC, Graph_hPen);//применяем перо к поверхности
				hPen1=CreatePen(PS_SOLID,10,RGB(255,255,255));//создаем перо
				 SelectObject(hMemGraphDC, hPen1);//применяем перо к поверхности

				MoveToEx(hMemWorkDC,xx,0,NULL);
				LineTo(hMemWorkDC,xx,DXY);
				MoveToEx(hMemGraphDC,xx,0,NULL);
				LineTo(hMemGraphDC,xx,DXY);

				for(ii=xx-5;ii<xx+5;ii++)
					if ((ii>=0)&&(ii<DXY))WorkFunk.coord[ii]=0;

				DeleteObject(Graph_hPen);
				DeleteObject(hPen1);
			}
		}
		///
		Graph_hPen=CreatePen(PS_DOT,1,RGB(0,0,0));//создаем перо
		 SelectObject(hMemWorkDC, Graph_hPen);//применяем перо к поверхности
		for(j=30;j<300;j+=30)
		{
			MoveToEx(hMemWorkDC,j,0,NULL);
			LineTo(hMemWorkDC,j,DXY);
			MoveToEx(hMemWorkDC,0,j,NULL);
			LineTo(hMemWorkDC,DXY,j);
		}
		DeleteObject( Graph_hPen );

		BitBlt(hGraphDC, Graph_rect.left+1, Graph_rect.top+1, Graph_rect.right, Graph_rect.bottom, 
				hMemWorkDC, 0, 0,SRCCOPY);
	}break;
case WM_PAINT:
	{
		HWND FuzzyDekartWnd;
		HDC  hDekartDC, hMemDekartDC;
		HBITMAP DekartBitmap, DekartMemBitmap;
		PAINTSTRUCT PaintStruct;
		COLORREF OldColor;
		char buffer[100];
		double f;
		FuzzyDekartWnd=GetDlgItem(hDlg,IDC_STATIC_DEKART);//получаем дескриптор элемента
		hDekartDC=BeginPaint( FuzzyDekartWnd,  &PaintStruct);//получаем контекст
		hMemDekartDC=CreateCompatibleDC( hDekartDC );//получаем контекст
		DekartBitmap=CreateCompatibleBitmap(hDekartDC,PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom);//создаем совместимый битмап
		 SelectObject(hDekartDC,DekartBitmap);//присоединяем битмап
		DekartMemBitmap=CreateCompatibleBitmap(hGraphDC,PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom);//создаем совместимый битмап
		 SelectObject(hMemDekartDC,DekartMemBitmap);//присоединяем битмап

		Graph_hbrush = CreateSolidBrush(RGB(210,210,210));//создаем кисть
		 SelectObject(hMemDekartDC, Graph_hbrush);//применяем кисть к поверхности
		Graph_hPen=(HPEN)GetStockObject(BLACK_PEN);//создаем перо
		 SelectObject(hMemDekartDC, Graph_hPen);//применяем перо к поверхности
		PatBlt(hMemDekartDC, PaintStruct.rcPaint.left, PaintStruct.rcPaint.top, PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom,PATCOPY);//рисуем прямоугольник выбранной кистью
		///
		OldColor=SetBkColor(hMemDekartDC,RGB(201,210,210));
		sprintf(buffer,"0");
		TextOut(hMemDekartDC,13,322,buffer,strlen(buffer));
		for (f=0.1;f<1;f+=0.1)
		{
			sprintf(buffer,"%1.1f",f);
			TextOut(hMemDekartDC, 13+f*300,322,buffer,strlen(buffer));
			TextOut(hMemDekartDC,2,314-f*300,buffer,strlen(buffer));
		}
		SetBkColor(hMemDekartDC,OldColor);
		///
		DeleteObject( Graph_hPen );
		DeleteObject( Graph_hbrush );

		BitBlt(hDekartDC, 0, 0, PaintStruct.rcPaint.right, PaintStruct.rcPaint.bottom, hMemDekartDC, 0, 0,SRCCOPY);

		DeleteDC( hMemDekartDC );
		EndPaint( FuzzyDekartWnd, &PaintStruct );
		DeleteObject( DekartBitmap );
		DeleteObject( DekartMemBitmap );
	}break;
case WM_LBUTTONDOWN:
		{
			RECT DialogPos;
			DWORD xyPos=GetMessagePos();
			
			GetWindowRect(GetDlgItem(hDlg,IDC_STATIC_GRAPH),&DialogPos);

			x_line1=LOWORD(xyPos)-DialogPos.left;
			y_line1=HIWORD(xyPos)-DialogPos.top;

			if ((LOWORD(xyPos)>DialogPos.left-25)&&(HIWORD(xyPos)>DialogPos.top-22)&&(LOWORD(xyPos)<DialogPos.right+25)&&(HIWORD(xyPos)<DialogPos.bottom+22))
			{
				drawline=1;//надо рисовать
				SetCapture(hDlg);//захватываем мышь
			}

		}break;
case WM_LBUTTONUP:
	{
		if(drawline==1)	recordline=1;//надо записать координаты линии
	}break;
case WM_RBUTTONDOWN:
	{
		bErase=1;
		drawline=0;
		recordline=0;
	}break;
case WM_RBUTTONUP:
	{
		bErase=0;
		drawline=0;
		recordline=0;
		brefresh=1;
	}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDC_EDIT_NAME:
		{
			if (HIWORD(wparam)==EN_ERRSPACE)MessageBox(hDlg,"мало памяти","Ошибка",MB_OK);
		}break;
	case IDC_ERASEFUNC:
		{
/////////////////////////
			int i;

			for(i=0;i<NGraphIn+NGraphOut;i++) 
			{
				if (InputOutputFunc[i].ButtonWND) DestroyWindow(InputOutputFunc[i].ButtonWND);
			}

			if (FuzClick<NGraphIn)NGraphIn--;
			else NGraphOut--;

			InputOutputFunc.erase(&InputOutputFunc[FuzClick]);
			for(i=0;i<NGraphIn+NGraphOut;i++) 
			{
				AddButton(i);
				RefreshPictures(i);
			}

			SendMessage(ButtonWND1,WM_VSCROLL,SB_LINERIGHT,0);
			SendMessage(ButtonWND1,WM_VSCROLL,SB_LINELEFT,0);
			SendMessage(ButtonWND2,WM_VSCROLL,SB_LINERIGHT,0);
			SendMessage(ButtonWND2,WM_VSCROLL,SB_LINELEFT,0);

/////////////////////////


			KillTimer(hDlg,2);
			DeleteDC( hMemGraphDC );
			DeleteDC( hMemWorkDC );
			ReleaseDC( FuzzyGraphWnd, hGraphDC );
			DeleteObject( GraphBitmap );
			DeleteObject( FuzzyBitmap );
			DeleteObject( WorkBitmap );
			EndDialog(hDlg,0);
		} break;
	case IDOK:
		{
			//переписываем массив
			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_NAME),WorkFunk.Name,NAMELENG);
			InputOutputFunc[FuzClick]=WorkFunk;
			RefreshPictures(FuzClick);
		}//break не нужен!!!
	case IDCANCEL:
		{
			KillTimer(hDlg,2);
			DeleteDC( hMemGraphDC );
			DeleteDC( hMemWorkDC );
			ReleaseDC( FuzzyGraphWnd, hGraphDC );
			DeleteObject( GraphBitmap );
			DeleteObject( FuzzyBitmap );
			DeleteObject( WorkBitmap );
			EndDialog(hDlg,0);
		}break;
	default:break;
	}
default:break;
}

return 0;
}
/////////////правила и переменные///////////////////////
int regulationOK(TYP_LINESTR regul)
{
int OK,counter,i;
TYP_BUFFER Text,Text1;

if (strlen(regul.Text)==0)return 0;
if (regul.Text[0]=='*') return 1;

sprintf(Text1,"%s",regul.Text);
//проверяем первое слово - IF
if (strchr(Text1,' ')==NULL)return 0;
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
if (!((strncmp("IF",Text1,counter)==0)||(strncmp("if",Text1,counter)==0)||(strncmp("ЕСЛИ",Text1,counter)==0)||(strncmp("если",Text1,counter)==0))) {return 0;}



sprintf(Text1,"%s",Text);
//проверяем лингв. переменную
if (strchr(Text1,' ')==NULL)return 0;
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
OK=0;
for(i=0;i<kolLP;i++)
if (strncmp(regLP[i],Text1,counter)==0){OK=1;break;}
if (OK==0)return 0;




sprintf(Text1,"%s",Text);
//проверяем слово IS
if (strchr(Text1,' ')==NULL)return 0;
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
if (!((strncmp("IS",Text1,counter)==0)||(strncmp("is",Text1,counter)==0)||(strncmp("ЕСТЬ",Text1,counter)==0)||(strncmp("есть",Text1,counter)==0))) {return 0;}


sprintf(Text1,"%s",Text);
//проверяем функцию
if (strchr(Text1,' ')==NULL)return 0;
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
OK=0;
for(i=0;i<NGraphIn;i++)
if (strncmp(InputOutputFunc[i].Name,Text1,counter)==0){OK=1;break;}
if (OK==0)return 0;



sprintf(Text1,"%s",Text);
//проверяем слово THEN
if (strchr(Text1,' ')==NULL)return 0;
sprintf(Text,"%s",strchr(Text1,' ')+1);
counter=strlen(Text1)-strlen(Text)-1;
if (!((strncmp("THEN",Text1,counter)==0)||(strncmp("then",Text1,counter)==0)||(strncmp("ТО",Text1,counter)==0)||(strncmp("то",Text1,counter)==0))) {return 0;}



sprintf(Text1,"%s",Text);
//проверяем функцию
counter=strlen(Text1);
OK=0;
for(i=NGraphIn;i<NGraphIn+NGraphOut;i++)
if (strncmp(InputOutputFunc[i].Name,Text1,counter)==0){OK=1;break;}
if (OK==0)return 0;

return 1;
}


BOOL CALLBACK EditFuncWnd(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
TYP_LINESTR TextBuffer;
int AllRegulationOK;
switch(msg)
{
case WM_INITDIALOG:
{	
	SetFocus(GetDlgItem(hDlg,IDC_EDITPR));
	SendDlgItemMessage(hDlg,IDC_EDITPR,EM_LIMITTEXT,10000,0);
	if (RegulationQuantity>0)
	{
		//char *BufferIn = new (char[indexText]);
		char BufferIn[10000];
		int i,k,j=0;

		for(i=0;i<RegulationQuantity;i++)
		{
			for(k=0;k<regulation[i].LengthText;k++)
			{
				BufferIn[j]=regulation[i].Text[k];
				j++;
			}
			BufferIn[j]=13;BufferIn[j+1]=10;j+=2;
		}
		BufferIn[j-2]=0;
		SendDlgItemMessage(hDlg,IDC_EDITPR,WM_SETTEXT ,0,(LPARAM)BufferIn);
		//delete BufferIn;
	}
	AllRegulationOK=0;
}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDC_LINGPR: CreateDialog(fuzgame_hInstance,MAKEINTRESOURCE(IDD_READPR),hDlg,ReadFuncWnd);break;
	case IDC_EDITPR:
		{
			switch(HIWORD(wparam))
			{
			case EN_UPDATE:
				{
					if (SendDlgItemMessage(hDlg,IDC_EDITPR,EM_GETLINECOUNT,0,0)>255)
						MessageBox(hDlg,"Превышено количество разрешенных строк","Ошибка",MB_OK);
				}break;
			case EN_ERRSPACE: MessageBox(hDlg,"Не хватает памяти","Ошибка",MB_OK);break;
			default:break;
			}
		}break;
	case IDCLOSE:
		{
			AllRegulationOK=1;
			RegulationQuantity=SendDlgItemMessage(hDlg,IDC_EDITPR,EM_GETLINECOUNT,0,0);//узнаем количество строк в тексте
			if ((SendDlgItemMessage(hDlg,IDC_EDITPR,EM_GETLINE ,0,(LPARAM)TextBuffer.Text)==0)&&(RegulationQuantity==1))RegulationQuantity=0;
			regulation.erase(regulation.begin(),regulation.end());//стираем предыдущее
			indexText=0;
			//запоминаем все правила
			for(int i=0;i<RegulationQuantity;i++)
			{
				TextBuffer.LengthText=SendDlgItemMessage(hDlg,IDC_EDITPR,EM_GETLINE ,i,(LPARAM)TextBuffer.Text);
				TextBuffer.Text[TextBuffer.LengthText]=0;
				if (regulationOK(TextBuffer)==1){regulation.push_back(TextBuffer);indexText+=TextBuffer.LengthText;}
				else 
				{
					char TextErrorMessage[30];
					sprintf(TextErrorMessage,"%s%i","Ошибка в строке ",i+1);
					MessageBox(hDlg,TextErrorMessage,"Ошибка в правиле",MB_OK);AllRegulationOK=0;	
					SetFocus(GetDlgItem(hDlg,IDC_EDITPR));
					SendDlgItemMessage(hDlg,IDC_EDITPR,EM_SETSEL ,(WPARAM)(indexText+i*2),(LPARAM)(indexText+TextBuffer.LengthText+i*2));
					break;
				}
			}
			if (AllRegulationOK==0)break;
		}
	case IDCANCEL:
		{
			//for (i=0;i<NGraphIn+NGraphOut;i++)DeleteObject( InputOutputFunc[i].FuzzyBitmapIcon );
			if (AllRegulationOK==0)
			{
				///////считать массивы из файла default
				if(!ReadFuzzyFile(DefaultPath)) MessageBox(NULL,"Не удалось открыть файл","Ошибка!",MB_OK);
			}
			EndDialog(hDlg,0);
		}break;
	default:break;
	}break;
default:break;
}
return 0;
}



BOOL CALLBACK ReadFuncWnd(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
switch(msg)
{
case WM_INITDIALOG:
{
	SetFocus(GetDlgItem(hDlg,IDOK));
}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDOK:
	case IDCANCEL:
		{
			DestroyWindow(hDlg);
			/*EndDialog(hDlg,0);*/
		}break;
	default:break;
	}break;
default:break;
}
return 0;
}
