#include "CheperaKPU.h"
#include "game.h"
#include "fuzzy.h"
#include "fitness.h"
#include "genetic.h"

TYP_GENETIC GeneticParam;

HWND genetic_hwnd,genetic_statusWnd;


///////////
int CurrentTime=0;
int CurrentIter=0;
//double geneticX,geneticY;
double geneticTX,geneticTY;
double geneticA,geneticTA;
double pointX,pointY;
double CurrentFitness=0;
int DialogPopulOpen=0;
int PointOK=0;
double dXk,dXn;
HWND DialogPopulWnd;
///////////


double AverageFitness; //средняя пригодность по популяции
double FitnessSum=0;//сумма всех пригодностей

double FitPlus;

//////////переменные для генетического алгоритма
int btrainingGA=0;//обучение включено или нет
int NChromos=0;//номер выбранной хромосомы
int generationN=0;

//хромосомы/////////
std::vector<TYP_CHROMSTR> chromos;//список хромосом
std::vector<TYP_CHROMSTR> chromosTMP;//список хромосом
std::vector<TYP_CHROMSTR> Bestchromos;//список лучших хромосом
std::vector<double> AverageFit;//список средних значений пригодности
std::vector<TYP_ITER_COORD> IterPoint;//Список точек повторений
TYP_ITER_COORD OneIterPoint;//одна точка
TYP_CHROMSTR onechrom;

std::vector<int> ParaCrossover;//список хромосом для скрещивания (по две)
int CurrentPara1,CurrentPara2;


LVITEM InsertListView;//переменая для сообщений от ListView
char numberCh[10];
char BufferGen[255];


////
int bfileopen=0;
OPENFILENAME ofn;
char szFile[256];
char szFileTitle[256];
char CustomFilter[256];
char szFilter[256]="Файлы популяций (*.gen)\0*.gen\0"
				   "Все файлы (*.*)\0*.*\0";
////

void NewPopul()
{
int i,j;
chromos.erase(chromos.begin(),chromos.end());

for (j=0;j<GeneticParam.PopulSize;j++)
{
	for (i=0;i<GeneticParam.ChromosLeng;i++)
	{
		if(rand()>(RAND_MAX/2.0))
			onechrom.Text[i]='0';
		else
			onechrom.Text[i]='1';
	}
	onechrom.Text[GeneticParam.ChromosLeng]=0;
	onechrom.LengthText=GeneticParam.ChromosLeng;
	onechrom.Fitness=0;
	chromos.push_back(onechrom);
}
NChromos=0;
NewWorkChrom(chromos[NChromos].Text,GeneticParam.ChromosLeng);
if (DialogPopulOpen)SendMessage(DialogPopulWnd,WM_INITDIALOG,0,0);

}

/*void SetGeneticCoord(int X, int Y)
{
	geneticX=X;geneticY=Y;
}

void GetGeneticCoord(int *X, int *Y)
{
	*X=geneticX;
	*Y=geneticY;
}*/

void ResetTraining()
{
	NChromos=0;
	CurrentTime=0;
	generationN=0;
}

void SetValuation(int valuation)
{
	GeneticParam.Teaching=valuation;
}

void InitGenetic(HWND hwnd, HWND StatusWnd)
{
	genetic_hwnd=hwnd;
	genetic_statusWnd=StatusWnd;
	//параметры генетического алгоритма по умолчанию
	ResetGA();
	GeneticParam.ChromosLeng=32;
	NewPopul();
	SetStatusMessage();
	InsertListView.mask=LVIF_TEXT;
	ofn.lStructSize=sizeof(OPENFILENAME);
	ofn.hwndOwner=genetic_hwnd;
	ofn.nFilterIndex=1;
	ofn.lpstrFile=szFile;
	ofn.nMaxFile=sizeof(szFile);
	ofn.lpstrFileTitle=szFileTitle;
	ofn.nMaxFileTitle=sizeof(szFileTitle);
	ofn.lpstrCustomFilter=CustomFilter;
	ofn.nMaxCustFilter=sizeof(CustomFilter);
	ofn.lpstrFilter=szFilter;
	ofn.lpstrDefExt="gen";
}


void SetStatusMessage()
{
	sprintf(BufferGen,"%s%i","№ хромосомы: ",NChromos);
	SendMessage(genetic_statusWnd,SB_SETTEXT,1,(LONG)BufferGen);

	if(btrainingGA)
	{
		sprintf(BufferGen,"%s%i","Номер поколения: ",generationN);
		SendMessage(genetic_statusWnd,SB_SETTEXT,2,(LONG)BufferGen);
	}
	else
	{
		sprintf(BufferGen,"%s","Обучение отключено");
		SendMessage(genetic_statusWnd,SB_SETTEXT,2,(LONG)BufferGen);
	}
}

void SetPointOK()
{
	PointOK=1;
}

int GetTrainParam()
{
	if ((NChromos==0)&&(CurrentTime==0))return 0;
	return 1;
}

void RunGenetic(int fit)
{
	if ((NChromos==0)&&(CurrentTime==0)&&(CurrentIter==0))
	{
		if (generationN==0)
		{
			AverageFit.erase(AverageFit.begin(),AverageFit.end());
			Bestchromos.erase(Bestchromos.begin(),Bestchromos.end());
		}

		if ((generationN==0)||(GeneticParam.Random==1))
		{
			IterPoint.erase(IterPoint.begin(),IterPoint.end());
			if (GeneticParam.Random==0)
			{
				GetCoordGame(&OneIterPoint.xr,&OneIterPoint.yr,&OneIterPoint.ar);
				GetPointCoord(&OneIterPoint.xp,&OneIterPoint.yp);
				IterPoint.push_back(OneIterPoint);
			}
			else
			{
				GetRandomCoordGame(&OneIterPoint.xr,&OneIterPoint.yr,&OneIterPoint.ar);
				GetRandomPointCoord(&OneIterPoint.xp,&OneIterPoint.yp);
				IterPoint.push_back(OneIterPoint);
			}

			for (int i=1;i<GeneticParam.Iterat;i++)
			{
				GetRandomCoordGame(&OneIterPoint.xr,&OneIterPoint.yr,&OneIterPoint.ar);
				GetRandomPointCoord(&OneIterPoint.xp,&OneIterPoint.yp);
				IterPoint.push_back(OneIterPoint);
			}

		//GetCoordGame(&geneticX,&geneticY,&geneticA);
		//GetPointCoord(&pointX,&pointY);
		}
		CurrentIter=0;

	}

	if (CurrentTime==0)
	{
		NewWorkChrom(chromos[NChromos].Text,GeneticParam.ChromosLeng);//записать новую хромосому в СУ

		SetCoordGame(IterPoint[CurrentIter].xr,IterPoint[CurrentIter].yr,IterPoint[CurrentIter].ar);
		SetPointCoord(IterPoint[CurrentIter].xp,IterPoint[CurrentIter].yp);

		SetStartVector(sqrt((IterPoint[CurrentIter].xr-IterPoint[CurrentIter].xp)*(IterPoint[CurrentIter].xr-IterPoint[CurrentIter].xp)+(IterPoint[CurrentIter].yr-IterPoint[0].yp)*(IterPoint[CurrentIter].yr-IterPoint[CurrentIter].yp)));

		if (CurrentIter==0) chromos[NChromos].Fitness=0;//обнулить пригодность у текущей хромосомы
		FitPlus=0;
		CurrentFitness=0;
		SetStatusMessage();//обновить строку состояния
		PointOK=0;
		CurrentTime++;//увеличить счетчик времени
	}
	else
	{

	CurrentTime++;//увеличить счетчик времени
	//добавить значение пригодности к текущему значению по выбранной функции пригодности
	if (fit==1) FitPlus=Fuzzy();
	else FitPlus=fitness();

	//if (CurrentTime!=0)chromos[NChromos].Fitness+=FitPlus;
	if (CurrentTime!=0)CurrentFitness+=FitPlus;

	if ((CurrentTime>GeneticParam.Time)||(PointOK))
	{

		if(PointOK)
		{
			CurrentFitness+=FitPlus*(GeneticParam.Time-CurrentTime);
		}

		GetPointCoord(&pointX,&pointY);
		dXn=sqrt((IterPoint[CurrentIter].xr-pointX)*(IterPoint[CurrentIter].xr-pointX)+(IterPoint[CurrentIter].yr-pointY)*(IterPoint[CurrentIter].yr-pointY));
		GetCoordGame(&geneticTX,&geneticTY,&geneticTA);
		dXk=sqrt((geneticTX-pointX)*(geneticTX-pointX)+(geneticTY-pointY)*(geneticTY-pointY));
		if (fit==0)CurrentFitness/=1+(dXk*100/dXn);

		chromos[NChromos].Fitness+=CurrentFitness;

		CurrentIter++;
		if (CurrentIter>=GeneticParam.Iterat)
		{
			chromos[NChromos].Fitness/=GeneticParam.Iterat;
		}

		CurrentTime=0;//обнулить время
		if (CurrentIter>=GeneticParam.Iterat)
		{
			NChromos++;//увеличить номер хромосомы
			CurrentIter=0;
		

		if ((GeneticParam.Teaching==0)&&(NChromos>=GeneticParam.PopulSize))generationN=GeneticParam.PopulStop;

		if (GeneticParam.Teaching==1)
		if (NChromos>=GeneticParam.PopulSize)
		{
			NChromos=0;
			generationN++;//увеличить счетчик поколений
			generate_point();
			if (generationN<GeneticParam.PopulStop) GeneticAlg();//выполнение генетического алгоритма
		}

		/*if (NChromos!=0) SetCoordGame(geneticX,geneticY,geneticA);//если хромосома не нулевая, то восстановить координаты робота
		else SetCoordGame(pointX,pointY,geneticTA);*/
		if (DialogPopulOpen)SendMessage(DialogPopulWnd,WM_INITDIALOG,0,0);
		}
	}
	}

	//достигнут критерий останова
	if (generationN>=GeneticParam.PopulStop)
	{
		SendMessage(genetic_hwnd,WM_COMMAND,ID_MENU_STOP,0);
		//btrainingGA=0;RefreshTraining(btrainingGA);
		/*if (DialogPopulOpen)SendMessage(DialogPopulWnd,WM_COMMAND,IDC_BUTTON_SELECT,0);
		else 
		{
			HMENU gen_menu=GetMenu(genetic_hwnd);
			btrainingGA=0;
			EnableMenuItem(gen_menu,ID_MENU_FITNESS,MF_ENABLED);
			EnableMenuItem(gen_menu,ID_MENU_FITNESS_FUZZY,MF_ENABLED);
			EnableMenuItem(gen_menu,ID_MENU_GA,MF_ENABLED);
			EnableMenuItem(gen_menu,ID_MENU_NEW,MF_ENABLED);
			EnableMenuItem(gen_menu,ID_MENU_OPEN,MF_ENABLED);
			if (bfileopen)EnableMenuItem(gen_menu,ID_MENU_SAVE,MF_ENABLED);
			EnableMenuItem(gen_menu,ID_MENU_SAVE_AS,MF_ENABLED);
			RefreshTraining(btrainingGA);SendMessage(genetic_hwnd,WM_COMMAND,ID_VIEW_ROBOT,0);
		}*/
		NChromos=0;
		SortGen();
		SetCoordGame(IterPoint[CurrentIter].xr,IterPoint[CurrentIter].yr,IterPoint[CurrentIter].ar);
		if(GeneticParam.Teaching==1)MessageBox(NULL,"Критерий останова достигнут.","Конец обучения",MB_OK);
		else MessageBox(NULL,"Оценка популяции завершена","Завершение оценки",MB_OK);
	}
}

void SortGen()
{
int i,j;
//сортировка особей по убыванию пригодности
FitnessSum=0;
	for(i=0;i<GeneticParam.PopulSize-1;i++)
	{
		for(j=i+1;j<GeneticParam.PopulSize;j++)
		{
			if (chromos[i].Fitness<chromos[j].Fitness)
			{
				onechrom=chromos[i];chromos[i]=chromos[j];chromos[j]=onechrom;
			}
		}
		FitnessSum+=chromos[i].Fitness;//Сумма всех пригодностей
	}
	AverageFitness=FitnessSum/(GeneticParam.PopulSize);
	if (DialogPopulOpen)SendMessage(DialogPopulWnd,WM_INITDIALOG,0,0);
//конец сортировки
}

double random()
{
	return (double)rand()/(double)RAND_MAX;
}



/*void GeneticAlg()
{
 int mutation_probability,CrossoverPoint1, CrossoverPoint2, parentOne, parentTwo;
 int FitnessSum, Para;
 double FitnessTemp,roulette;
 int ForTo;
 TYP_CHROMSTR ChromosomeTemp;
// CString ChromosomeTemp, MutationBit;
 int i,j=0,bit,q;

std::vector<TYP_CHROMSTR> chromosTMP;//список хромосом
for(i=0;i<GeneticParam.PopulSize*2;i++) chromosTMP.push_back(chromos[i]);//создание списка

 FitnessSum=0;

    //элитный отбор
if((GeneticParam.Selection==1)||(GeneticParam.Selection==3))
{
	for(i=0;i<GeneticParam.PopulSize*2-1;i++)
	{
		for(j=i+1;j<GeneticParam.PopulSize*2;j++)
		{
			if (chromos[i].Fitness<chromos[j].Fitness)
			{
				onechrom=chromos[i];chromos[i]=chromos[j];chromos[j]=onechrom;
			}
		}
		FitnessSum+=chromos[i].Fitness;//Сумма всех пригодностей
	}
	AverageFitness=FitnessSum/(GeneticParam.PopulSize);

    //конец сортировки
//   a_BestFitness.Add(a_FitnessValue[0]);
	if(GeneticParam.Selection==3)//отбор с вытеснением
	{
		q=0;
		for (i=0; i<GeneticParam.PopulSize-1; i++)
		{
			do
			{
				for(bit=0; bit<GeneticParam.ChromosLeng; bit++)
				{ if(chromos[i].Text[bit]!=chromos[i+1].Text[bit]) break;}

				if(bit==GeneticParam.ChromosLeng)
				{
					q+=1;
					onechrom=chromos[i+1];
					for(j=i+2; j<GeneticParam.PopulSize; j++)
					{chromos[j-1]=chromos[j];}

					chromos[GeneticParam.PopulSize-1]=onechrom;
				}
			} while ((bit==GeneticParam.ChromosLeng)&&(q<=GeneticParam.PopulSize));
		}
	}
}

else //Пропорциональный отбор
{
	if (generationN==0) ForTo=GeneticParam.PopulSize;
	else ForTo=GeneticParam.PopulSize*2;

	for(int i=0; i<ForTo; i++)
	{
		if(chromos[i].Fitness<=0) {FitnessSum+=1;  chromos[i].Fitness=1;}
		else FitnessSum+=chromos[i].Fitness;//сумма прогодностей
	}

	for(j=0; j<ForTo; j++)
	{
		roulette = random();
		FitnessTemp = 0;
		for(int i=0; i<GeneticParam.PopulSize; i++)
		{
			FitnessTemp+=(chromos[i].Fitness)/FitnessSum; 
			if(FitnessTemp >= roulette) 
			{
				chromosTMP[j]=chromos[i];
				break;
			}
		}
	}
}
FitnessSum=0;
	for(j=0; j<GeneticParam.PopulSize; j++)
	{
		chromos[j]=chromosTMP[j];
		FitnessSum+=chromos[j].Fitness;
	}
	AverageFitness=FitnessSum/(GeneticParam.PopulSize);
if (DialogPopulOpen)SendMessage(DialogPopulWnd,WM_INITDIALOG,0,0);

///////////До этого момента можно все взять старое
if(GeneticParam.Teaching==1)
{ 
 //Crossover

for (i=0; i<GeneticParam.PopulSize; i++)                     // - селективный
if(chromos[i].Fitness < FitnessSum/GeneticParam.PopulSize) break;//приспособленность не меньше среднего значения по популяции

for(Para=0; Para<GeneticParam.CrossoverSize*2; Para+=2)
{ 
int sumbit,bestbit=0;
	if(GeneticParam.Parent==2) parentOne = rand()%(i+1);//Выбор 1-ого родителя если - селективный, то у 1ого родителя приспособленность не меньше среднего значения по популяции
	else parentOne = rand()%(GeneticParam.PopulSize);//во всех других 1ый родитель выбирается из всех особей

	if(GeneticParam.Parent<=2)                           //Выбор 2-ого родителя
	do                                        
	{
		parentTwo = rand()%(GeneticParam.PopulSize);
	} while(parentTwo == parentOne);
	else
	for (j=0;j<GeneticParam.PopulSize;j++)
	{
		if(j!=parentOne)
		{ 
			sumbit=0;
			for(bit=0;bit<GeneticParam.ChromosLeng;bit++)
			{
				if(GeneticParam.Parent==3) if(chromos[parentOne].Text[bit]==chromos[j].Text[bit]) sumbit++;
				if(GeneticParam.Parent==4) if(chromos[parentOne].Text[bit]!=chromos[j].Text[bit]) sumbit++;
			}
			if(sumbit>=bestbit) {parentTwo=j;bestbit=sumbit;}
		}
	}

	if (GeneticParam.CrossoverFixVer==2)roulette=0;//Вероятность скрещивания 100%
	else roulette=random();
	if (roulette<=GeneticParam.CrossoverVer)
	{
		if(GeneticParam.CrossoverFixVer==2)//Случайный выбор типа кроссовера 
			roulette=(double)(rand()%2);
		else {if(GeneticParam.CrossoverType==1) roulette=0; else roulette=1;};//1 -двухухточечный, 0 -одноточечный кроссовер
		if (roulette==1) CrossoverPoint2 = rand()%GeneticParam.ChromosLeng;
		else CrossoverPoint2 = GeneticParam.ChromosLeng;

		CrossoverPoint1 = rand()%GeneticParam.ChromosLeng;
		if (CrossoverPoint1 > CrossoverPoint2)
		{
		int CrossoverTemp = CrossoverPoint1;
			CrossoverPoint1 = CrossoverPoint2;
			CrossoverPoint2 = CrossoverTemp;
		}

		for (i=0;i<parentOne;i++)						chromos[GeneticParam.PopulSize+Para].Text[i]=chromos[parentOne].Text[i];	// 1-ый
		for (i=parentOne;i<parentTwo;i++)				chromos[GeneticParam.PopulSize+Para].Text[i]=chromos[parentTwo].Text[i];
		for (i=parentTwo;i<GeneticParam.ChromosLeng;i++)chromos[GeneticParam.PopulSize+Para].Text[i]=chromos[parentOne].Text[i]; // потомок

		//Запись потомков в начало 2-ой половины массива
		for (i=0;i<parentOne;i++)						chromos[GeneticParam.PopulSize+Para+1].Text[i]=chromos[parentTwo].Text[i];	// 2-ый
		for (i=parentOne;i<parentTwo;i++)				chromos[GeneticParam.PopulSize+Para+1].Text[i]=chromos[parentOne].Text[i];
		for (i=parentTwo;i<GeneticParam.ChromosLeng;i++)chromos[GeneticParam.PopulSize+Para+1].Text[i]=chromos[parentTwo].Text[i]; // потомок
	}
}


if (GeneticParam.CrossoverSize*2<GeneticParam.PopulSize)//если число родителей меньше размера популяции, то в новое поколение запишутся лучшие особи предыдущ. поколения.
	for(i=0; i<GeneticParam.PopulSize-GeneticParam.CrossoverSize*2; i++)
		chromos[GeneticParam.PopulSize+GeneticParam.CrossoverSize*2+i]=chromos[i];


for (i=GeneticParam.PopulSize; i<GeneticParam.PopulSize*2; i++) //////// Мутация с вероятностью m_MutationVer
for (j=0; j < GeneticParam.ChromosLeng; j++)                //
{	                                                       //
	mutation_probability = random();                  //
	if (mutation_probability<=GeneticParam.MutationVer)                 //
	{                                                      //
		if (chromos[i].Text[j]=='1')chromos[i].Text[j]='0';
		else chromos[i].Text[j]='1';                                                           //
	}                                                    //
}                                                      //

for (i=0; i<GeneticParam.PopulSize; i++)    //запись потомков в популяцию для оценки их пригодности 
{
	ChromosomeTemp = chromos[i];

	chromos[i] = chromos[GeneticParam.PopulSize+i];
	chromos[i].Fitness = 0;

	chromos[GeneticParam.PopulSize+i] = ChromosomeTemp;	
}

}
else 
for (i=0; i<GeneticParam.PopulSize; i++)
{
	chromos[GeneticParam.PopulSize+i]=chromos[i];
	chromos[i].Fitness=0;
}                             

}
*/



void GeneticAlg()
{
int i,j;
double FitnessTemp;
double roulette;
int q,bit;
int sumbit,bestbit;
TYP_CHROMSTR BestFit;
//double verlim, vermax;

chromosTMP.erase(chromosTMP.begin(),chromosTMP.end());
ParaCrossover.erase(ParaCrossover.begin(),ParaCrossover.end());


for(i=0;i<GeneticParam.PopulSize;i++) chromosTMP.push_back(chromos[i]);//создание списка

//метод селекции
	switch (GeneticParam.Selection)
	{
	//Пропорциональный
	case 1:
	{
	for(i=0; i<GeneticParam.PopulSize; i++)
	{
		if(chromos[i].Fitness<=0) {FitnessSum+=1;  chromos[i].Fitness=1;}
		else FitnessSum+=chromos[i].Fitness;//сумма прогодностей
	}

	for(j=0; j<GeneticParam.PopulSize; j++)
	{
    //if(generationN!=0) //если не начальная популяция, то происходит отбор - рулетка от 0 до 1
		roulette = random();
		FitnessTemp = 0;
		for(int i=0; i<GeneticParam.PopulSize; i++)
		{
			FitnessTemp+=(chromos[i].Fitness)/FitnessSum; 
			if(FitnessTemp >= roulette) 
			{
				chromosTMP[j]=chromos[i];
				break;
			}
		}
	}
	FitnessSum=0;
	for(j=0; j<GeneticParam.PopulSize; j++)
	{
		chromos[j]=chromosTMP[j];
		FitnessSum+=chromos[j].Fitness;
	}
	AverageFitness=FitnessSum/(GeneticParam.PopulSize);
	//Bestchromos
	}break;
	//Элитный
	case 2:
		{
			SortGen();
		}break;
	//Отбор вытеснением
	case 3:
		{
			SortGen();
			q=0;
			for (i=0; i<GeneticParam.PopulSize-1; i++)
			{
				do
				{
					for(bit=0; bit<GeneticParam.ChromosLeng; bit++)
					{ if(chromos[i].Text[bit]!=chromos[i+1].Text[bit]) break;}
					

					if(bit==GeneticParam.ChromosLeng)
					{
						q+=1;
						onechrom=chromos[i+1];
						for(j=i+2; j<GeneticParam.PopulSize; j++)
						{chromos[j-1]=chromos[j];}
							
						chromos[GeneticParam.PopulSize-1]=onechrom;
					}
				} while ((bit==GeneticParam.ChromosLeng)&&(q<=GeneticParam.PopulSize));
			}
		}break;
	default:break;
	}

//сохранение популяции в другой массив, чтобы потом их скрещивать и т.д.
	BestFit.Fitness=0;
	for(j=0; j<GeneticParam.PopulSize; j++)
	{
		chromosTMP[j]=chromos[j];
		if (chromos[j].Fitness>BestFit.Fitness)BestFit=chromos[j];
	}
	chromos.erase(chromos.begin(),chromos.end());

	AverageFit.push_back(AverageFitness);
	Bestchromos.push_back(BestFit);


//выбор родительских пар
	int KolCros;

	//ParaCrossover.erase(ParaCrossover.begin(),ParaCrossover.end());

	switch(GeneticParam.Parent)
	{
	//панмиксия
	case 1:
		{
			if (GeneticParam.CrossoverFixVer==1)
			{
			KolCros=GeneticParam.CrossoverSize;
			for(i=0;i<KolCros;i++)
			{
				CurrentPara1=random()*GeneticParam.PopulSize;
				ParaCrossover.push_back(CurrentPara1);
				do		
				{
					CurrentPara2=random()*GeneticParam.PopulSize;
				}
				while(CurrentPara1==CurrentPara2);
				ParaCrossover.push_back(CurrentPara2);
			}
			}
			else
			{
				KolCros=0;
			for(i=0;i<GeneticParam.PopulSize/2;i++)
			{
				if (random()<=GeneticParam.CrossoverVer)
				{
					KolCros++;
					CurrentPara1=random()*GeneticParam.PopulSize;
					ParaCrossover.push_back(CurrentPara1);
					do		
					{
						CurrentPara2=random()*GeneticParam.PopulSize;
					}
					while(CurrentPara1==CurrentPara2);
					ParaCrossover.push_back(CurrentPara2);
				}
			}
			}
		}break;
	//селективный
	case 2:
		{
			if (GeneticParam.CrossoverFixVer==1)
			{
				KolCros=GeneticParam.CrossoverSize;
				for(i=0;i<KolCros;i++)
				{
					ParaCrossover.push_back(i);
					ParaCrossover.push_back(i+GeneticParam.PopulSize/2);
				}
			}
			else
			{
				KolCros=0;
				for(i=0;i<GeneticParam.PopulSize/2;i++)
				if (random()<=GeneticParam.CrossoverVer)
				{
					KolCros++;
					ParaCrossover.push_back(i);
					ParaCrossover.push_back(i+GeneticParam.PopulSize/2);
				}
			}
		}break;
	default:{
			KolCros=0;
			KolCros=GeneticParam.CrossoverSize;
			CurrentPara1=random()*GeneticParam.PopulSize;
			for (j=0;j<GeneticParam.PopulSize;j++)
			{
				bestbit=0;
				if (j!=CurrentPara1)
				{
					sumbit=0;
					if (GeneticParam.Parent==3)for(i=0;i<GeneticParam.ChromosLeng;i++)	if(chromos[CurrentPara1].Text[i]==chromos[j].Text[i]) sumbit++;
					if (GeneticParam.Parent==4)for(i=0;i<GeneticParam.ChromosLeng;i++)	if(chromos[CurrentPara1].Text[i]!=chromos[j].Text[i]) sumbit++;
				}
				if (sumbit>bestbit){CurrentPara2=j;bestbit=sumbit;}
				if (GeneticParam.CrossoverFixVer==1)
				{
					KolCros=GeneticParam.CrossoverSize;
					ParaCrossover.push_back(CurrentPara1);
					ParaCrossover.push_back(CurrentPara2);
				}
				else
				{
					if (random()<=GeneticParam.CrossoverVer)
					{
						KolCros++;
						ParaCrossover.push_back(CurrentPara1);
						ParaCrossover.push_back(CurrentPara2);
					}
				}
			}

		   }break;
	}

//кроссовер
	int PointCrossover1,PointCrossover2,PointCrossoverTemp;
	int sight;
	TYP_CHROMSTR Cr1,Cr2;
	for(i=0;i<KolCros*2;i+=2)
	{
		PointCrossover1=random()*GeneticParam.ChromosLeng;
		PointCrossover2=random()*GeneticParam.ChromosLeng;
		if (PointCrossover1>PointCrossover2){PointCrossoverTemp=PointCrossover1;PointCrossover1=PointCrossover2;PointCrossover2=PointCrossoverTemp;
		}
		Cr1=chromosTMP[ParaCrossover[i]];
		Cr2=chromosTMP[ParaCrossover[i+1]];
		Cr1.Fitness=0;
		Cr2.Fitness=0;
		for(j=0;j<PointCrossover1;j++)
		{
			sight=Cr1.Text[j];
			Cr1.Text[j]=Cr2.Text[j];
			Cr2.Text[j]=sight;
		}
		//двухточечный
		if (GeneticParam.CrossoverType==2)
		{
			for(j=PointCrossover2;j<GeneticParam.ChromosLeng;j++)
			{
				sight=Cr1.Text[j];
				Cr1.Text[j]=Cr2.Text[j];
				Cr2.Text[j]=sight;
			}
		}
		//создание новой популяции
		chromos.push_back(Cr1);
		chromos.push_back(Cr2);
	}
	//дополнение популяции до нужной численности из родителей
	for(i=0;i<GeneticParam.PopulSize-(KolCros*2);i++)
	{
		chromosTMP[i].Fitness=0;
		chromos.push_back(chromosTMP[i]);
	}
//мутация
	for(i=0;i<KolCros*2;i++)
	for(j=0;j<GeneticParam.ChromosLeng;j++)
	if (random()<=GeneticParam.MutationVer)
	{
		if (chromos[i].Text[j]=='1')chromos[i].Text[j]='0';
		else chromos[i].Text[j]='1';
	}

}


void ResetGA()
{
	//GeneticParam.ChromosLeng=32;
	GeneticParam.PopulSize=10;
	GeneticParam.PopulStop=80;
	GeneticParam.Selection=2;
	GeneticParam.CrossoverFixVer=1;
	GeneticParam.CrossoverSize=3;
	GeneticParam.CrossoverType=1;
	GeneticParam.CrossoverVer=0.9;
	GeneticParam.MutationVer=0.01;
	GeneticParam.Time=100;
	GeneticParam.Parent=1;
	GeneticParam.Iterat=1;
	GeneticParam.Random=0;
	GeneticParam.Teaching=1;
}

BOOL CALLBACK PopulGAProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
char Buffer[21];
switch(msg)
{
case WM_INITDIALOG:
	{
		SetFocus(GetDlgItem(hDlg,IDOK));
		//устанавливаем значения по умолчанию у переключателей
		if (GeneticParam.Selection==1)SendDlgItemMessage(hDlg,IDC_RADIO1,BM_CLICK,0,0);
		if (GeneticParam.Selection==2)SendDlgItemMessage(hDlg,IDC_RADIO2,BM_CLICK,0,0);
		if (GeneticParam.Selection==3)SendDlgItemMessage(hDlg,IDC_RADIO3,BM_CLICK,0,0);
		if (GeneticParam.CrossoverFixVer==1){SendDlgItemMessage(hDlg,IDC_RADIO4,BM_CLICK,0,0);EnableWindow(GetDlgItem(hDlg,IDC_EDIT_VERCROSS),SW_HIDE);}
		if (GeneticParam.CrossoverFixVer==2){SendDlgItemMessage(hDlg,IDC_RADIO5,BM_CLICK,0,0);EnableWindow(GetDlgItem(hDlg,IDC_EDIT_PARA),SW_HIDE);}
		if (GeneticParam.Parent==1)SendDlgItemMessage(hDlg,IDC_RADIO6,BM_CLICK,0,0);
		if (GeneticParam.Parent==2)SendDlgItemMessage(hDlg,IDC_RADIO7,BM_CLICK,0,0);
		if (GeneticParam.Parent==3)SendDlgItemMessage(hDlg,IDC_RADIO8,BM_CLICK,0,0);
		if (GeneticParam.Parent==4)SendDlgItemMessage(hDlg,IDC_RADIO9,BM_CLICK,0,0);
		if (GeneticParam.CrossoverType==1)SendDlgItemMessage(hDlg,IDC_RADIO10,BM_CLICK,0,0);
		if (GeneticParam.CrossoverType==2)SendDlgItemMessage(hDlg,IDC_RADIO11,BM_CLICK,0,0);
		if (GeneticParam.Random==1)SendDlgItemMessage(hDlg,IDC_CHECK1,BM_CLICK,0,0);
		
		//if (GeneticParam.Teaching==1)SendDlgItemMessage(hDlg,IDC_TEACHING,BM_CLICK,0,0);
		//заполняем поля
		sprintf(Buffer,"%i",GeneticParam.PopulSize);
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_POPULATION),Buffer);
		sprintf(Buffer,"%i",GeneticParam.ChromosLeng);
		SetWindowText(GetDlgItem(hDlg,IDC_CHROMLENGTH),Buffer);
		sprintf(Buffer,"%i",GeneticParam.PopulStop);
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_STOP),Buffer);
		sprintf(Buffer,"%i",GeneticParam.CrossoverSize);
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_PARA),Buffer);
		int i;
		sprintf(Buffer,"%3.6f",GeneticParam.CrossoverVer);
		i=strlen(Buffer)-1;
		while(Buffer[i]=='0'){Buffer[i]=0;i--;}
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_VERCROSS),Buffer);
		sprintf(Buffer,"%3.6f",GeneticParam.MutationVer);
		i=strlen(Buffer)-1;
		while(Buffer[i]=='0'){Buffer[i]=0;i--;}
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_VERMUTATION),Buffer);
		sprintf(Buffer,"%i",GeneticParam.Time);
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_TIME),Buffer);
		sprintf(Buffer,"%i",GeneticParam.Iterat);
		SetWindowText(GetDlgItem(hDlg,IDC_EDIT_ITERAT),Buffer);

	}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDC_RADIO4:{	EnableWindow(GetDlgItem(hDlg,IDC_EDIT_VERCROSS),SW_HIDE);
						EnableWindow(GetDlgItem(hDlg,IDC_EDIT_PARA),SW_SHOW);}break;
	case IDC_RADIO5:{	EnableWindow(GetDlgItem(hDlg,IDC_EDIT_PARA),SW_HIDE);
						EnableWindow(GetDlgItem(hDlg,IDC_EDIT_VERCROSS),SW_SHOW);}break;
	case IDOK:
		{
			int NPopul;
			if (SendDlgItemMessage(hDlg,IDC_RADIO1,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Selection=1;
			if (SendDlgItemMessage(hDlg,IDC_RADIO2,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Selection=2;
			if (SendDlgItemMessage(hDlg,IDC_RADIO3,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Selection=3;
			if (SendDlgItemMessage(hDlg,IDC_RADIO4,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.CrossoverFixVer=1;
			if (SendDlgItemMessage(hDlg,IDC_RADIO5,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.CrossoverFixVer=2;
			if (SendDlgItemMessage(hDlg,IDC_RADIO6,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Parent=1;
			if (SendDlgItemMessage(hDlg,IDC_RADIO7,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Parent=2;
			if (SendDlgItemMessage(hDlg,IDC_RADIO8,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Parent=3;
			if (SendDlgItemMessage(hDlg,IDC_RADIO9,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Parent=4;
			if (SendDlgItemMessage(hDlg,IDC_RADIO10,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.CrossoverType=1;
			if (SendDlgItemMessage(hDlg,IDC_RADIO11,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.CrossoverType=2;
			if (SendDlgItemMessage(hDlg,IDC_CHECK1,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Random=1;
			else GeneticParam.Random=0;
			//if (SendDlgItemMessage(hDlg,IDC_TEACHING,BM_GETCHECK,0,0)==BST_CHECKED)GeneticParam.Teaching=1;
			//else GeneticParam.Teaching=0;
			
			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_POPULATION),Buffer,20);
			NPopul=atoi(Buffer);

			if ((NPopul<2)||(NPopul>200)){MessageBox(NULL,"Неверное число\nДолжно быть: (2-200]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_POPULATION));SendDlgItemMessage(hDlg,IDC_EDIT_POPULATION,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}

			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_PARA),Buffer,20);
			GeneticParam.CrossoverSize=atoi(Buffer);
			if ((GeneticParam.CrossoverSize<=0)||(GeneticParam.CrossoverSize>NPopul/2.0)){MessageBox(NULL,"Неверное число\nДолжно быть: (0-размер популяции/2]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_PARA));SendDlgItemMessage(hDlg,IDC_EDIT_PARA,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}


			if (NPopul!=GeneticParam.PopulSize) 
			{
				if(MessageBox(NULL,"Изменение размеров популяции повлечет за собой\nпотерю данных о предыдущих хромосомах.\nПопуляция будет создана заново.\nВы уверены, что хотите создать новую случайную популяцию?","Внимание!",MB_YESNO|MB_ICONQUESTION)==IDYES)
				{
					GeneticParam.PopulSize=NPopul;
					NewPopul();
				}
			}

			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_STOP),Buffer,20);
			GeneticParam.PopulStop=atoi(Buffer);
			if ((GeneticParam.PopulStop<=0)||(GeneticParam.PopulStop>10000)){MessageBox(NULL,"Неверное число\nДолжно быть: (0-10000]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_STOP));SendDlgItemMessage(hDlg,IDC_EDIT_STOP,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}


			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_VERCROSS),Buffer,20);
			GeneticParam.CrossoverVer=atof(Buffer);
			if ((GeneticParam.CrossoverVer<0)||(GeneticParam.CrossoverVer>1)){MessageBox(NULL,"Неверное число\nДолжно быть: [0-1]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_VERCROSS));SendDlgItemMessage(hDlg,IDC_EDIT_VERCROSS,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}

			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_VERMUTATION),Buffer,20);
			GeneticParam.MutationVer=atof(Buffer);
			if ((GeneticParam.MutationVer<0)||(GeneticParam.MutationVer>1)){MessageBox(NULL,"Неверное число\nДолжно быть: [0-1]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_VERMUTATION));SendDlgItemMessage(hDlg,IDC_EDIT_VERMUTATION,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}

			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_TIME),Buffer,20);
			GeneticParam.Time=atoi(Buffer);
			if ((GeneticParam.Time<=0)||(GeneticParam.Time>20000)){MessageBox(NULL,"Неверное число\nДолжно быть: (0-20000]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_TIME));SendDlgItemMessage(hDlg,IDC_EDIT_TIME,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}

			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_ITERAT),Buffer,20);
			GeneticParam.Iterat=atoi(Buffer);
			if ((GeneticParam.Iterat<1)||(GeneticParam.Iterat>100)){MessageBox(NULL,"Неверное число\nДолжно быть: [1-100]","Ошибка",MB_OK);SetFocus(GetDlgItem(hDlg,IDC_EDIT_ITERAT));SendDlgItemMessage(hDlg,IDC_EDIT_ITERAT,EM_SETSEL ,(WPARAM)0,(LPARAM)(-1));break;}
		}//break не нужен!
	case IDCANCEL:{EndDialog(hDlg,0);}break;
	case ID_BUTTON_RESET:
		{
			GeneticParam.PopulSize=10;
			ResetGA();
			SendMessage(hDlg,WM_INITDIALOG,0,0); 
		}break;
	default:break;
	}
default:break;
}

return 0;
}


BOOL CALLBACK PopulDialogProc(HWND hDlg,UINT msg,WPARAM wparam,LPARAM lparam)
{
switch(msg)
{
case WM_INITDIALOG:
	{
		int i;
		if (!DialogPopulOpen)
		{
		SetFocus(GetDlgItem(hDlg,IDOK));
		if(btrainingGA==0)SetDlgItemText(hDlg,IDC_BUTTON_SELECT,"ОБУЧЕНИЕ ОТКЛЮЧЕНО");
		else SetDlgItemText(hDlg,IDC_BUTTON_SELECT,"ОБУЧЕНИЕ ВКЛЮЧЕНО");
		RefreshTraining(btrainingGA);
		LVCOLUMN InitListView;
		InitListView.mask=LVCF_FMT|LVCF_TEXT|LVCF_WIDTH;
		InitListView.fmt=LVCFMT_LEFT;

		InitListView.cx=210;
		InitListView.pszText="Генотип";
		SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_INSERTCOLUMN,1,(LPARAM)(&InitListView));

		InitListView.cx=60;
		InitListView.pszText="Фенотип";
		SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_INSERTCOLUMN,2,(LPARAM)(&InitListView));

		InitListView.cx=25;
		InitListView.pszText="№";
		SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_INSERTCOLUMN,2,(LPARAM)(&InitListView));
		}
		//SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_DELETEALLITEMS,0,0);

		for (i=0;i<GeneticParam.PopulSize;i++)
		{
			InsertListView.pszText=chromos[i].Text;
			InsertListView.cchTextMax=GeneticParam.ChromosLeng;
			//новая строка
			InsertListView.iItem=i;
			InsertListView.iSubItem=0;
			if (!DialogPopulOpen)SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_INSERTITEM,0,(LPARAM)(&InsertListView));
			else SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));

			//пригодность
			if (i==NChromos)sprintf(numberCh,"%s","Выбран");
			else sprintf(numberCh,"%f",chromos[i].Fitness);
			InsertListView.pszText=numberCh;
			InsertListView.cchTextMax=strlen(numberCh);
			InsertListView.iItem=i;
			InsertListView.iSubItem=1;
		
			SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));

			//номер
			sprintf(numberCh,"%i",i);
			InsertListView.pszText=numberCh;
			InsertListView.cchTextMax=strlen(numberCh);
			InsertListView.iItem=i;
			InsertListView.iSubItem=2;

			SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));
		}
		DialogPopulOpen=1;
		DialogPopulWnd=hDlg;
	}break;
case WM_NOTIFY:
	{
		if ((wparam==IDC_LIST_CHROMOSOME)&&(!btrainingGA))
		{
			LPNMLISTVIEW ListViewMessage;

			ListViewMessage=(LPNMLISTVIEW)lparam;

			if (ListViewMessage->hdr.code==NM_DBLCLK)
			{	
				sprintf(numberCh,"%f",chromos[NChromos].Fitness);
				InsertListView.pszText=numberCh;
				InsertListView.cchTextMax=strlen(InsertListView.pszText);
				InsertListView.iItem=NChromos;
				InsertListView.iSubItem=1;
				SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));
				NChromos=ListViewMessage->iItem;
				InsertListView.pszText="Выбран";
				InsertListView.cchTextMax=strlen(InsertListView.pszText);
				InsertListView.iItem=NChromos;
				InsertListView.iSubItem=1;
				SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));
				//SendDlgItemMessage(hDlg,IDC_EDIT_CHROMOS,WM_SETTEXT ,0,(LPARAM)(chromos[NChromos].Text));
				SetWindowText(GetDlgItem(hDlg,IDC_EDIT_CHROMOS),chromos[NChromos].Text);
				NewWorkChrom(chromos[NChromos].Text,GeneticParam.ChromosLeng);SetStatusMessage();
			}
		}
	}break;
case WM_COMMAND:
	switch (LOWORD(wparam))
	{
	case IDC_BUTTON_APPLY:
		{if (!btrainingGA)
		{
			int bflagOK,i;
			GetWindowText(GetDlgItem(hDlg,IDC_EDIT_CHROMOS),onechrom.Text,GeneticParam.ChromosLeng+1);
			onechrom.Fitness=0;
			onechrom.LengthText=GeneticParam.ChromosLeng;
			bflagOK=1;
			for(i=0;i<GeneticParam.ChromosLeng;i++)
				if (!((onechrom.Text[i]=='0')||(onechrom.Text[i]=='1'))) {bflagOK=0;break;}
			if (strlen(onechrom.Text)==GeneticParam.ChromosLeng)
			{
				if (bflagOK)
				{
					chromos[NChromos]=onechrom;
					InsertListView.pszText=chromos[NChromos].Text;
					InsertListView.cchTextMax=GeneticParam.ChromosLeng;
					InsertListView.iItem=NChromos;
					InsertListView.iSubItem=0;
					SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));
				}
				else MessageBox(NULL,"Хромосома содержит недопустимые символы","Не правильная хромосома",MB_OK);
			}
			else MessageBox(NULL,"Неверная длина хромосомы","Не правильная хромосома",MB_OK);
			NewWorkChrom(chromos[NChromos].Text,GeneticParam.ChromosLeng);
		}}break;
	case IDC_BUTTON_SELECT:
		{HMENU gen_menu=GetMenu(genetic_hwnd);
			if(btrainingGA==1)
		{btrainingGA=0;
				EnableMenuItem(gen_menu,ID_MENU_FITNESS,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_MENU_FITNESS_FUZZY,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_MENU_VALUATION,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_MENU_GA,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_MENU_NEW,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_MENU_OPEN,MF_ENABLED);

				EnableMenuItem(gen_menu,ID_OBSTACLE_OFF,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON1,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON2,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON3,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON4,MF_ENABLED);

				if (bfileopen)EnableMenuItem(gen_menu,ID_MENU_SAVE,MF_ENABLED);
				EnableMenuItem(gen_menu,ID_MENU_SAVE_AS,MF_ENABLED);
		RefreshTraining(btrainingGA);SetDlgItemText(hDlg,IDC_BUTTON_SELECT,"ОБУЧЕНИЕ ОТКЛЮЧЕНО");SendMessage(genetic_hwnd,WM_COMMAND,ID_VIEW_ROBOT,0);}
		 else{
			 if (CloseFuzzyDLG()==0)
			 {
				btrainingGA=1;

				sprintf(numberCh,"%f",chromos[NChromos].Fitness);
				InsertListView.pszText=numberCh;
				InsertListView.cchTextMax=strlen(InsertListView.pszText);
				InsertListView.iItem=NChromos;
				InsertListView.iSubItem=1;
				SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));

				NChromos=0;
				InsertListView.pszText="Выбран";
				InsertListView.cchTextMax=strlen(InsertListView.pszText);
				InsertListView.iItem=NChromos;
				InsertListView.iSubItem=1;
				SendDlgItemMessage(hDlg,IDC_LIST_CHROMOSOME,LVM_SETITEM,0,(LPARAM)(&InsertListView));

				CurrentTime=0;
				generationN=0;
				CurrentIter=0;
/////////////
				EnableMenuItem(gen_menu,ID_MENU_FITNESS,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_MENU_FITNESS_FUZZY,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_MENU_VALUATION,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_MENU_GA,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_MENU_NEW,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_MENU_OPEN,MF_GRAYED);

				EnableMenuItem(gen_menu,ID_OBSTACLE_OFF,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON1,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON2,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON3,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_OBSTACLE_ON4,MF_GRAYED);

				if (bfileopen)EnableMenuItem(gen_menu,ID_MENU_SAVE,MF_GRAYED);
				EnableMenuItem(gen_menu,ID_MENU_SAVE_AS,MF_GRAYED);
				

/////////////

				RefreshTraining(btrainingGA);SetDlgItemText(hDlg,IDC_BUTTON_SELECT,"ОБУЧЕНИЕ ВКЛЮЧЕНО");
			 }
			 else MessageBox(genetic_hwnd,"Закройте окно настройки нечеткой функции пригодности","Внимание!",MB_OK);
			}
			
		}break;
	case IDOK:NewWorkChrom(chromos[NChromos].Text,GeneticParam.ChromosLeng);SetStatusMessage();
	case IDCANCEL:{DialogPopulOpen=0;SetOpenPopulation();/*EndDialog(hDlg,0);*/DestroyWindow(hDlg);}break;
	default:break;
	}
default:break;
}

return 0;
}


void CheperaFileOpen()
{
ofn.Flags=OFN_PATHMUSTEXIST|OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOREADONLYRETURN;
ofn.lpstrTitle="Выбор имени открываемого файла";
szFileTitle[0]='\0';
szFile[0]='\0';
if (GetOpenFileName(&ofn))
{
	bfileopen=1;
	ReadGeneticFile(szFile);
	EnableMenuItem(GetMenu(genetic_hwnd),ID_MENU_SAVE,MF_ENABLED);
	//MessageBox(genetic_hwnd,szFile,"Выбранный файл",MB_OK);
}

}

void CheperaFileSaveAs(int readok)
{
if (!readok)
{
ofn.Flags=OFN_HIDEREADONLY|OFN_NOREADONLYRETURN|OFN_OVERWRITEPROMPT;
ofn.lpstrTitle="Выбор имени файла для сохранения";
szFileTitle[0]='\0';
szFile[0]='\0';
if (GetSaveFileName(&ofn))
{
	bfileopen=1;
	WriteGeneticFile(szFile);
	EnableMenuItem(GetMenu(genetic_hwnd),ID_MENU_SAVE,MF_ENABLED);
	//MessageBox(genetic_hwnd,szFile,"Выбранный файл",MB_OK);

}
}
else WriteGeneticFile(szFile);

}

int WriteGeneticFile(char * filename)
{
	char FileBuffer[3];
	HANDLE hFile;
	DWORD dwBytes;
	int k;
	if ((hFile=CreateFile( filename,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL))!=INVALID_HANDLE_VALUE)
	{	
		//параметры: количество и длина
		sprintf(FileBuffer,"%c%c",GeneticParam.PopulSize,GeneticParam.ChromosLeng);
		WriteFile(hFile,FileBuffer,2,&dwBytes,NULL);
		
		//сами хромосомы
		for(k=0;k<GeneticParam.PopulSize;k++)
		{
			WriteFile(hFile,chromos[k].Text,GeneticParam.ChromosLeng,&dwBytes,NULL);
			sprintf(FileBuffer,"%c",' ');
			WriteFile(hFile,FileBuffer,1,&dwBytes,NULL);
		}

		CloseHandle(hFile);
		return 1;
	}
	return 0;
}

int ReadGeneticFile(char * filename)
{
	char FileBuffer[3];
	HANDLE hFile;
	DWORD dwBytes;
	int k;
	if ((hFile=CreateFile( filename,GENERIC_READ,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL))!=INVALID_HANDLE_VALUE)
	{
		//стираем предыдущие хромосомы
		chromos.erase(chromos.begin(),chromos.end());
		//читаем из файла количество и длину хромосом
		ReadFile(hFile,FileBuffer,2,&dwBytes,NULL);
		GeneticParam.PopulSize=FileBuffer[0];
		GeneticParam.ChromosLeng=FileBuffer[1];
		for(k=0;k<GeneticParam.PopulSize;k++)
		{
			ReadFile(hFile,onechrom.Text,GeneticParam.ChromosLeng,&dwBytes,NULL);
			ReadFile(hFile,FileBuffer,1,&dwBytes,NULL);
			onechrom.LengthText=GeneticParam.ChromosLeng;
			onechrom.Fitness=0;
			chromos.push_back(onechrom);
		}
	/*int i;
		for(k=GeneticParam.PopulSize;k<GeneticParam.PopulSize*2;k++)
		{
			for (i=0;i<GeneticParam.ChromosLeng;i++)
			{
				if(rand()>(RAND_MAX/2.0))
					onechrom.Text[i]='0';
				else
					onechrom.Text[i]='1';
			}
			onechrom.Text[GeneticParam.ChromosLeng]=0;
			onechrom.LengthText=GeneticParam.ChromosLeng;
			onechrom.Fitness=0;
			chromos.push_back(onechrom);
		}*/
		
		CloseHandle(hFile);
		NChromos=0;
		NewWorkChrom(chromos[NChromos].Text,GeneticParam.ChromosLeng);
		SetStatusMessage();
		if (DialogPopulOpen)SendMessage(DialogPopulWnd,WM_INITDIALOG,0,0);
		return 1;
	}
	return 0;
}



void DrawGraphWindow(HDC hMemDC)
{
HBRUSH  game_hbrush;
HPEN	game_hPen;
double MAX_Y, Current_Y;
int i;
char Buffer[100];
	game_hbrush = CreateSolidBrush(RGB(230,230,230));//создаем кисть
	 SelectObject(hMemDC, game_hbrush);//применяем кисть к поверхности
	PatBlt(hMemDC, 0, 0, field_x, field_y+1,PATCOPY);//рисуем прямоугольник выбранной кистью

	game_hPen=CreatePen(PS_SOLID,1,RGB(0,0,0));//создаем перо
	 SelectObject(hMemDC,game_hPen);

	//определение максимального значения пригодности
	MAX_Y=0;
	for(i=0;i<generationN;i++)
	if(Bestchromos[i].Fitness>MAX_Y)MAX_Y=Bestchromos[i].Fitness;
	///
	//оси
	MoveToEx(hMemDC,40,field_y-20,NULL);
	LineTo(hMemDC,field_x,field_y-20);

	MoveToEx(hMemDC,40,field_y-20,NULL);
	LineTo(hMemDC,40,0);

	//подписи к осям
	sprintf(Buffer,"%i",0);
	TextOut(hMemDC,40,field_y-20,Buffer,strlen(Buffer));
	for(i=0;i<generationN;i++)
	{
		if (generationN!=0)
		{
			if (generationN<=10)
			{
				sprintf(Buffer,"%i",i+1);
				TextOut(hMemDC,40+((double)(i+1)/(double)(generationN))*(field_x-40),field_y-20,Buffer,strlen(Buffer));
			}
			else if(generationN<=100)
			{ 
				if ((i+1)%10==0)
				{
					sprintf(Buffer,"%i",i+1);
					TextOut(hMemDC,40+((double)(i+1)/(double)(generationN))*(field_x-40),field_y-20,Buffer,strlen(Buffer));
				}
			}
			else
			{ 
				if ((i+1)%50==0)
				{
					sprintf(Buffer,"%i",i+1);
					TextOut(hMemDC,40+((double)(i+1)/(double)(generationN))*(field_x-40),field_y-20,Buffer,strlen(Buffer));
				}
			}
		}

	}
	sprintf(Buffer,"%5.0f",MAX_Y);
	TextOut(hMemDC,0,0,Buffer,strlen(Buffer));
	//

	DeleteObject( game_hPen );
	game_hPen=CreatePen(PS_SOLID,1,RGB(255,0,0));//создаем перо
	 SelectObject(hMemDC,game_hPen);

	//Вывод графика лучших особей
	Current_Y=0;
	if ((generationN!=0)&&(MAX_Y!=0)) MoveToEx(hMemDC,40,(field_y-20)-(Bestchromos[0].Fitness/MAX_Y)*(field_y-20),NULL);
	for(i=0;i<generationN;i++)
	{
		if ((generationN!=0)&&(MAX_Y!=0))
		{
			if (Bestchromos[i].Fitness>Current_Y)Current_Y=Bestchromos[i].Fitness;
			LineTo(hMemDC,40+((double)(i+1)/(double)(generationN))*(field_x-40),(field_y-20)-(Current_Y/MAX_Y)*(field_y-20));
		}
	}

	DeleteObject( game_hPen );
	game_hPen=CreatePen(PS_SOLID,1,RGB(0,255,0));//создаем перо
	 SelectObject(hMemDC,game_hPen);

	//Вывод графика средних значений пригодности
	Current_Y=0;
	if ((generationN!=0)&&(MAX_Y!=0)) MoveToEx(hMemDC,40,(field_y-20)-(AverageFit[0]/MAX_Y)*(field_y-20),NULL);
	for(i=0;i<generationN;i++)
	{
		if ((generationN!=0)&&(MAX_Y!=0))
		{
			if (AverageFit[i]>Current_Y)Current_Y=AverageFit[i];
			LineTo(hMemDC,40+((double)(i+1)/(double)generationN)*(field_x-40),(field_y-20)-(Current_Y/MAX_Y)*(field_y-20));
		}
	}

	DeleteObject( game_hbrush );
	DeleteObject( game_hPen );
	COLORREF OldTextColor;
	OldTextColor=SetTextColor(hMemDC,RGB(255,0,0));
	sprintf(Buffer,"Красный график - пригодность лучшей особи в поколении");
	TextOut(hMemDC,50,field_y-70,Buffer,strlen(Buffer));
	SetTextColor(hMemDC,RGB(0,255,0));
	sprintf(Buffer,"Зеленай график - среднее значение пригодности в поколении");
	TextOut(hMemDC,50,field_y-50,Buffer,strlen(Buffer));
	SetTextColor(hMemDC,OldTextColor);
}
