//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "Unit2.h"
#include "Unit3.h"
#include "Unit4.h"
#include "Unit5.h"
#include "Unit6.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

//#define Long 14                 //длина хромосомы
//#define Size 10                 //размер популяции
//#define Coll 30                 //количество популяций
#define Turn 3                  //размер турнира
//#define Chil 4                 //количество потомков, кратно 2

Graphics::TBitmap *bmp, *minbmp; //здесь будем хранить изображение графика
TColor ColorF, ColorS, ColorH;  //цветовая гамма
int F1=1;                         //флаг поиска "-1"-min, "1"-max
int F2=0;                         //флаг генерации начальной популяции "0"-случайная, "1"-равномерная
int F3=0;                         //флаг типа выбора родительских пар для скрещивания
int F4=0;                         //флаг типа кроссинговера
int F5=0;                         //флаг типа селекции

int Long;                       //длина хромосомы
int Size;                       //размер популяции
int Chil;                       //количество потомков
int PMut;                       //вероятность мутации
int Tim;                        //скорость

int TColl, p;
//double Summ, TSumm;              //суммарная пригодность
double Best, TBest;              //Лучшее значение
//int Turn;
double X, MinX, MaxX, Y, MinY, MaxY, D;
double dX, dY;
double hX, hY;                  //шаг сетки координат
double best[100];
double summ[100];
double bed;

Parser Par;

//наш "ген"
typedef struct
{
   int *H;
   double Y, X;
}Gen;

int *Shema, *SShema;            //схемы
int FS;                         //флаг использования схем 1-используются
int NFS;                        //поколение с которого фиксируем схемы
int NP;                         //сколько элементов смотрим

Gen *parent, *Child, Turnir[Turn], *All, parent1, parent2;

//нарисовать "ген"
void displey (Gen *G);

//определение расстояния
int dis (Gen *G1, Gen *G2);

//определение параметров "гена"
void function (Gen *G);

//сортировка
void sort (Gen *G, int N);

//мутация
void mut (Gen *G);

//кроссинговер
void cros (Gen *G1, Gen *G2);

void del ();

void ini ();

void copy (Gen *G1, Gen *G2);

void shem (Gen *G);

TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender)
{
   ColorF=clLime;
   ColorS=clGray;
   ColorH=clBlue;
   Long=10;
   Size=10;
   Chil=10;
   PMut=20;
   MinX=-10;
   MaxX=10;
   MinY=-10;
   MaxY=10;
   hX=1;
   hY=1;
   FS=0;
   NFS=4;
   NP=Size;
   bmp=new Graphics::TBitmap();
   bmp->Width=Image1->Width;
   bmp->Height=Image1->Height;
   minbmp=new Graphics::TBitmap();
   minbmp->Width=Image2->Width;
   minbmp->Height=Image2->Height;
   minbmp->Canvas->Draw(0,0,Image2->Picture->Bitmap);
   Label11->Caption="Нажмите \"искать\"";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button4Click(TObject *Sender)
{
   Timer1->Enabled=false;
   Label11->Caption="Остановлено";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button6Click(TObject *Sender)
{
   double tmp;
   char c[256];
   int j=0;
   for(int i=1; i<ComboBox1->Text.Length()+1; i++)
   {
      c[j++]=ComboBox1->Text[i];
      if(ComboBox1->Text[i]=='x')
      {
         c[j++]='(';
         c[j++]='0';
         c[j++]=')';
      }
   }
   c[j++]='\0';
   try
   {
      Par.Compile(c);
   }
   catch(TError error)
   {
      ShowMessage(AnsiString(error.error));
      return;
   }
   try
   {
      MinX=StrToFloat(Edit1->Text);
      MaxX=StrToFloat(Edit2->Text);
   }
   catch(...)
   {
      ShowMessage("Вы ошиблись при вводе значений диапазона");
      return;
   }
   if(MinX>=MaxX)
   {
      ShowMessage("Неверно задан диапазон");
      return;
   }
   if(RadioGroup1->ItemIndex==0)
      F1=1;
   else
      F1=-1;
   try
   {
      Tim=StrToFloat(Edit3->Text);
   }
   catch(...)
   {
      ShowMessage("Вы ошиблись при вводе значения скорости");
      return;
   }
   if(Tim<1)
   {
      ShowMessage("Скорость должна быть больше 0");
      return;
   }
   Timer1->Interval=Tim;

//---------------------------рисуем-график--------------------------------------
//чистим холст
   bmp->Canvas->Brush->Color=clWhite;
   bmp->Canvas->Brush->Style=bsSolid;
   bmp->Canvas->Pen->Color=clWhite;
   bmp->Canvas->Rectangle(Image1->ClientRect);
//
   dX=bmp->Width/(MaxX-MinX);
   dY=bmp->Height/(MaxY-MinY);
//рисуем сетку
   bmp->Canvas->Pen->Style=psSolid;
   bmp->Canvas->Pen->Width=1;
   bmp->Canvas->Pen->Color=ColorS;
   bmp->Canvas->TextOutA(-MinX*dX,MaxY*dY,"0");
   bmp->Canvas->TextOutA((hX-MinX)*dX,MaxY*dY,FloatToStr(hX));
   bmp->Canvas->TextOutA(-MinX*dX,(-hY+MaxY)*dY-7,FloatToStr(hY));
   for(X=0; X<MaxX; X+=hX)
   {
      tmp=(X-MinX)*dX;
      bmp->Canvas->MoveTo(tmp, 0);
      bmp->Canvas->LineTo(tmp, Image1->Height);
   }
   for(X=0; X>MinX; X-=hX)
   {
      tmp=(X-MinX)*dX;
      bmp->Canvas->MoveTo(tmp, 0);
      bmp->Canvas->LineTo(tmp, Image1->Height);
   }
   for(Y=0; Y<MaxY; Y+=hY)
   {
      tmp=(Y-MinY)*dY;
      bmp->Canvas->MoveTo(0, tmp);
      bmp->Canvas->LineTo(Image1->Width, tmp);
   }
   for(Y=0; Y>MinY; Y-=hY)
   {
      tmp=(Y-MinY)*dY;
      bmp->Canvas->MoveTo(0, tmp);
      bmp->Canvas->LineTo(Image1->Width, tmp);
   }
   bmp->Canvas->Pen->Style=psSolid;
   bmp->Canvas->Pen->Width=2;
   bmp->Canvas->Pen->Color=ColorS;
   bmp->Canvas->MoveTo(-MinX*dX,0);
   bmp->Canvas->LineTo(-MinX*dX,Image1->Height);
   bmp->Canvas->MoveTo(0,MaxY*dY);
   bmp->Canvas->LineTo(Image1->Width,MaxY*dY);
   //рисуем график
   bmp->Canvas->Pen->Style=psSolid;
   bmp->Canvas->Pen->Width=2;
   bmp->Canvas->Pen->Color=ColorF;
   X=MinX;
   try
   {
      bmp->Canvas->MoveTo(0,(-Par.Evaluate(X)+MaxY)*dY);
   }
   catch(...)
   {
      ShowMessage("Задан недопустимый диапазон X");
      return;
   }
   for(X=MinX; X<=MaxX; X+=(MaxX-MinX)/1000)
   {
      tmp=(X-MinX)*dX;
      try
      {
         bmp->Canvas->LineTo(tmp,(-Par.Evaluate(X)+MaxY)*dY);
      }
      catch(...)
      {
      ShowMessage("Задан недопустимый диапазон X");
      return;
      }
   }
   try
   {
      bmp->Canvas->LineTo((X-MinX)*dX,(-Par.Evaluate(X)+MaxY)*dY);
   }
   catch(...)
   {
      ShowMessage("Задан недопустимый диапазон X");
      return;
   }
   Image1->Canvas->Draw(0,0,bmp);
   for (int fu = 0; fu < ComboBox1->Items->Count; fu++)
      if (ComboBox1->Text == ComboBox1->Items->Strings[fu])
         goto a;
   ComboBox1->Items->Add(ComboBox1->Text);
   a:
//-----------------------------генетический-алгоритм----------------------------
   ini();
   Label6->Caption="X=";
   Label7->Caption="Y=";
   Label11->Caption="Идет поиск...";
   randomize();
   D=(MaxX-MinX)/pow(2,Long);
//генерация популяции
   switch(F2)
   {
      case 0: for(int i=0; i<Size; i++)
              {
                 for(j=0; j<Long; j++)
                    parent[i].H[j]=rand()%2;
                 function (parent+i);
              }
      break;
      case 1: tmp=pow(2,Long)/Size;
              for(int i=0; i<Size; i++)
              {
                 int t=tmp*i;
                 for(j=0; j<Long; j++)
                 {
                    parent[i].H[j]=t%2;
                    t=t/2;
                 }
                 function (parent+i);
              }
      break;
   }
   sort(parent,Size);
   p=0;
   TColl=0;
   Best=0;
   TBest=0;
   TBest=parent[0].Y;
   Form4->Memo1->Clear();

   //работаем со схемами
/*   int sh;
   for (int u = 0; u < Long; u++)
   {
      sh=0;
      for (int v = 0; v < Size; v++)
         sh+=parent[v].H[u];
      if ((sh%Size)==0)
         Shema[u]=parent[0].H[u];
      else
         Shema[u]=-1;
   }             */
/*   for (int u = 0; u < Long; u++)
   {
      if (SShema[u]==-1)
         SShema[u]=Shema[u];
      else
      {
         if ((SShema[u]!=Shema[u])&&(Shema[u]!=-1))
            SShema[u]=-1;
//         else
//            SShema[u]=Shema[u];
      }
   }      */

   displey (parent);
   Timer1->Enabled=true;
}

void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
   Best=TBest;
//цикл для достижения нужного количества потомков
   for (int j=0; j<Chil; j+=2)
   {
//выбор родительских пар
      int di, index1=0, index2=1;
      switch(F3)
      {
         case 0:
            for(int l=0; l<Turn; l++)
               copy (Turnir+l, parent+rand()%Size);
            sort(Turnir,Turn);
            copy (&parent1, Turnir);
            copy (&parent2, Turnir+1);
            break;
         case 1:
            index1=rand()%Size;
            do
            {
               index2=rand()%Size;
            }
            while(index1==index2);
            copy (&parent1, parent+index1);
            copy (&parent2, parent+index2);
            break;
         case 2:
            di=0;
            for (int t1=0; t1<Size-1; t1++)
            {
               for(int t2=t1+1; t2<Size; t2++)
               {
                  if(dis(parent+t1,parent+t2)>di)
                  {
                     di=dis(parent+t1,parent+t2);
                     index1=t1;
                     index2=t2;
                  }
               }
            }
            copy (&parent1, parent+index1);
            copy (&parent2, parent+index2);
            break;
         case 3:
            di=Long;
            for (int t1=0; t1<Size-1; t1++)
            {
               for(int t2=t1+1; t2<Size; t2++)
               {
                  if(dis(parent+t1,parent+t2)<di)
                  {
                     di=dis(parent+t1,parent+t2);
                     index1=t1;
                     index2=t2;
                  }
               }
            }
            copy (&parent1, parent+index1);
            copy (&parent2, parent+index2);
            break;
      }
//кроссинговер
      switch(F4)
      {
         case 0:
            cros(&parent1, &parent2);
            break;
         case 1:
            cros(&parent1, &parent2);
            cros(&parent1, &parent2);
            break;
      }
      copy(Child+j+1,&parent2);
      copy(Child+j,&parent1);
   }
//мутация
   for(int i=0; i<Chil; i++)
   {
      mut(Child+i);

   }
//объединение детей с родителями
   for(int i=0; i<Size+Chil; i++)
   {
      if(i<Size)
         copy (All+i, parent+i);
      else
         copy (All+i, Child+i-Size);
   }
//селекция
   sort(All,Size+Chil);
   switch(F5)
   {
      case 0:
         for(int i=0; i<Size; i++)
         {
            copy (parent+i, All+i);
         }
         break;
      case 1:
         double all, mi;
         mi=All[Size+Chil-1].Y;
         for(int i=0; i<Size+Chil; i++)
         {
            all+=All[i].Y-mi+1;
         }
         double P, T;
         copy(parent,All);
         for(int y=1; y<Size; y++)
         {
            P=((double)rand()/RAND_MAX)*all;
            T=0;
            for(int i=0; i<Size+Chil; i++)
            {
               T+=parent[i].Y-mi+1;
               if(P<=T)
               {
                  copy(parent+y,All+i);
                  break;
               }
            }
         }
         break;
   }
   TColl++;
   sort(parent, Size);

   //работаем со схемами
   int sh;
   if (TColl>=NFS)
   {
      for (int u = 0; u < Long; u++)
      {
         sh=0;
         for (int v = 0; v < NP; v++)
            sh+=parent[v].H[u];
         if ((sh%NP)==0)
            Shema[u]=parent[0].H[u];
         else
            Shema[u]=-1;
      }
   }
   sh=0;
   for (int u = 0; u < Long; u++)
      if (Shema[u]==-1)
         sh++;
//   if (sh==0)
//   {
//      double a;
//
//
//   }

/*   for (int u = 0; u < Long; u++)
   {
      if (SShema[u]==-1)
         SShema[u]=Shema[u];
      else
      {
         if ((SShema[u]!=Shema[u])&&(Shema[u]!=-1))
            SShema[u]=-1;
//         else
//            SShema[u]=Shema[u];
      }
   }     */

   displey (parent);
   if (FS==1)
   {
      for (int i=0; i<Size; i++)
         shem (parent+i);
      sort (parent, Size);
   }

   TBest=parent[0].Y;
   if(TBest==Best)
      p++;
   else
      p=0;
   if((TColl<99)&&(sh>1)&&(FS==1))
      return;
   if ((p<20)&&(TColl<99)&&(FS==0))
      return;
   Form6->Label1->Caption=IntToStr(TColl-p);
   
   del();
   Timer1->Enabled=false;
   Label11->Caption="Готово";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
   Timer1->Enabled=false;
   Label11->Caption="Остановлено";
   Form2->Label4->Color=ColorS;
   Form2->Label5->Color=ColorF;
   Form2->Label6->Color=ColorH;
   Form2->ShowModal();
   if(Form2->close==1)
   {
      ColorS=Form2->Label4->Color;
      ColorF=Form2->Label5->Color;
      ColorH=Form2->Label6->Color;
      hX=StrToFloat(Form2->Edit1->Text);
      hY=StrToFloat(Form2->Edit2->Text);
      MinY=StrToFloat(Form2->Edit3->Text);
      MaxY=StrToFloat(Form2->Edit4->Text);
   }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
   Timer1->Enabled=false;
   Label11->Caption="Остановлено";
   del();
   Form3->oLong=Long;
   Form3->oSize=Size;
   Form3->oPMut=PMut;
   Form3->oChil=Chil;
   Form3->oF2=F2;
   Form3->oF3=F3;
   Form3->oF4=F4;
   Form3->oF5=F5;
   Form3->oFS=FS;
   Form3->oNFS=NFS;
   Form3->oNP=NP;
   Form3->ShowModal();
   if(Form3->close==1)
   {
      Long=Form3->oLong;
      Size=Form3->oSize;
      PMut=Form3->oPMut;
      Chil=Form3->oChil;
      F2=Form3->oF2;
      F3=Form3->oF3;
      F4=Form3->oF4;
      F5=Form3->oF5;
      FS=Form3->oFS;
      NFS=Form3->oNFS;
      NP=Form3->oNP;
   }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormDestroy(TObject *Sender)
{
   delete  bmp;
   del();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button5Click(TObject *Sender)
{
   Form4->Show();
}
//---------------------------------------------------------------------------

void displey (Gen *G)
{
   Form1->Image1->Canvas->Draw(0,0,bmp);
   Form1->Label6->Caption="X="+FloatToStr(parent[0].X);
   Form1->Label7->Caption="Y="+FloatToStr(parent[0].Y*F1);
   Form1->Label9->Caption=IntToStr(TColl);
   Form4->Memo1->Lines->Add("Поколение "+IntToStr(TColl));
   AnsiString str, shm;
   Form1->Image1->Canvas->Pen->Style=psSolid;
   Form1->Image1->Canvas->Pen->Width=2;
   Form1->Image1->Canvas->Pen->Color=ColorH;
   for(int i=0; i<Size; i++)
   {
      Form1->Image1->Canvas->MoveTo(((G+i)->X-MinX)*dX,(-F1*(G+i)->Y+MaxY)*dY+5);
      Form1->Image1->Canvas->LineTo(((G+i)->X-MinX)*dX,(-F1*(G+i)->Y+MaxY)*dY-5);
      str="";
//      if (i<NP)
//      {
         shm="";
         for(int t=Long-1; t>=0; t--)
         {
            str+=IntToStr((G+i)->H[t]);
            if (i<NP)
            {
               if (Shema[t]==-1)
                  shm+=" *";
               else
                  shm+=" "+IntToStr(Shema[t]);
            }
            else
               shm+=" *";
         }
         Form4->Memo1->Lines->Add("хромосома: "+str+"     схема: "+shm+"     пригодность: "+FloatToStr((G+i)->Y));
//      }
//      else
//      {
//         for(int t=Long-1; t>=0; t--)
//            str+=IntToStr((G+i)->H[t]);
//         Form4->Memo1->Lines->Add("хромосома: "+str+"     пригодность: "+FloatToStr((G+i)->Y));
//      }
   }
   Form4->Memo1->Lines->Add("");
   Form1->Image1->Canvas->Pen->Color=clRed;
   Form1->Image1->Canvas->MoveTo((G->X-MinX)*dX,(-F1*G->Y+MaxY)*dY+5);
   Form1->Image1->Canvas->LineTo((G->X-MinX)*dX,(-F1*G->Y+MaxY)*dY-5);
   if(parent[Size-1].Y<bed)
      bed=parent[Size-1].Y;
   best[TColl]=parent[0].Y;
   double Summ=0;
   for(int i=0; i<Size; i++)
      Summ+=parent[i].Y;
   summ[TColl]=Summ/Size;
   Form1->Image2->Canvas->Draw(0,0,minbmp);
   Form1->Image2->Canvas->Pen->Style=psSolid;
   Form1->Image2->Canvas->Pen->Width=1;
   Form1->Image2->Canvas->Pen->Color=clGreen;
   Form1->Image2->Canvas->MoveTo(41,81-(summ[0]-bed)/(best[TColl]-bed)*70);
   for(int i=0; i<=TColl; i++)
      Form1->Image2->Canvas->LineTo(42+2*i,81-(summ[i]-bed)/(best[TColl]-bed)*70);
   Form1->Image2->Canvas->Pen->Style=psSolid;
   Form1->Image2->Canvas->Pen->Width=1;
   Form1->Image2->Canvas->Pen->Color=clMaroon;
   Form1->Image2->Canvas->MoveTo(41,80-(best[0]-bed)/(best[TColl]-bed)*70);
   for(int i=0; i<=TColl; i++)
      Form1->Image2->Canvas->LineTo(42+2*i,80-(best[i]-bed)/(best[TColl]-bed)*70);
   return;
};

int dis (Gen *G1, Gen *G2)
{
   int dis=0, d;
   for(int i=0; i<Long; i++)
   {
      d=(G1->H[i]-G2->H[i]);
      if(d<0)
         d=-d;
      dis+=d;
   }
   return dis;
};

void function (Gen *G)
{
   double a=0;
   for(int i=0; i<Long; i++)
      a+=G->H[i]*pow(2,i);
   G->X=MinX+a*D;
   try
   {
      G->Y=F1*Par.Evaluate(G->X);
   }
   catch(...)
   {
      G->Y=0;
   }
   return;
};

void sort (Gen *G, int N)
{
   Gen temp;
   temp.H=new int[Long];
   for(int i=0; i<N-1; i++)
      for(int j=i+1; j<N; j++)
         if(G[i].Y<G[j].Y)
         {
//            temp=G[i];
//            G[i]=G[j];
//            G[j]=temp;
            copy (&temp, G+i);
            copy (G+i, G+j);
            copy (G+j, &temp);
         }
   delete temp.H;
   return;
};

void mut (Gen *G)
{
   int i;
   for(i=0; i<Long; i++)
   {
      if (((Shema[i]==-1)&&(FS==1))||(FS==0))
         if((rand()%100)<PMut)
         {
            if(G->H[i])
               G->H[i]=0;
            else
               G->H[i]=1;
         }
      if ((Shema[i]!=-1)&&(FS==1))
         G->H[i]=Shema[i];
   }
   function(G);
   return;
};

void shem (Gen *G)
{
   int i;
   for(i=0; i<Long; i++)
   {
      if (Shema[i]!=-1)
         G->H[i]=Shema[i];
   }
   function(G);
   return;
};

void cros (Gen *G1, Gen *G2)
{
   int i, tmp, p;
   do
   {
      p=random(Long-1);
   }
   while ((Shema[p]!=-1)&&(FS==1));

   for(i=Long-1; i>p; i--)
   {
      tmp=G1->H[i];
      G1->H[i]=G2->H[i];
      G2->H[i]=tmp;
   }
   function(G1);
   function(G2);
   return;
};

void del ()
{
   if(parent)
   {
      for(int i=0;i<Size;i++)
      if(parent[i].H)
      {
         delete parent[i].H;
         parent[i].H=NULL;
      }
      delete parent;
      parent=NULL;
   }
   if(All)
   {
      for(int i=0;i<(Size+Chil);i++)
      if(All[i].H)
      {
         delete All[i].H;
         All[i].H=NULL;
      }
      delete All;
      All=NULL;
   }
   if(Child)
   {
      for(int i=0;i<Chil;i++)
      if(Child[i].H)
      {
         delete Child[i].H;
         Child[i].H=NULL;
      }
      delete Child;
      Child=NULL;
   }
   for(int i=0;i<Turn;i++)
      if(Turnir[i].H)
      {
         delete Turnir[i].H;
         Turnir[i].H=NULL;
      }
   if(parent1.H)
   {
      delete parent1.H;
      parent1.H=NULL;
   }
   if(parent2.H)
   {
      delete parent2.H;
      parent2.H=NULL;
   }
   delete Shema;
   delete SShema;
};

void ini ()
{
   parent1.H=new int[Long];
   parent2.H=new int[Long];
   parent=new Gen[Size];
   Shema=new int[Long];
   SShema=new int[Long];
   for(int i=0; i<Long; i++)
      Shema[i]=-1;
   for(int i=0; i<Long; i++)
      SShema[i]=-1;
   All=new Gen[Size+Chil];
   Child=new Gen[Chil];
   for(int i=0;i<Size;i++)
      parent[i].H=new int[Long];
   for(int i=0;i<Chil;i++)
      Child[i].H=new int[Long];
   for(int i=0;i<Turn;i++)
      Turnir[i].H=new int[Long];
   for(int i=0;i<(Size+Chil);i++)
      All[i].H=new int[Long];

};

void copy (Gen *G1, Gen *G2)
{
   for (int i=0; i<Long; i++)
      G1->H[i]=G2->H[i];
   G1->Y=G2->Y;
   G1->X=G2->X;
   return;
};
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
   Form5->ShowModal();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button7Click(TObject *Sender)
{
   Form6->Show();
}
//---------------------------------------------------------------------------


