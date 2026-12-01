#include "CheperaKPU.h"
#include "game.h"
#include "fuzzy.h"
#include "fitness.h"
#include "genetic.h"

#define KEYDOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)
#define KEYUP(vk_code)   ((GetAsyncKeyState(vk_code) & 0x8000) ? 0 : 1)
/////


///////////////////////GLOBALS//////////////////////
int bDrawRobot_Graphs=1;//на рабочем поле рисуется робот или графики
int blog_text_status=1;// логическая или текстовая инфорамция в правом окне

HWND game_hwnd;
HWND hStatusWnd;
HINSTANCE game_hInstance;

///////////////////////переменные для рисования////////////////////////////
HBITMAP game_hCompatibleBitmap,game_hCompatibleBitmap2;
HDC     hDC, hMemDC, temphDC, hConstDC;
RECT    game_rect;


//////////переменные для генетического алгоритма
//char curchrom[144]=  "10001011111000001111010000000101";//хорошая хромосома :)
int CurrentChrom[144];//текущая хромосома
TYP_FITNESS_PARAM GameFitnessParam;
TYP_FUZZY_FIT GameFuzzyFitParam;

//переменные для робота
const double robot_rad=23;// размер робота
double robot_xRefresh=100;//координата X робота
double robot_yRefresh=100;//координата Y робота
double robot_angleRefresh=0;//угол поворота робота
double robot_x=100;//координата X робота
double robot_y=100;//координата Y робота
double robot_xOld=0;//предыдущая координата X робота
double robot_yOld=0;//предыдущая координата Y робота
double robot_angle=0;//угол поворота робота
double robot_angleOld=0;//предыдущий угол поворота робота
const double dangle=(M_PI/40);//скорость поворота
TYP_XY DetectCoordRobot[8];

//переменные для целевой точки
int point_x=0;//координата X целевой точки
int point_y=0;//координата Y целевой точки
int bpoint_change=1;//флаг разрешения случайного изменения целевой точки

//общие переменные
int function_fit=0;//выбранная функция пригодности 0-обычная, 1-нечеткая
int right_whell=0;	//двидение правого колеса
int left_whell=0;	//двидение левого колеса
int right_whellOld=0;//прошлое двидение правого колеса
int left_whellOld=0; //прошлое двидение левого колеса
int LR[4]; //сигналы на лог. элементах
int logElem[8]={1,1,1,1,0,0,0,0};//Логический элемент
								 // 0-отсутствует, 1-ИЛИ 2-И
int whellCount=0;	//счетчик прокручиваний

double sinalpha,cosalpha;
double vector;//рассогласование
int sensor[9];//здесь хранятся показания датчиков
int sensorOld[9];//здесь хранятся предыдущие показания датчиков
int length_dat=12;//расстояние на которое действуют датчики
double game_EPS=length_dat+8; //ошибка вокруг целевой точки
TYP_XY XYdat[8];	// координаты датчиков
int obstacle=0;	//номер препятствия
HRGN rgn[4];	//хранит координаты препятствий

////////////////////////////////////////////
//флаги
int bOpenPopulation=0;
int bgame_start=0;//флаг - запущена ли игра
int bpause=0;	//флаг - приостановлена ли игра
int btraining=0;//флаг - обучение включено
int bvector=0;	//Флаг разрешает показывать рассогласование
int bkeyb=1;    //разрешено ли чтение клавиатуры
int bViewTraect=0;//Флаг разрешает показывать траекторию
int bsound=1;	//включен ли звук
int bViewDat=0; //отображать ли линии, показывающие ход лучей от датчиков
int btest_dat=0;//тестировать ли датчики
int CoordRefresh=0;
int bViewFit=0;
int bvaluation=1;


//FUNCTIONS////////////////////////////////////////
inline void Rotate(double &x, double &y)
{
	double xx=x,yy=y;
	x=(xx*cosalpha-yy*sinalpha);
	y=(xx*sinalpha+yy*cosalpha);
}

void RefreshTraining(int training)
{
	btraining=training;
}

void GetCoordGame(double *X,double *Y,double *A)
{
	*X=(int)robot_x;
	*Y=(int)robot_y;
	*A=robot_angle;
}

void GetPointCoord(double *X, double *Y)
{
	*X=(double)point_x;
	*Y=(double)point_y;
}

void SetPointCoord(double X, double Y)
{
	point_x=X;
	point_y=Y;
}

void SetCoordGame(double X,double Y,double A)
{
	CoordRefresh=1;
	robot_xRefresh=X;//координата X робота
	robot_yRefresh=Y;//координата Y робота
	robot_angleRefresh=A;//угол поворота робота
}


void GetRandomCoordGame(double *X,double *Y,double *A)
{
	*X=(int)(robot_rad+rand()*(field_x-(2*robot_rad))/RAND_MAX);
	*Y=(int)(robot_rad+rand()*(field_y-(2*robot_rad))/RAND_MAX);
	if((*X>field_x-robot_rad)||(*X<robot_rad)||(*Y>field_y-robot_rad)||(*Y<robot_rad))
		GetRandomCoordGame(X,Y,A);//рекурсия
	if (DetectObstacle(*X,*Y)) GetRandomCoordGame(X,Y,A);
	*A=robot_angle;
}
void GetRandomPointCoord(double *X, double *Y)
{
	*X=(int)(robot_rad+rand()*(field_x-(2*robot_rad))/RAND_MAX);
	*Y=(int)(robot_rad+rand()*(field_y-(2*robot_rad))/RAND_MAX);
	if((*X>field_x-robot_rad)||(*X<robot_rad)||(*Y>field_y-robot_rad)||(*Y<robot_rad))
		GetRandomPointCoord(X,Y);//рекурсия
	if (DetectObstacle(*X,*Y)) GetRandomPointCoord(X,Y);
}

void SetOpenPopulation()
{
	bOpenPopulation=0;
}

void ViewFuzFunc()
{
	bViewFit=0;
	CheckMenuItem(GetMenu(game_hwnd),ID_VIEW_FUZDLG,MF_BYCOMMAND|MFS_UNCHECKED);
}

void NewWorkChrom(char chromchar[],int N)
{
int i;
for (i=0;i<N;i++) CurrentChrom[i]=chromchar[i]-'0';
}


void DrawPoint()
{
HBRUSH  game_hbrush;
HPEN	game_hPen;
static int point_animate=game_EPS;//переменная для анимации
static int point_danimate=-2;//скорость анимации целевой точки
	game_hbrush = (HBRUSH)GetStockObject(NULL_BRUSH);//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=CreatePen(PS_SOLID,2,RGB(255,0,0));//создаем перо
	 (HPEN)SelectObject(hMemDC, game_hPen);//применяем перо к поверхности

	//анимированный круг
	Ellipse(hMemDC,point_x-point_animate,point_y-point_animate,point_x+point_animate,point_y+point_animate);
	//крестик
	MoveToEx(hMemDC,point_x+5,point_y+5,NULL);
	LineTo(hMemDC,point_x-5,point_y-5);
	MoveToEx(hMemDC,point_x-5,point_y+5,NULL);
	LineTo(hMemDC,point_x+5,point_y-5);
	/////////////////////

	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );

	//анимация
point_animate+=point_danimate;
if ((point_danimate<0)&&(point_animate<=8))
point_danimate=2;
if ((point_danimate>0)&&(point_animate>=game_EPS))
point_danimate=-2;
}


void DrawRobot()
{
HBRUSH  game_hbrush;
HPEN	game_hPen;
	double whell_x;
	double whell_y;
	int i;

	if (bViewDat==1)
	{
	 	game_hbrush=(HBRUSH)GetStockObject(NULL_BRUSH);//создаем перо
		 SelectObject(hMemDC,game_hbrush);
		game_hPen=CreatePen(PS_DOT,1,RGB(200,70,70));//создаем перо
		 SelectObject(hMemDC, game_hPen);//применяем перо к поверхности
		Ellipse(hMemDC,(int)(robot_x-robot_rad-length_dat),(int)(robot_y-robot_rad-length_dat),(int)(robot_x+robot_rad+length_dat),(int)(robot_y+robot_rad+length_dat));
		DeleteObject( game_hPen );
		DeleteObject( game_hbrush );

		for(i=0;i<8;i++)
		{
		if (sensor[i]==0)game_hPen=CreatePen(PS_SOLID,2,RGB(220,50,50));//создаем перо
		else game_hPen=CreatePen(PS_SOLID,2,RGB(50,220,50));

			 SelectObject(hMemDC, game_hPen);//применяем перо к поверхности
			MoveToEx(hMemDC,(int)(XYdat[i].x1),(int)(XYdat[i].y1),NULL);
			LineTo(hMemDC,(int)(XYdat[i].x2),(int)(XYdat[i].y2));
		DeleteObject( game_hPen );
		}
	}
	
	game_hbrush = CreateSolidBrush(RGB(0,0,255));//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(NULL_PEN);//создаем перо
	 SelectObject(hMemDC,game_hPen);

	//внешний круг
	Ellipse(hMemDC,(int)(robot_x-robot_rad),(int)(robot_y-robot_rad),(int)(robot_x+robot_rad),(int)(robot_y+robot_rad+1));
	//////////////

	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );

	
	game_hbrush = CreateSolidBrush(RGB(58,64,71));//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(NULL_PEN);//создаем перо
	 SelectObject(hMemDC,game_hPen);

	//внутренний круг
	Ellipse(hMemDC,(int)(robot_x-robot_rad+3),(int)(robot_y-robot_rad+3),(int)(robot_x+robot_rad-3),(int)(robot_y+robot_rad-2));
	/////////////////

	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );

	game_hbrush = CreateSolidBrush(RGB(58,64,71));//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(WHITE_PEN);//создаем перо
	 SelectObject(hMemDC, game_hPen);//применяем перо к поверхности
	
	 //направляющая линия	
	MoveToEx(hMemDC,(int)(robot_x),(int)(robot_y),NULL);
	whell_x=0;
	whell_y=-(robot_rad-3);
	Rotate(whell_x,whell_y);
	//LineTo(hMemDC, (int)(robot_x+(robot_rad-3)*sin(robot_angle)), (int)(robot_y-(robot_rad-3)*cos(robot_angle)));
	LineTo(hMemDC, (int)(robot_x+whell_x), (int)(robot_y+whell_y));

	//правое колесо
	whell_x=(robot_rad-7);
	whell_y=4;
	Rotate(whell_x,whell_y);
	MoveToEx(hMemDC,(int)(robot_x+whell_x),(int)(robot_y+whell_y),NULL);
	whell_x=(robot_rad-7);
	whell_y=-5;
	Rotate(whell_x,whell_y);
	LineTo(hMemDC, (int)(robot_x+whell_x),(int)(robot_y+whell_y));

	//левое колесо
	whell_x=-(robot_rad-6);
	whell_y=4;
	Rotate(whell_x,whell_y);
	MoveToEx(hMemDC,(int)(robot_x+whell_x),(int)(robot_y+whell_y),NULL);
	whell_x=-(robot_rad-6);
	whell_y=-5;
	Rotate(whell_x,whell_y);
	LineTo(hMemDC, (int)(robot_x+whell_x),(int)(robot_y+whell_y));

	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );
	if (bvector==1)
	{
		game_hPen=(HPEN)GetStockObject(WHITE_PEN);//создаем перо
		 SelectObject(hMemDC, game_hPen);//применяем перо к поверхности

		MoveToEx(hMemDC,(int)(robot_x),(int)(robot_y),NULL);
		LineTo(hMemDC,(int)(point_x),(int)(point_y));

		DeleteObject( game_hPen );
	}
}

void DrawRobotWindow()
{
HBITMAP game_hBitmap;
HBRUSH  game_hbrush;
HPEN	game_hPen;
int i;
	if (bViewTraect==1)
	{
		game_hPen=CreatePen(PS_DOT,1,RGB(0,255,0));//создаем перо
		 SelectObject(hConstDC,game_hPen);

		 SetPixel(hConstDC,robot_x,robot_y,RGB(0,255,0));

		DeleteObject(game_hPen);
	}
	BitBlt(hMemDC, game_rect.left, game_rect.top, game_rect.right, game_rect.bottom, 
		hConstDC, game_rect.left, game_rect.top,SRCCOPY);
	//если на поле есть препятствия...
	if (obstacle!=0)
	{
		game_hBitmap = LoadBitmap( game_hInstance, MAKEINTRESOURCE(IDB_BITMAP7) );//Загружаем фон из ресурсов
		game_hbrush = CreatePatternBrush(game_hBitmap);//создаем кисть
		 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
		game_hPen=(HPEN)GetStockObject(NULL_PEN);//создаем перо
		 SelectObject(hMemDC,game_hPen);
		for(i=0;i<4;i++) FillRgn(hMemDC,rgn[i],game_hbrush);
		DeleteObject( game_hBitmap );
		DeleteObject( game_hbrush );
		DeleteObject( game_hPen );
	}


	/*for(i=0;i<8;i++)
	{
		game_hPen=(HPEN)GetStockObject(BLACK_PEN);//создаем перо
		 SelectObject(hMemDC,game_hPen);

		MoveToEx(hMemDC,DetectCoordRobot[i].x1+robot_x,DetectCoordRobot[i].y1+robot_y,NULL);
		LineTo(hMemDC,DetectCoordRobot[i].x2+robot_x,DetectCoordRobot[i].y2+robot_y);
		
		DeleteObject( game_hPen );
	}*/


	DrawPoint();
	DrawRobot();
/////////////////////////////////////////////////////////////////
}

void DrawRightWindowText()
{
HBRUSH  game_hbrush;
HPEN	game_hPen;
char Buffer[50];
int i;
	game_hbrush = CreateSolidBrush(RGB(255,255,255));//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(NULL_PEN);//создаем перо
	 SelectObject(hMemDC,game_hPen);
	PatBlt(hMemDC, field_x-1, 0, game_rect.right, game_rect.bottom,PATCOPY);//рисуем прямоугольник выбранной кистью
	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );

	sprintf(Buffer,"Датчики:");
	TextOut(hMemDC,field_x,0,Buffer,strlen(Buffer));
	for(i=0;i<8;i++)
	{
		if (sensor[i]==1)sprintf(Buffer,"%i%s",i,"=АКТИВНЫЙ");
		else sprintf(Buffer,"%i%s",i,"=НЕ АКТИВНЫЙ");
		TextOut(hMemDC,field_x,17+i*17,Buffer,strlen(Buffer));
	}
/////////////
	sprintf(Buffer,"Логические элементы:");
	TextOut(hMemDC,field_x,155,Buffer,strlen(Buffer));
	for(i=0;i<4;i++)
	{
		if ((!bgame_start)||(bpause))
		{
			sprintf(Buffer,"%i%s",i,"- неизвестно");
		}
		else
		if (LR[i])sprintf(Buffer,"%i%s",i,"- есть сигнал");
		else sprintf(Buffer,"%i%s",i,"- нет сигнала");
		TextOut(hMemDC,field_x,170+i*17,Buffer,strlen(Buffer));
		sprintf(Buffer,"%i%i%i%i%i%i%i%i",
			CurrentChrom[i*4  ],CurrentChrom[i*4+1],CurrentChrom[i*4+2],CurrentChrom[i*4+3],
			CurrentChrom[i*4+4],CurrentChrom[i*4+5],CurrentChrom[i*4+6],CurrentChrom[i*4+7]);
		TextOut(hMemDC,field_x+100,170+i*17,Buffer,strlen(Buffer));
	}
}

void DrawRightWindow()
{
HBITMAP game_hBitmap;
BITMAP	game_bitmap;
HBRUSH  game_hbrush;
HPEN	game_hPen;
char *textdat="Датчики:";
//char *textsens[]={"0","1","2","3","4","5","6","7"};
char *textsens[]={"5","6","7","0","1","2","3","4"};
int swapdat[8]={5,6,7,0,1,2,3,4};
int bitmap_x,i,j;
int dup,dleft;
static double animate_l=0,animate_r=0;
//////////РИСУЕМ ОБЛАСТЬ СПРАВА/////
	game_hbrush = CreateSolidBrush(RGB(255,255,255));//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(NULL_PEN);//создаем перо
	 SelectObject(hMemDC,game_hPen);
	///
	PatBlt(hMemDC, field_x-1, 0, game_rect.right, game_rect.bottom,PATCOPY);//рисуем прямоугольник выбранной кистью

	game_hBitmap = LoadBitmap( game_hInstance, MAKEINTRESOURCE(IDB_BITMAP1) );//Загружаем рисунок из ресурсов
	GetObject(game_hBitmap, sizeof(BITMAP), &game_bitmap);
	SelectObject(temphDC, game_hBitmap);//применяем кисть к поверхности
	bitmap_x=info_x_center-(game_bitmap.bmWidth/2);	

	BitBlt(hMemDC, bitmap_x, 315, bitmap_x+game_bitmap.bmWidth, 315+game_bitmap.bmHeight,temphDC,0,0,SRCCOPY);
	DeleteObject( game_hBitmap );
	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );
///////////////////////////////////
	//рисование датчиков
	game_hPen=(HPEN)GetStockObject(BLACK_PEN);//создаем перо
	 SelectObject(hMemDC,game_hPen);
	for(i=0;i<8;i++)
	{
	if (sensor[swapdat[i]]==1)
	{
		game_hbrush = CreateSolidBrush(RGB(0,255,0));//создаем кисть
		 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	}
	else
	{
		game_hbrush = CreateSolidBrush(RGB(255,0,0));//создаем кисть
		 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	}
	bitmap_x=27+field_x+(31*i);
	Ellipse(hMemDC,bitmap_x-10,53,bitmap_x+10,73);
	TextOut(hMemDC,bitmap_x-4,30,textsens[i],strlen(textsens[i]));
	DeleteObject( game_hbrush );
	}

	bitmap_x=field_x+(info_x-8*strlen(textdat))/2;
	TextOut(hMemDC,bitmap_x,5,textdat,strlen(textdat));
	DeleteObject( game_hPen );
	/////////////рисуем анимированные колеса
	game_hbrush = (HBRUSH)GetStockObject(NULL_BRUSH);//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(BLACK_PEN);//создаем перо
	 SelectObject(hMemDC,game_hPen);
	
	Rectangle(hMemDC,info_x_center-76,305,info_x_center-55,356);
	Rectangle(hMemDC,info_x_center+76,305,info_x_center+55,356);

	animate_l-=left_whell*0.5;
	animate_r-=right_whell*0.5;

	if (animate_l<0) animate_l+=5;if (animate_l>5) animate_l-=5;
	if (animate_r<0) animate_r+=5;if (animate_r>5) animate_r-=5;

	for (i=0;i<10;i++)
	{
		bitmap_x=(int)(i*5+305+animate_l);
		MoveToEx(hMemDC,info_x_center-76,bitmap_x,NULL);
		LineTo(hMemDC,info_x_center-55,bitmap_x);
		///
		bitmap_x=(int)(i*5+305+animate_r);
		MoveToEx(hMemDC,info_x_center+75,bitmap_x,NULL);
		LineTo(hMemDC,info_x_center+55,bitmap_x);
	}

///////////////////рисуем логические элементы
	Rectangle(hMemDC,info_x_center-60,225,info_x_center-5,255);
	Rectangle(hMemDC,info_x_center+60,225,info_x_center+5,255);

	Rectangle(hMemDC,info_x_center-125,225,info_x_center-70,255);
	Rectangle(hMemDC,info_x_center+125,225,info_x_center+70,255);
	///
	/*Rectangle(hMemDC,info_x_center-60,125,info_x_center-5,155);
	Rectangle(hMemDC,info_x_center+60,125,info_x_center+5,155);

	Rectangle(hMemDC,info_x_center-125,125,info_x_center-70,155);
	Rectangle(hMemDC,info_x_center+125,125,info_x_center+70,155);*/
///////////
	MoveToEx(hMemDC,info_x_center-98,255,NULL);
	LineTo(hMemDC,info_x_center-77,331);
	MoveToEx(hMemDC,info_x_center-34,255,NULL);
	LineTo(hMemDC,info_x_center-55,331);
	///
	MoveToEx(hMemDC,info_x_center+98,255,NULL);
	LineTo(hMemDC,info_x_center+76,331);
	MoveToEx(hMemDC,info_x_center+34,255,NULL);
	LineTo(hMemDC,info_x_center+55,331);

	SetTextColor(hMemDC,RGB(255,0,0));

	//for (j=0;j<8;j++)
	for (j=0;j<4;j++)
	{
		if (j<4) {dup=232;dleft=j*65;}
		else {dup=132; dleft=(j-4)*65;}
		switch (logElem[j])
		{
			case 0: TextOut(hMemDC,field_x+23+dleft,dup,"ВЫКЛ",strlen("ВЫКЛ")); break;
			case 1: TextOut(hMemDC,field_x+28+dleft,dup,"ИЛИ",strlen("ИЛИ")); break;
			case 2: TextOut(hMemDC,field_x+38+dleft,dup,"И",strlen("И")); break;
			default:break;
		}
	}
	SetTextColor(hMemDC,RGB(0,0,0));


	DeleteObject( game_hPen );
	DeleteObject( game_hbrush );
/////Рисуем линии от датчиков//////
	game_hbrush = (HBRUSH)GetStockObject(NULL_BRUSH);//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности

	for (j=0;j<4;j++)
	for (i=0;i<8;i++)
	{
		if (CurrentChrom[j*8+swapdat[i]]==1)
		{
			if ((CurrentChrom[j*8+swapdat[i]]&sensor[swapdat[i]])==1)
			{
				game_hPen=CreatePen(PS_SOLID,2,RGB(0,255,0));//создаем перо
				 SelectObject(hMemDC,game_hPen);
			}
			else
			{
				game_hPen=(HPEN)GetStockObject(BLACK_PEN);//создаем перо
				 SelectObject(hMemDC,game_hPen);
			}

			bitmap_x=field_x+26+(i*31);
			MoveToEx(hMemDC,field_x+40+j*65,225,NULL);
			LineTo(hMemDC,field_x+27+(i*31),73);
			DeleteObject( game_hPen );
		}
	}

	DeleteObject( game_hbrush );
///////////////////

	
}

int trunc(double p)
{
int pi=(int)p;
double pd=pi;

if (pd>(p-0.5)) return (pi);
else return (pi+1);

}

BOOL DetectObstacle(double xx,double yy)
{ 
int i,j;
	for (i=0;i<8;i++)
	for (j=0;j<4;j++)
	if ((PtInRegion(rgn[j],trunc(DetectCoordRobot[i].x1+xx),trunc(DetectCoordRobot[i].y1+yy)))||
		(PtInRegion(rgn[j],trunc(DetectCoordRobot[i].x2+xx),trunc(DetectCoordRobot[i].y2+yy))))return TRUE;
	return FALSE;
}

void random_robot()
{
	robot_x=(int)(robot_rad+rand()*(field_x-(2*robot_rad))/RAND_MAX);
	robot_y=(int)(robot_rad+rand()*(field_y-(2*robot_rad))/RAND_MAX);
	if((robot_x>field_x-robot_rad)||(robot_x<robot_rad)||(robot_y>field_y-robot_rad)||(robot_y<robot_rad))
		random_robot();//рекурсия
	if (DetectObstacle(robot_x,robot_y)) random_robot();
//	SetGeneticCoord(robot_x,robot_y);
}

void generate_point()
{
	point_x=(int)(robot_rad+rand()*(field_x-(2*robot_rad))/RAND_MAX);
	point_y=(int)(robot_rad+rand()*(field_y-(2*robot_rad))/RAND_MAX);
	if((point_x>field_x-robot_rad)||(point_x<robot_rad)||(point_y>field_y-robot_rad)||(point_y<robot_rad))
		generate_point();//рекурсия
	if (DetectObstacle(point_x,point_y)) generate_point();
	if (sqrt((robot_x-point_x)*(robot_x-point_x)+(robot_y-point_y)*(robot_y-point_y))<50) generate_point();
}

void Move_OK()
{
	bpoint_change=1;
if (bsound==1)MessageBeep(-1);
}

void Put_Obstacle()
{
	switch (obstacle)
	{
	case 0:{
			rgn[0]=CreateRoundRectRgn(0,0,0,0,0,0);
			rgn[1]=CreateRoundRectRgn(0,0,0,0,0,0);
			rgn[2]=CreateRoundRectRgn(0,0,0,0,0,0);
			rgn[3]=CreateRoundRectRgn(0,0,0,0,0,0);
			}break;
	case 1:
		   {
			rgn[0]=CreateRoundRectRgn(100,150,380,280,50,50);
			rgn[1]=CreateRoundRectRgn(0,0,0,0,0,0);
			rgn[2]=CreateRoundRectRgn(0,0,0,0,0,0);
			rgn[3]=CreateRoundRectRgn(0,0,0,0,0,0);
		   }break;
	case 2:{
			rgn[0]=CreateRoundRectRgn(2,330,120,449,50,50);
			rgn[1]=CreateRoundRectRgn(350,2,479,120,50,50);
			rgn[2]=CreateRoundRectRgn(120,120,250,250,50,50);
			rgn[3]=CreateRoundRectRgn(230,230,360,360,50,50);
		   }break;
	case 3:{
			rgn[0]=CreateRoundRectRgn(100,100,400,140,50,50);
			rgn[1]=CreateRoundRectRgn(100,210,160,340,50,50);
			rgn[2]=CreateRoundRectRgn(100,300,400,360,50,50);
			rgn[3]=CreateRoundRectRgn(320,100,400,230,50,50);
		   }break;
	case 4:{
			rgn[0]=CreateRoundRectRgn(90,200,160,270,50,50);
			rgn[1]=CreateRoundRectRgn(200,100,270,170,50,50);
			rgn[2]=CreateRoundRectRgn(310,200,380,270,50,50);
			rgn[3]=CreateRoundRectRgn(200,300,270,370,50,50);
		   }break;
	default:break;
	}
}

void GameMain()
{
	//основная логика игры
	main_logic();
	//графика
	if (bDrawRobot_Graphs)
		DrawRobotWindow();
	else
		DrawGraphWindow(hMemDC);
	if (blog_text_status==1)
		DrawRightWindow();
	else
		DrawRightWindowText();

//КОПИРУЕМ ИЗОБРАЖЕНИЕ НА ПЕРВИЧНУЮ ПОВЕРХНОСТЬ//////////////////
	BitBlt(hDC, game_rect.left, game_rect.top, game_rect.right, game_rect.bottom, 
		hMemDC, game_rect.left, game_rect.top,SRCCOPY);
}

void Init_ConstDC()
{
HBITMAP game_hBitmap;
HBRUSH  game_hbrush;
HPEN	game_hPen;

game_hBitmap = LoadBitmap( game_hInstance, MAKEINTRESOURCE(IDB_BITMAP3) );//Загружаем фон из ресурсов

	game_hbrush = CreatePatternBrush(game_hBitmap);//создаем кисть
	 SelectObject(hConstDC, game_hbrush);//применяем кисть к поверхности
	game_hPen=(HPEN)GetStockObject(NULL_PEN);//создаем перо
	 SelectObject(hConstDC,game_hPen);
	
	 /////
	PatBlt(hConstDC, 0, 0, game_rect.right-info_x, game_rect.bottom,PATCOPY);//рисуем прямоугольник выбранной кистью
	//////
	DeleteObject( game_hBitmap );
	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );

}

void Init_Game(HWND hwnd, HINSTANCE hInstance,HWND hStatusWindow)
{
int i;
	game_hwnd=hwnd;
	game_hInstance=hInstance;
	hStatusWnd=hStatusWindow;
	hDC = GetDC( game_hwnd );//Открываем основной контекст(поверхнотсь)
	hMemDC = CreateCompatibleDC( hDC );//Открываем контекст в памяти(поверхнотсь)
	hConstDC=CreateCompatibleDC( hDC );//Открываем контекст в памяти(поверхнотсь)
	temphDC = CreateCompatibleDC( hDC );//Открываем контекст в памяти(вспомогательный)
	GetClientRect( game_hwnd, &game_rect );//запоминаем размеры рабочей области окна
	game_rect.top-=20;// Оставляем место для строки состояния
	// Создаем рабочую область в памяти
	game_hCompatibleBitmap=CreateCompatibleBitmap(hDC,game_rect.right, game_rect.bottom);
	game_hCompatibleBitmap2=CreateCompatibleBitmap(hDC,game_rect.right, game_rect.bottom);
	SelectObject(hMemDC,game_hCompatibleBitmap);
	SelectObject(hConstDC,game_hCompatibleBitmap2);
	Init_ConstDC();
	SetBkMode(hMemDC,TRANSPARENT);
	
/*	for(i=0;i<32;i++)
		CurrentChrom[i]=curchrom[i]-'0';*/

	rgn[0]=CreateRoundRectRgn(0,0,0,0,0,0);
	rgn[1]=CreateRoundRectRgn(0,0,0,0,0,0);
	rgn[2]=CreateRoundRectRgn(0,0,0,0,0,0);
	rgn[3]=CreateRoundRectRgn(0,0,0,0,0,0);

	DetectCoordRobot[0].x1=0;
	DetectCoordRobot[0].y1=-robot_rad;
	DetectCoordRobot[0].x2=0;
	DetectCoordRobot[0].y2=robot_rad;

	DetectCoordRobot[1].x1=-robot_rad;
	DetectCoordRobot[1].y1=0;
	DetectCoordRobot[1].x2=robot_rad;
	DetectCoordRobot[1].y2=0;

	DetectCoordRobot[2].x1=(-robot_rad)*M_SQRT_2;
	DetectCoordRobot[2].y1=(-robot_rad)*M_SQRT_2;
	DetectCoordRobot[2].x2=(robot_rad)*M_SQRT_2;
	DetectCoordRobot[2].y2=(robot_rad)*M_SQRT_2;

	DetectCoordRobot[3].x1=(robot_rad)*M_SQRT_2;
	DetectCoordRobot[3].y1=(-robot_rad)*M_SQRT_2;
	DetectCoordRobot[3].x2=(-robot_rad)*M_SQRT_2;
	DetectCoordRobot[3].y2=(robot_rad)*M_SQRT_2;
for (i=0;i<4;i++)
{
	DetectCoordRobot[i+4].x1=(DetectCoordRobot[i].x1*cos(M_PI/8.0)-DetectCoordRobot[i].y1*sin(M_PI/8.0));
	DetectCoordRobot[i+4].y1=(DetectCoordRobot[i].x1*sin(M_PI/8.0)+DetectCoordRobot[i].y1*cos(M_PI/8.0));

	DetectCoordRobot[i+4].x2=(DetectCoordRobot[i].x2*cos(M_PI/8.0)-DetectCoordRobot[i].y2*sin(M_PI/8.0));
	DetectCoordRobot[i+4].y2=(DetectCoordRobot[i].x2*sin(M_PI/8.0)+DetectCoordRobot[i].y2*cos(M_PI/8.0));
}
	random_robot();
	sinalpha=sin(robot_angle);
	cosalpha=cos(robot_angle);
	GetSensor(0);
	robot_xOld=robot_x;
	robot_yOld=robot_y;
}

void Destroy_Game()
{
// Освобождаем ресурсы
	DeleteDC( temphDC );
	DeleteDC( hMemDC );
	DeleteDC( hConstDC );
	ReleaseDC( game_hwnd, hDC );
	DeleteObject( game_hCompatibleBitmap ); 
	DeleteObject( game_hCompatibleBitmap2 ); 
}
////////////////////////////////////////////////////////////////////////////////////////////
void main_logic()
{
int robot_return=0;
int i;
	right_whell=0;
	left_whell=0;
	vector=sqrt((robot_x-point_x)*(robot_x-point_x)+(robot_y-point_y)*(robot_y-point_y));
	if (btest_dat==0)GetSensor(1);
	if (vector<=game_EPS)
	{
		if (btraining) SetPointOK();
		else Move_OK();
	}
	//генерация случайного положения целевой точки
	if (bpoint_change)
	{
		bpoint_change=0;
		generate_point();
	}
	if (btest_dat){generate_move();SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Режим тестирования датчиков");}


rape_dat();	

if ((bgame_start)&&(!bpause))
{
generate_move();


////////Обработка ситуации зацикливания////
if ((right_whell*left_whell<0)&&(right_whellOld*left_whellOld<0)&&
	(right_whell==-right_whellOld)&&(left_whell==-left_whellOld))
{
	
	for(i=0;i<9;i++) sensor[i]=0;
rape_dat();
generate_move();	
}

if ((right_whellOld!=right_whell)||(left_whellOld!=left_whell))
{
	for (i=0;i<9;i++) sensorOld[i]=sensor[i];
	//whellCount=0;
	left_whellOld=left_whell;
	right_whellOld=right_whell;
}
//если воткнулся
if ((robot_x!=robot_xOld)||(robot_y!=robot_yOld)||(robot_angle!=robot_angleOld))
{
	robot_xOld=robot_x;
	robot_yOld=robot_y;
	robot_angleOld=robot_angle;
}
else
{
	whellCount++;
	if (whellCount==5)
	{
		whellCount=0;
		for(i=0;i<9;i++)sensor[i]=0;
		if (!btraining)
		if(rand()>(RAND_MAX/2.0))
		//if((sensor[1]==1)||(sensor[2]==1)||(sensor[3]==1))
		{
			sensor[1]=1;sensor[2]=1;sensor[3]=1;sensor[8]=3;
		}
		else
		{
			sensor[0]=1;sensor[6]=1;sensor[7]=1;sensor[8]=3;
		}
		generate_move();
	}
}
//
////////////////////////////////////////////

}
//////////// опрос нажатых клавиш
if ((GetFocus()==game_hwnd)&&(bkeyb)&&(btest_dat==0))
{
if KEYDOWN(VK_F1) PostMessage(game_hwnd,WM_COMMAND,ID_MENU_HELP,0);
if KEYDOWN(VK_UP)
{
	right_whell=1;
	left_whell=1;
}
else if KEYDOWN(VK_DOWN)
{
	right_whell=-1;
	left_whell=-1;
}
else if KEYDOWN(VK_LEFT)
{
	right_whell=1;
	left_whell=-1;
}
else if KEYDOWN(VK_RIGHT)
{
	right_whell=-1;
	left_whell=1;
}
//увеличение/уменьшение радиуса действия датчиков
if ((KEYDOWN(0x5A))&&(length_dat>-1)){length_dat--;game_EPS=length_dat+8;}
else if ((KEYDOWN(0x58))&&(length_dat<35)){length_dat++;game_EPS=length_dat+8;}
}
//////////
robot_xOld=robot_x;
robot_yOld=robot_y;
if (btest_dat==0)
{
if ((right_whell==left_whell)&&(left_whell!=0))
{
	robot_x+=right_whell*3*sinalpha;
	robot_y-=right_whell*3*cosalpha;
}
else
if (right_whell!=left_whell)
{
	robot_angle+=(dangle*left_whell);

	if (robot_angle<-M_PI) robot_angle=robot_angle+2.0*M_PI;
	if (robot_angle>=M_PI) robot_angle=robot_angle-2.0*M_PI;

	/*if (robot_angle<0) robot_angle+=2.0*M_PI;

	if (robot_angle>=2*M_PI)robot_angle-=2*M_PI;*/
	

	sinalpha=sin(robot_angle);
	cosalpha=cos(robot_angle);
}
if ((robot_x<(0+robot_rad))||(robot_y<(0+robot_rad))||(robot_x>(field_x-robot_rad))||(robot_y>(field_y-robot_rad)))robot_return=1;
//обработать если робот наезжает на препятствие
if (DetectObstacle(robot_x,robot_y))robot_return=1;

if (robot_return==1)
{
	robot_x=robot_xOld;
	robot_y=robot_yOld;
}

GetSensor(0);
if ((btraining)&&(bgame_start)&&(!bpause))
{
	GameFitnessParam.S=sensor[8];
	GameFuzzyFitParam.Dat=sensor[8];
	GameFuzzyFitParam.VectorError=vector;
	if ((left_whell==0)&&(right_whell==0)){GameFitnessParam.A=0;GameFuzzyFitParam.Rotate=0;GameFuzzyFitParam.Move=0;}
	else {GameFitnessParam.A=1;GameFuzzyFitParam.Move=1;}
	if (GameFitnessParam.A==1)
	{
		if (left_whell==right_whell) {GameFitnessParam.C=10;GameFuzzyFitParam.Rotate=0;}
		else if (left_whell<right_whell) {GameFitnessParam.C=-1;GameFuzzyFitParam.Rotate=-1;}
		else {GameFitnessParam.C=1;GameFuzzyFitParam.Rotate=1;}
	}
	else GameFitnessParam.C=0;
	
	GameFitnessParam.D=(left_whell+right_whell)*10;
	GameFitnessParam.V=(left_whell-right_whell)*10;

	

	if (CoordRefresh)
	{
		robot_x=robot_xRefresh;
		robot_y=robot_yRefresh;
		robot_angle=robot_angleRefresh;
		robot_xOld=robot_xRefresh;
		robot_yOld=robot_yRefresh;
		robot_angleOld=robot_angleRefresh;
		sinalpha=sin(robot_angle);
		cosalpha=cos(robot_angle);
		CoordRefresh=0;
	}

	SetFitnesParam(GameFitnessParam);
	SetFitnesFuzzyParam(GameFuzzyFitParam);
	RunGenetic(function_fit);
}
}
}

void GetSensor(int pp)
{
int i,j;
// вычисление точек координат линий датчиков
XYdat[0].x1=-5;XYdat[0].y1=-22;
XYdat[0].x2=-5;XYdat[0].y2=-23-length_dat;

XYdat[1].x1=5;XYdat[1].y1=-22;
XYdat[1].x2=5;XYdat[1].y2=-23-length_dat;

XYdat[2].x1=22*M_SQRT_2;XYdat[2].y1=-22*M_SQRT_2;
XYdat[2].x2=(23+length_dat)*M_SQRT_2;XYdat[2].y2=-(23+length_dat)*M_SQRT_2;

XYdat[3].x1=22;XYdat[3].y1=0;
XYdat[3].x2=23+length_dat;XYdat[3].y2=0;

XYdat[4].x1=5;XYdat[4].y1=21;
XYdat[4].x2=5;XYdat[4].y2=22+length_dat;

XYdat[5].x1=-5;XYdat[5].y1=21;
XYdat[5].x2=-5;XYdat[5].y2=22+length_dat;

XYdat[6].x1=-22;XYdat[6].y1=0;
XYdat[6].x2=-23-length_dat;XYdat[6].y2=0;

XYdat[7].x1=-22*M_SQRT_2;XYdat[7].y1=-22*M_SQRT_2;
XYdat[7].x2=-(23+length_dat)*M_SQRT_2;XYdat[7].y2=-(23+length_dat)*M_SQRT_2;
for (i=0;i<8;i++)
{
	//обнуление датчиков
	if (pp) sensor[i]=0;
	//поворот датчиков на угол робота
	Rotate(XYdat[i].x1,XYdat[i].y1);Rotate(XYdat[i].x2,XYdat[i].y2);
	XYdat[i].x1+=robot_x;
	XYdat[i].y1+=robot_y;
	XYdat[i].x2+=robot_x;
	XYdat[i].y2+=robot_y;
	//опрос датчиков
	if (pp)
	if ((XYdat[i].x2<=1)||(XYdat[i].x2>=field_x-1)||(XYdat[i].y2<=1)||(XYdat[i].y2>=field_y-1))	sensor[i]=1;
	for(j=0;j<4;j++)
	{
		if (PtInRegion(rgn[j],XYdat[i].x2,XYdat[i].y2))sensor[i]=1;
	}
}
//вычисление количества сработавших датчиков и сохранение этого значения в sensor[8]
sensor[8]=0;
for(i=0;i<8;i++) if (sensor[i]==1)sensor[8]++;
if (pp)
{
	/*if (sensor[8]==0){GameFitnessParam.T=0;GameFuzzyFitParam.Obstacle=0;}
	else {GameFitnessParam.T=1;GameFuzzyFitParam.Obstacle=1;}*/
}
}

void nokeyb(int keyb)
{
	bkeyb=keyb;
}

///////Функции работы с сообщениями мыши
void OnLButtonDown(LPARAM lparam)
{
int xx,yy;
xx=LOWORD(lparam);
yy=HIWORD(lparam);
int swapdat[8]={5,6,7,0,1,2,3,4};
int i,x_d;
if ((btest_dat)&&(blog_text_status==1))
for (i=0;i<8;i++)
{
	x_d=27+field_x+(31*i);
	if ((((xx-x_d)*(xx-x_d))+((yy-63)*(yy-63)))<100)sensor[swapdat[i]]=!sensor[swapdat[i]];
}
	if (bDrawRobot_Graphs)
	if ( (xx>robot_rad) && (xx<(field_x-robot_rad)) && (yy>robot_rad) && (yy<(field_y-robot_rad)) )
	{
		if ( (!DetectObstacle(xx,yy)) && (sqrt((robot_x-xx)*(robot_x-xx)+(robot_y-yy)*(robot_y-yy))>23) )
		{
			point_x=xx;
			point_y=yy;
		}
	}
}

void OnRButtonDown(HWND hwnd,int speed)
{
	HMENU Menu=NULL,SubMenu=NULL;
	UINT SubMenuFlag1,SubMenuFlag2,SubMenuFlag3;
	UINT MenuFlagPause,MenuFlagContinue;
	DWORD xyPos=GetMessagePos();
if (!bDrawRobot_Graphs) return;
	Menu=CreatePopupMenu();
	SubMenu=CreatePopupMenu();

	if (speed==MIN_SPEED)SubMenuFlag1=MF_ENABLED|MF_STRING|MF_CHECKED;else SubMenuFlag1=MF_ENABLED|MF_STRING;
	if (speed==NOR_SPEED)SubMenuFlag2=MF_ENABLED|MF_STRING|MF_CHECKED;else SubMenuFlag2=MF_ENABLED|MF_STRING;
	if (speed==MAX_SPEED)SubMenuFlag3=MF_ENABLED|MF_STRING|MF_CHECKED;else SubMenuFlag3=MF_ENABLED|MF_STRING;

	AppendMenu(SubMenu,SubMenuFlag1,IDM_CONTEXT_SUB1,"MIN");
	AppendMenu(SubMenu,SubMenuFlag2,IDM_CONTEXT_SUB2,"MID");
	AppendMenu(SubMenu,SubMenuFlag3,IDM_CONTEXT_SUB3,"MAX");

	if (bgame_start==0){MenuFlagPause=MF_GRAYED|MF_STRING;MenuFlagContinue=MF_GRAYED|MF_STRING;}
	else 
	{
		if (bpause==1)	{MenuFlagPause=MF_GRAYED|MF_STRING;MenuFlagContinue=MF_ENABLED|MF_STRING;}
		else			{MenuFlagPause=MF_ENABLED|MF_STRING;MenuFlagContinue=MF_GRAYED|MF_STRING;}
	}

	AppendMenu(Menu,MenuFlagPause,IDM_CONTEXT_PAUSE,"Пауза");
	AppendMenu(Menu,MenuFlagContinue,IDM_CONTEXT_CONTINUE,"Продолжить");
	AppendMenu(Menu,MF_POPUP|MF_STRING,(UINT)SubMenu,"Скорость");
	
	AppendMenu(Menu,MF_ENABLED|MF_SEPARATOR,NULL,"");
	AppendMenu(Menu,MF_ENABLED|MF_STRING,IDM_CONTEXT_CANCEL,"Отмена");

	TrackPopupMenu(Menu,TPM_CENTERALIGN|TPM_TOPALIGN|TPM_LEFTBUTTON, LOWORD(xyPos), HIWORD(xyPos), 0, hwnd,NULL);
	DestroyMenu(SubMenu);
	DestroyMenu(Menu);
}

void SetFitFunc(int F)
{
	function_fit=F;
}

///////Функции работы с сообщениями меню
void OnCommand(UINT menu_param)
{
	int i;
	HMENU main_menu=GetMenu(game_hwnd);
	switch(menu_param)
	{
		//плавающее окошко
		case IDM_CONTEXT_PAUSE:{bpause=1;SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Пауза");}break;
		case IDM_CONTEXT_CONTINUE:{bpause=0;SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Ready");}break;
		case IDM_CONTEXT_CANCEL:{}break;
		//главное меню
		case ID_VIEW_FITNESS:{if((btraining==1)&&(bvaluation))
								{
									bDrawRobot_Graphs=0;
									CheckMenuItem(main_menu,ID_VIEW_FITNESS,MF_BYCOMMAND|MFS_CHECKED);
									CheckMenuItem(main_menu,ID_VIEW_ROBOT,MF_BYCOMMAND|MFS_UNCHECKED);
									//SendMessage(game_hwnd,WM_COMMAND,ID_VIEW_TRAJECTORY,0);
									SetModeSpeed(1);
								}
							  else MessageBox(game_hwnd,"Графики пригодности могут быть\nпоказаны только в режиме обучения.","Обучение не включено",MB_OK);}break;
		case ID_VIEW_ROBOT:{bDrawRobot_Graphs=1;CheckMenuItem(main_menu,ID_VIEW_ROBOT,MF_BYCOMMAND|MFS_CHECKED);
												CheckMenuItem(main_menu,ID_VIEW_FITNESS,MF_BYCOMMAND|MFS_UNCHECKED);
												SetModeSpeed(0);
						   }break;
		case ID_VIEW_LINE: {if (bvector==1){bvector=0;CheckMenuItem(main_menu,ID_VIEW_LINE,MF_BYCOMMAND|MFS_UNCHECKED);}
							else {bvector=1;CheckMenuItem(main_menu,ID_VIEW_LINE,MF_BYCOMMAND|MFS_CHECKED);}}break;
		case ID_STATUS_LOGIC:{blog_text_status=1;CheckMenuItem(main_menu,ID_STATUS_LOGIC,MF_BYCOMMAND|MFS_CHECKED);
												 CheckMenuItem(main_menu,ID_STATUS_TEXT,MF_BYCOMMAND|MFS_UNCHECKED);}break;
		case ID_STATUS_TEXT:{blog_text_status=0;CheckMenuItem(main_menu,ID_STATUS_TEXT,MF_BYCOMMAND|MFS_CHECKED);
												 CheckMenuItem(main_menu,ID_STATUS_LOGIC,MF_BYCOMMAND|MFS_UNCHECKED);}break;
		case ID_STATUS_SOUND: { if (bsound==1){bsound=0;CheckMenuItem(main_menu,ID_STATUS_SOUND,MF_BYCOMMAND|MFS_UNCHECKED);}
								else {bsound=1;CheckMenuItem(main_menu,ID_STATUS_SOUND,MF_BYCOMMAND|MFS_CHECKED);} }break;
		case ID_MENU_START:{if((btraining)&&(GetTrainParam()))if(MessageBox(NULL,"Вы хотите начать обучение с начала?","Внимание",MB_YESNO)==IDYES) ResetTraining(); bgame_start=1;bpause=0;btest_dat=0;CheckMenuItem(main_menu,ID_MENU_TEST,MF_BYCOMMAND|MFS_UNCHECKED);}break;
		case ID_MENU_VALUATION:
			{
				if (bvaluation==1){bvaluation=0;SendMessage(game_hwnd,WM_COMMAND,ID_VIEW_ROBOT,0);CheckMenuItem(main_menu,ID_MENU_VALUATION,MF_BYCOMMAND|MFS_CHECKED);}
				else {bvaluation=1;CheckMenuItem(main_menu,ID_MENU_VALUATION,MF_BYCOMMAND|MFS_UNCHECKED);}
				SetValuation(bvaluation);
			}break;
		case ID_MENU_STOP:{bgame_start=0;bpause=0;}break;
		case ID_MENU_POPULATION:{if(!bOpenPopulation){bOpenPopulation=1;CreateDialog(game_hInstance,MAKEINTRESOURCE(IDD_DIALOG_CHROMOS),game_hwnd,PopulDialogProc);}}break;
		case ID_MENU_ABOUT:{DialogBox(game_hInstance,MAKEINTRESOURCE(IDD_ABOUTBOX),game_hwnd,PopulAboutProc);}break;
		case ID_MENU_GA:{DialogBox(game_hInstance,MAKEINTRESOURCE(IDD_DIALOG_GA),game_hwnd,PopulGAProc);}break;
		case ID_VIEW_FUZDLG:
			{
				if (bViewFit){bViewFit=0;ShowOutWindow(bViewFit);CheckMenuItem(main_menu,ID_VIEW_FUZDLG,MF_BYCOMMAND|MFS_UNCHECKED);}
				else{bViewFit=1;ShowOutWindow(bViewFit);CheckMenuItem(main_menu,ID_VIEW_FUZDLG,MF_BYCOMMAND|MFS_CHECKED);}
			}break;
		case ID_MENU_TEST:{bgame_start=0;bpause=0;btest_dat=!btest_dat;
						   if(btest_dat) CheckMenuItem(main_menu,ID_MENU_TEST,MF_BYCOMMAND|MFS_CHECKED);
						   else {CheckMenuItem(main_menu,ID_MENU_TEST,MF_BYCOMMAND|MFS_UNCHECKED);SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Ready");}
						   for(i=0;i<9;i++)sensor[i]=0;}break;
		case ID_MENU_FITNESS:{	bpause=1;SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Пауза");
								DialogBox(game_hInstance,MAKEINTRESOURCE(IDD_FITNESS_FUNCTION),game_hwnd,PopulFitProc);
								bpause=0;SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Ready");
							 }break;
		case ID_MENU_FITNESS_FUZZY:{bpause=1;SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Пауза");
									FuzzyDialog(game_hwnd);
									bpause=0;SendMessage(hStatusWnd,SB_SETTEXT,0,(LONG)"Ready");}break;
		case ID_MENU_HELP:
			{
				char ProgramPath[256],DefaultPath[256];
				GetModuleFileName(game_hInstance,ProgramPath,255);
				ProgramPath[strlen(ProgramPath)-14]=0;
				sprintf(DefaultPath,"%s%s",ProgramPath,"ROBOT.HLP");
				WinHelp( game_hwnd, DefaultPath,HELP_FINDER,0);
			}break;
		case ID_APP_REFRESH:{Init_ConstDC();}break;
		case ID_VIEW_TRAJECTORY:{
								if (bViewTraect==0) {bViewTraect=1;CheckMenuItem(main_menu,ID_VIEW_TRAJECTORY,MF_BYCOMMAND|MFS_CHECKED);}
								else				{bViewTraect=0;CheckMenuItem(main_menu,ID_VIEW_TRAJECTORY,MF_BYCOMMAND|MFS_UNCHECKED); Init_ConstDC();}
			}break;
		case ID_VIEW_DAT:{
								if (bViewDat==0){bViewDat=1;CheckMenuItem(main_menu,ID_VIEW_DAT,MF_BYCOMMAND|MFS_CHECKED);}
								else			{bViewDat=0;CheckMenuItem(main_menu,ID_VIEW_DAT,MF_BYCOMMAND|MFS_UNCHECKED);}}break;
		case ID_OBSTACLE_OFF:{obstacle=0;
							 GameFitnessParam.T=0;GameFuzzyFitParam.Obstacle=0;
							 CheckMenuItem(main_menu,ID_OBSTACLE_OFF,MF_BYCOMMAND|MFS_CHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON1,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON2,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON3,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON4,MF_BYCOMMAND|MFS_UNCHECKED);
							 Put_Obstacle();}break;
		case ID_OBSTACLE_ON1:{obstacle=1;
							 GameFitnessParam.T=1;GameFuzzyFitParam.Obstacle=1;
							 CheckMenuItem(main_menu,ID_OBSTACLE_OFF,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON1,MF_BYCOMMAND|MFS_CHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON2,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON3,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON4,MF_BYCOMMAND|MFS_UNCHECKED);
							 Put_Obstacle();if (DetectObstacle(point_x,point_y)) bpoint_change=1;
//							 int X=robot_x,Y=robot_y;
//							 if (btraining) GetGeneticCoord(&X, &Y);
							 if (DetectObstacle(robot_x,robot_y)) random_robot();}break;
		case ID_OBSTACLE_ON2:{obstacle=2;
							 GameFitnessParam.T=1;GameFuzzyFitParam.Obstacle=1;
							 CheckMenuItem(main_menu,ID_OBSTACLE_OFF,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON1,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON2,MF_BYCOMMAND|MFS_CHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON3,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON4,MF_BYCOMMAND|MFS_UNCHECKED);
							 Put_Obstacle();if (DetectObstacle(point_x,point_y)) bpoint_change=1;
							// int X=robot_x,Y=robot_y;
							// if (btraining) GetGeneticCoord(&X, &Y);
							 //if ((DetectObstacle(X,Y))||(DetectObstacle(robot_x,robot_y))) random_robot();}break;
							 if (DetectObstacle(robot_x,robot_y)) random_robot();}break;
		case ID_OBSTACLE_ON3:{obstacle=3;
							 GameFitnessParam.T=1;GameFuzzyFitParam.Obstacle=1;
							 CheckMenuItem(main_menu,ID_OBSTACLE_OFF,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON1,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON2,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON3,MF_BYCOMMAND|MFS_CHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON4,MF_BYCOMMAND|MFS_UNCHECKED);
							 Put_Obstacle();if (DetectObstacle(point_x,point_y)) bpoint_change=1;
							 //int X=robot_x,Y=robot_y;
							 //if (btraining) GetGeneticCoord(&X, &Y);
							 //if ((DetectObstacle(X,Y))||(DetectObstacle(robot_x,robot_y))) random_robot();}break;
							 if (DetectObstacle(robot_x,robot_y)) random_robot();}break;
		case ID_OBSTACLE_ON4:{obstacle=4;
							 GameFitnessParam.T=1;GameFuzzyFitParam.Obstacle=1;
							 CheckMenuItem(main_menu,ID_OBSTACLE_OFF,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON1,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON2,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON3,MF_BYCOMMAND|MFS_UNCHECKED);
							 CheckMenuItem(main_menu,ID_OBSTACLE_ON4,MF_BYCOMMAND|MFS_CHECKED);
							 Put_Obstacle();if (DetectObstacle(point_x,point_y)) bpoint_change=1;
							 //int X=robot_x,Y=robot_y;
							 //if (btraining) GetGeneticCoord(&X, &Y);
							 //if ((DetectObstacle(X,Y))||(DetectObstacle(robot_x,robot_y))) random_robot();}break;
							 if (DetectObstacle(robot_x,robot_y)) random_robot();}break;
		//case ID_VIEW_DAT:{}break;
		default:break;
	}
}


////////////Функции обработки диалогов
BOOL CALLBACK PopulAboutProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
switch(msg)
{
case WM_INITDIALOG: {SetFocus(GetDlgItem(hDlg,IDOK));}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDCANCEL:{EndDialog(hDlg,0);}break;
	case IDOK:{EndDialog(hDlg,0);}break;
	default:break;
	}
default:break;
}
return 0;
}


//////////////////////////
inline int OR(int s[])
{
int i;
for (i=0;i<8;i++)
	if (s[i]==1) return 1;
return 0;
}

inline sign(double &x)
{
if (x<0) return (-1);
else return 1;
}

void rape_dat()
{
double ddx=point_x-robot_x;
double ddy=-(point_y-robot_y);
double delta;
static char Buffer[100];

Rotate(ddx,ddy);

delta=atan(ddx/fabs(ddy));
if (ddy<0) delta=sign(delta)*(M_PI-fabs(delta));

GameFitnessParam.Q=delta;
GameFuzzyFitParam.AngleError=delta;


sprintf(Buffer,"%s%i","Расс. угол: ",(int)(-delta*180/M_PI));
SendMessage(hStatusWnd,SB_SETTEXT,3,(LONG)Buffer);
sprintf(Buffer,"%s%i","Расс. расст.: ",(int)vector);
SendMessage(hStatusWnd,SB_SETTEXT,4,(LONG)Buffer);


//if (!OR(sensor))
if (bgame_start)
{
if (sensor[8]==0)
{
	if(fabs(delta*180/M_PI)<=5)
	{
		sensor[3]=1;
		sensor[6]=1;
	}
	else if (delta<0)
	{
		sensor[1]=1;
		sensor[2]=1;
		sensor[3]=1;
	}
	else if (delta>0)
	{
		sensor[0]=1;
		sensor[6]=1;
		sensor[7]=1;
	}
}
if ((sensor[3]==1)&&(sensor[8]==1)&&(delta>=0)) sensor[6]=1;
if ((sensor[6]==1)&&(sensor[8]==1)&&(delta<=0)) sensor[3]=1;
}
}


void generate_move()
{
int i,j;

for(j=0;j<4;j++)
{
	if (logElem[j]==2)LR[j]=1;
	else LR[j]=0;
	for(i=0;i<8;i++)
		switch (logElem[j])
		{
			case 0:break;
			case 1:if (CurrentChrom[j*8+i]&sensor[i]) LR[j]++;break;
			case 2:if (CurrentChrom[j*8+i]&sensor[i]) LR[j]&=CurrentChrom[j*8+i]&sensor[i];break;
		}
}

if (LR[0]==LR[1]) {LR[0]=0;LR[1]=0;}
else
if (LR[0]<=LR[1]) LR[0]=0;
else			  LR[1]=0;


if (LR[2]==LR[3]) {LR[2]=0;LR[3]=0;}
else
if (LR[2]<=LR[3]) LR[2]=0;
else			  LR[3]=0;


right_whell=0;
left_whell=0;
if(LR[0])left_whell=1;
if(LR[1])left_whell=-1;
if(LR[2])right_whell=1;
if(LR[3])right_whell=-1;

if(left_whell==0) left_whell=-right_whell;
if(right_whell==0) right_whell=-left_whell;
}
