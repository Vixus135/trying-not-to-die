#ifndef _GENETIC_H
#define _GENETIC_H

struct TYP_GENETIC
{
int PopulSize;//размер попул€ции
int ChromosLeng;//длина хромосомы
int PopulStop;//критерий останова(количество попул€ций)
int Selection;//метод селекции
int CrossoverFixVer;//тип кроссовера - фиксированное число брачных пар или веро€тностное число
int CrossoverSize;//количество брачных пар
int CrossoverType;//тип кроссовера
double CrossoverVer;//веро€тность кроссовера
double MutationVer; //веро€тность мутации
int Time;//врем€ жизни особи
int Parent; //метод выбора родительской пары
int Iterat;
int Random;
int Teaching;
};


struct TYP_CHROMSTR
{
	char Text[145];
	int LengthText;
	double Fitness;
};

struct TYP_ITER_COORD
{
	double xr,yr,ar;
	double xp,yp;
};


void InitGenetic(HWND hwnd, HWND StatusWnd);
void ResetGA();
void NewPopul();
void DrawGraphWindow(HDC hMemDC); //‘ункци€ рисует график
BOOL CALLBACK PopulGAProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
BOOL CALLBACK PopulDialogProc(HWND hwnd,UINT msg,WPARAM wparam,LPARAM lparam);


void CheperaFileOpen();
void CheperaFileSaveAs(int readok=0);
int WriteGeneticFile(char * filename);//функци€ записывает данные в файл
int ReadGeneticFile(char * filename);//функци€ читает из файла данные
void RunGenetic(int fit);
void GeneticAlg();
void SetStatusMessage();
void ResetTraining();
void SetValuation(int valuation);

//void SetGeneticCoord(int X, int Y);
//void GetGeneticCoord(int *X, int *Y);
int GetTrainParam();
void SortGen();

void SetPointOK();
#endif