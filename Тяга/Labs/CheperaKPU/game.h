#ifndef _GAME_H
#define _GAME_H

#include "genetic.h"
#define field_x (480)				  // Размер поля для робота
#define field_y (459)				  // Размер поля для робота
#define info_x (WINDOW_WIDTH-field_x) // Размер поля для правого окошка
#define info_x_center (field_x+ info_x/2)// Координата середины правого окна

void Init_Game(HWND hwnd, HINSTANCE hInstance,HWND hStatusWindow);
//Функции логики игры
void GameMain();
void DrawRobotWindow(); //Функция рисует поле для робота
void DrawRightWindow(); //Функция рисует правое окошко
void DrawRightWindowText();//Функция рисует правое окошко с текстовой информацией
void DrawPoint();		//Функция рисует точку назначения и анимирует ее
void DrawRobot();		//Функция рисует робота
void Init_ConstDC(); //функиця создает контексты устройств, перья, кисти и битмапы
void Destroy_Game();//функиця уничтожает контексты устройств, перья, кисти и битмапы
inline void Rotate(double &x, double &y); //функция осуществляет поворот точни относительно координат (0,0)
void generate_point(); //функция генерирует случайное положение целевой точки
void random_robot();//функция генерирует случайное положение робота
void main_logic();     //в функции осуществляется основная логика
void Move_OK();        //вызывается в случае, если робот доехал до целевой точки
void GetSensor(int pp);	   //функция опррашивает датчики
void nokeyb(int keyb); //разрешает/запрещает обработку клавиатуры
void Put_Obstacle();   //заполняет нужные данные для работы с препятствиями
BOOL DetectObstacle(double xx,double yy);// определяет наехал ли робот или целевая точка на препятствие
int trunc(double p);//округляет число
///Функции работы с сообщениями мыши
void OnLButtonDown(LPARAM lparam);
void OnRButtonDown(HWND hwnd,int speed);
///////Функции работы с сообщениями меню
void OnCommand(UINT menu_param);
// функции обработци сообщений диалогов
BOOL CALLBACK PopulAboutProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);

void RefreshTraining(int training);
void NewWorkChrom(char chromchar[],int N);

////////////////////
inline int OR(int s[]);
void rape_dat();
void generate_move();
void GetCoordGame(double *X,double *Y,double *A);
void SetCoordGame(double X,double Y,double A);

void GetRandomCoordGame(double *X,double *Y,double *A);
void GetRandomPointCoord(double *X, double *Y);


void GetPointCoord(double *X, double *Y);
void SetPointCoord(double X, double Y);

void SetFitFunc(int F);
void ViewFuzFunc();
void SetOpenPopulation();


struct TYP_XY
{
double x1;
double y1;
double x2;
double y2;
};

#endif
