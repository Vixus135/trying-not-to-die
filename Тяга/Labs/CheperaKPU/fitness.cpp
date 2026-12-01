#include "CheperaKPU.h"
#include "fitness.h"
#include "game.h"
#include "parser\parser.h"


	TParser parser;
	char expr[255];
	double x[10];

char DefaultFitPath[256];
char CurFunc[256];


HWND fitness_wnd;
HINSTANCE fitness_hInstance;
TYP_FITNESS_PARAM FitnessParam;

///функции работы с файлами
int ReadFitnessFile(HWND hDlg)
{
	FILE *stream;
	int KolStr,StrLeng;
	char FileBuffer[256];

	KolStr=0;
	if(!(stream=fopen(DefaultFitPath,"r"))) return 0;

	while(fgets(FileBuffer,255,stream))
	{
		KolStr++;
		StrLeng=strlen(FileBuffer);
		if (StrLeng>0)
		{
			FileBuffer[StrLeng-1]=0;
			if (hDlg!=NULL)SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_ADDSTRING,0,(LPARAM)FileBuffer);
			else if (KolStr==1)sprintf(CurFunc,"%s",FileBuffer);
		}
	}
	fclose(stream);
	return 1;
}


int WriteFitnessFile(HWND hDlg)
{
	FILE *stream;
	int k;
	int KolStr,StrLeng;
	char FileBuffer[256];

	if(!(stream=fopen(DefaultFitPath,"w"))) return 0;

	KolStr=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCOUNT,0,0);
	for (k=0;k<KolStr;k++)
	{
		StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,k,(LPARAM)FileBuffer);
		FileBuffer[StrLeng]=0;
		fputs(FileBuffer,stream);
		fputs("\n",stream);
	}
	fclose(stream);
	return 1;
}


double fitness()
{

	//parser.Compile(expr);
	parser.Evaluate();
	return parser.GetResult();
	//return ((1+abs(FitnessParam.D)/(1+fabs(FitnessParam.Q))+FitnessParam.D*FitnessParam.T)*(1+FitnessParam.V*FitnessParam.C*(1-FitnessParam.T)+abs(FitnessParam.V)*FitnessParam.S)*FitnessParam.A);
	//return 1;
}

void InitFitness(HWND hwnd,HINSTANCE Instance)
{
	fitness_wnd=hwnd;
	fitness_hInstance=Instance;


	//ОТКРЫТЬ И СЧИТАТЬ ФАЙЛ fitness.cfg
	char ProgramPath[256];

	GetModuleFileName(fitness_hInstance,ProgramPath,255);
	//проверка - в дебаге это все или нет. потом можно проверку убрать и оставить то, что после else
	/*if (ProgramPath[strlen(ProgramPath)-20]=='D')ProgramPath[strlen(ProgramPath)-20]=0;
	else
	if (ProgramPath[strlen(ProgramPath)-22]=='R')ProgramPath[strlen(ProgramPath)-22]=0;
	else*/ ProgramPath[strlen(ProgramPath)-14]=0;
	sprintf(DefaultFitPath,"%s%s",ProgramPath,"fitness.cfg");

	parser.SetX((double *)&x);
	x[0]=FitnessParam.A=1;
	x[1]=FitnessParam.C=1;
	x[2]=FitnessParam.D=1;
	x[3]=FitnessParam.Q=1;
	x[4]=FitnessParam.S=1;
	x[5]=FitnessParam.T=1;
	x[6]=FitnessParam.V=1;

	if (ReadFitnessFile(NULL))
	{
		if(!CheckStr(CurFunc))
		{
			sprintf(expr,"%s","1");
			parser.Compile(expr);
		}
	}
	else
	{
		sprintf(expr,"%s","1");
		parser.Compile(expr);
	}
}


void SetFitnesParam(TYP_FITNESS_PARAM Param)
{
	FitnessParam=Param;
	x[0]=FitnessParam.A;
	x[1]=FitnessParam.C;
	x[2]=FitnessParam.D;
	x[3]=FitnessParam.Q;
	x[4]=FitnessParam.S;
	x[5]=FitnessParam.T;
	x[6]=FitnessParam.V;
}

int CheckMath()
{
	try
	{
		// Evaluate expr.
		parser.Compile(expr);
		parser.Evaluate();
		parser.GetResult();
		//cout << parser.GetResult() << endl << endl;
	}
	catch(TError error)
	{
		// Print error.
		char buffer[50];
		sprintf(buffer,"%s",error.error);
		MessageBox(fitness_wnd,buffer,"Ошибка в функции",MB_OK);
		return 0;
		//cerr << error.error << " at position " << error.pos << endl << endl;
		//continue;
	}  
	return 1;
}



int CheckStr(char strokaIn[])
{
char stroka[255],strokaTemp[255];

char SymbolStroka[]={'A','C','D','Q','S','T','V'};
int i,StrLeng;

sprintf(stroka,strokaIn);
	
for(i=0;i<7;i++)
do
{
	StrLeng=strlen(stroka);
	if (strchr(stroka,SymbolStroka[i])!=NULL)
		sprintf(strokaTemp,"%s",strchr(stroka,SymbolStroka[i])+1);
	else break;
	if(strokaTemp!=NULL)
	{
		stroka[StrLeng-strlen(strokaTemp)-1]=0;
		sprintf(expr,"%s%s%i%s%s",stroka,"x[",i,"]",strokaTemp);
		sprintf(stroka,"%s",expr);
	}
}
while(strokaTemp!=NULL);
sprintf(expr,"%s",stroka);
if(!CheckMath()) return 0;
return 1;
}


BOOL CALLBACK PopulFitProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
switch(msg)
{
case WM_INITDIALOG: {
	SetFocus(GetDlgItem(hDlg,IDOK));
	char stroka[255];
	int StrLeng;
	if (ReadFitnessFile(hDlg))
	{
		StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,0,(LPARAM)stroka);
		stroka[StrLeng]=0;
		SendDlgItemMessage(hDlg,IDC_FIT_EDIT,WM_SETTEXT ,0,(LPARAM)stroka);
	}
	else
	{
		MessageBox(hDlg,"Не найден файл с функциями","Ошибка",MB_OK);
		sprintf(stroka,"%s","1");
		SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_ADDSTRING,0,(LPARAM)stroka);
		SendDlgItemMessage(hDlg,IDC_FIT_EDIT,WM_SETTEXT ,0,(LPARAM)stroka);
	}
					}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDC_FIT_LIST:
		{
			switch(HIWORD(wparam))
			{
				case LBN_ERRSPACE:MessageBox(hDlg,"Мало памяти","Ошибка",MB_OK);break;
				case LBN_DBLCLK:
					{
						int Ncount;
						Ncount=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCURSEL,0,0);
						if(Ncount!=LB_ERR)
						{
							char stroka[255];
							int StrLeng;
							StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,Ncount,(LPARAM)stroka);
							stroka[StrLeng]=0;
							SendDlgItemMessage(hDlg,IDC_FIT_EDIT,WM_SETTEXT ,0,(LPARAM)stroka);
						}
					}break;
				default: break;
			}
		}break;
	case IDC_BUTTON_UP:
		{
			int Ncount;
			Ncount=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCURSEL,0,0);
			if((Ncount!=LB_ERR)&&(Ncount>0))
			{
				char stroka1[255],stroka2[255];
				int StrLeng;
				StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,Ncount,(LPARAM)stroka1);
				stroka1[StrLeng]=0;
				StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,Ncount-1,(LPARAM)stroka2);
				stroka2[StrLeng]=0;
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_DELETESTRING,Ncount-1,0);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_DELETESTRING,Ncount-1,0);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_INSERTSTRING,Ncount-1,(LPARAM)stroka1);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_INSERTSTRING,Ncount,(LPARAM)stroka2);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_SETCURSEL,Ncount-1,0);
			}
		
		}break;
	case IDC_BUTTON_DOWN:
		{
			int Ncount,NcountMax;
			Ncount=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCURSEL,0,0);
			NcountMax=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCOUNT,0,0);
			if((Ncount!=LB_ERR)&&(Ncount<NcountMax-1))
			{
				char stroka1[255],stroka2[255];
				int StrLeng;
				StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,Ncount,(LPARAM)stroka1);
				stroka1[StrLeng]=0;
				StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETTEXT,Ncount+1,(LPARAM)stroka2);
				stroka2[StrLeng]=0;
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_DELETESTRING,Ncount,0);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_DELETESTRING,Ncount,0);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_INSERTSTRING,Ncount,(LPARAM)stroka2);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_INSERTSTRING,Ncount+1,(LPARAM)stroka1);
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_SETCURSEL,Ncount+1,0);
			}
		}break;
	case IDC_BUTTON_SAVE:
		{
			int StrLeng;
			char stroka[256];
			StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_EDIT,EM_GETLINE,0,(LPARAM)stroka);
			stroka[StrLeng]=0;
			if (!CheckStr(stroka)){SetFocus(GetDlgItem(hDlg,IDC_FIT_EDIT));break;}
			else
			{
				char stroka[255];
				int StrLeng;
				StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_EDIT,EM_GETLINE,0,(LPARAM)stroka);
				stroka[StrLeng]=0;
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_ADDSTRING,0,(LPARAM)stroka);
			}
		}break;

	case IDC_BUTTON_DELETE:
		{
			int StrN,NcountMax;
			NcountMax=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCOUNT,0,0);
			StrN=SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_GETCARETINDEX,0,0);
			if ((StrN>=0)&&(StrN!=LB_ERR)&&(StrN<NcountMax))
			{
				SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_DELETESTRING,(WPARAM)StrN,0);
				if (StrN<NcountMax-1) SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_SETCURSEL,StrN,0);
				else SendDlgItemMessage(hDlg,IDC_FIT_LIST,LB_SETCURSEL,StrN-1,0);
			}
		}break;
	case IDOK:{
		int StrLeng;
		char stroka[256];
		StrLeng=SendDlgItemMessage(hDlg,IDC_FIT_EDIT,EM_GETLINE,0,(LPARAM)stroka);
		stroka[StrLeng]=0;
		if (!CheckStr(stroka))
		{
			SetFocus(GetDlgItem(hDlg,IDC_FIT_EDIT));
			sprintf(expr,"%s","1");
			parser.Compile(expr);
			break;
		}
		WriteFitnessFile(hDlg);
		HMENU fit_menu=GetMenu(fitness_wnd);
		CheckMenuItem(fit_menu,ID_MENU_FITNESS,MF_BYCOMMAND|MFS_CHECKED);
		CheckMenuItem(fit_menu,ID_MENU_FITNESS_FUZZY,MF_BYCOMMAND|MFS_UNCHECKED);
		SetFitFunc(0);
			  }
	case IDCANCEL:{EndDialog(hDlg,0);}break;

	case IDC_FITNESS_HELP:{WinHelp( fitness_wnd, "ROBOT.HLP",HELP_FINDER,0);}break;
	default:break;
	}
default:break;
}

return 0;
}