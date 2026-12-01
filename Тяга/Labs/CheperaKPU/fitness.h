#ifndef _FITNESS_H
#define _FITNESS_H

struct TYP_FITNESS_PARAM
{
int S;
int C;
double Q;
int T;
int A;
int D;
int V;
};

void SetFitnesParam(TYP_FITNESS_PARAM Param);

double fitness();
void InitFitness(HWND hwnd,HINSTANCE Instance);
BOOL CALLBACK PopulFitProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam);

int CheckStr(char strokaIn[]);
int CheckMath();
int WriteFitnessFile(HWND hDlg);
int ReadFitnessFile(HWND hDlg);

#endif