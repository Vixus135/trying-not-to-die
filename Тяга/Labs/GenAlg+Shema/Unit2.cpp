//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit2.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm2 *Form2;
//---------------------------------------------------------------------------
__fastcall TForm2::TForm2(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TForm2::Label4Click(TObject *Sender)
{
   TColor c;
   if(ColorDialog1->Execute())
   {
      c=ColorDialog1->Color;
      Label4->Color=c;
   }
}
//---------------------------------------------------------------------------

void __fastcall TForm2::Label5Click(TObject *Sender)
{
   TColor c;
   if(ColorDialog1->Execute())
   {
      c=ColorDialog1->Color;
      Label5->Color=c;
   }
}
//---------------------------------------------------------------------------
void __fastcall TForm2::Label6Click(TObject *Sender)
{
   TColor c;
   if(ColorDialog1->Execute())
   {
      c=ColorDialog1->Color;
      Label6->Color=c;
   }
}
//---------------------------------------------------------------------------
void __fastcall TForm2::Button1Click(TObject *Sender)
{
   double e;
   double min, max;
   close=0;
   try
   {
      e=StrToFloat(Edit1->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при вводе значений");
      return;
   }
   if(e<=0)
   {
      ShowMessage("Шаг сетки должен быть положительным числом");
      return;
   }
   try
   {
      e=StrToFloat(Edit2->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при вводе значений");
      return;
   }
   if(e<=0)
   {
      ShowMessage("Шаг сетки должен быть положительным числом");
      return;
   }
   try
   {
      min=StrToFloat(Edit3->Text);
      max=StrToFloat(Edit4->Text);
   }
   catch(...)
   {
      ShowMessage("Ошибка при вводе значений диапазона");
      return;
   }
   if(min>=max)
   {
      ShowMessage("Ошибка при вводе значений диапазона");
      return;
   }
   close=1;
   Form2->Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm2::Button2Click(TObject *Sender)
{
   close=0;        
}
//---------------------------------------------------------------------------

