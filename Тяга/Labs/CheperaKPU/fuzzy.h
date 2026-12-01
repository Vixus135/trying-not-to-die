#ifndef _FUZZY_H
#define _FUZZY_H

#define DXY 300
#define NAMELENG 50

double Fuzzy();

struct TYP_FUZZY_GRAPH
{
	WORD coord[DXY+1];
	char Name[NAMELENG+1];
	HBITMAP FuzzyBitmapIcon;
	WORD ButtonID;
	HWND ButtonWND;
};


struct TYP_LINESTR
{
	TYP_BUFFER Text;
	int LengthText;
};

struct TYP_FUZZY_FIT
{
	double Dat;
	double AngleError;
	double Rotate;
	double Obstacle;
	double Move;
	double VectorError;
};

void InitFuzzy(HWND hWnd,HINSTANCE hInstance);
void RefreshPictures(int i);
void FuzzyDialog(HWND hwnd);
void TranslateRegulation(int N);
LRESULT CALLBACK ButtonWindowProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
BOOL CALLBACK PopulFuzzyProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
BOOL CALLBACK PopulFuzzyGraph(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
BOOL CALLBACK EditFuncWnd(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
BOOL CALLBACK ReadFuncWnd(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
BOOL CALLBACK OutFuzzyGraph(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);
int WriteFuzzyFile(char * filename);//функция записывает данные в файл
int ReadFuzzyFile(char * filename);//функция читает из файла данные
void AddButton(WORD N);
void ShowOutWindow(int show);

int regulationOK(TYP_LINESTR regul); //определяет - правильное правило или нет
void SetFitnesFuzzyParam(TYP_FUZZY_FIT Param);
void SetStartVector(double newvector);
int CloseFuzzyDLG();

#endif