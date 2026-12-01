//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit3.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

TForm3 *Form3;
//---------------------------------------------------------------------------
__fastcall TForm3::TForm3(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TForm3::Button1Click(TObject *Sender)
{
   try
   {
      oLong=StrToInt(Edit1->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при задании длины хромосомы");
      return;
   }
   if(oLong<=0)
   {
      ShowMessage("Ошибка при задании длины хромосомы");
      return;
   }
   try
   {
      oSize=StrToInt(Edit2->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при задании размера популяции");
      return;
   }
   if(oSize<=0)
   {
      ShowMessage("Ошибка при задании размера популяции");
      return;
   }
   try
   {
      oPMut=StrToInt(Edit3->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при задании вероятности мутации");
      return;
   }
   if(oPMut<0||oPMut>100)
   {
      ShowMessage("Вероятность мутации должна быть в диапазоне от 0 до 100%");
      return;
   }
   int tmp;
   try
   {
      tmp=StrToInt(Edit4->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при задании \"брачных\" пар");
      return;
   }
   if(tmp<0)
   {
      ShowMessage("Количество \"брачных\" пар должно быь больше 0");
      return;
   }
   try
   {
      oNFS=StrToInt(Edit5->Text);
      if (oNFS<0)
      {
         oNFS=0;
         Edit5->Text=IntToStr(oNFS);
      }
   }
   catch(...)
   {
      ShowMessage("Ошибка при вводе поколения фиксации хороших схем");
      return;
   }
   try
   {
      oNP=StrToInt(Edit6->Text);
      if (oNP<1||oNP>oSize)
      {
         ShowMessage("Ошибка при вводе количества хромосом фиксации хороших схем");
         return;
      }
   }
   catch(...)
   {
      ShowMessage("Ошибка при вводе количества хромосом фиксации хороших схем");
      return;
   }

   if(CheckBox1->Checked)
      oFS=1;
   else
      oFS=0;
   oChil=tmp*2;
   oF2=RadioGroup1->ItemIndex;
   oF3=RadioGroup3->ItemIndex;
   oF4=RadioGroup2->ItemIndex;
   oF5=RadioGroup4->ItemIndex;
   close=1;
   Form3->Close();
}
//---------------------------------------------------------------------------


void __fastcall TForm3::Button2Click(TObject *Sender)
{
   close=0;
}
//---------------------------------------------------------------------------

void __fastcall TForm3::FormActivate(TObject *Sender)
{
   Edit1->Text=IntToStr(oLong);
   Edit2->Text=IntToStr(oSize);
   Edit3->Text=IntToStr(oPMut);
   Edit4->Text=IntToStr(oChil/2);
   RadioGroup1->ItemIndex=oF2;
   RadioGroup3->ItemIndex=oF3;
   RadioGroup2->ItemIndex=oF4;
   RadioGroup4->ItemIndex=oF5;
   CheckBox1->Checked=oFS;
   Edit5->Text=IntToStr(oNFS);
   Edit6->Text=IntToStr(oNP);
}
//---------------------------------------------------------------------------







