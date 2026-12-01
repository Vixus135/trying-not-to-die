//---------------------------------------------------------------------------

#ifndef Unit3H
#define Unit3H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TForm3 : public TForm
{
__published:	// IDE-managed Components
        TLabel *Label1;
        TLabel *Label2;
        TEdit *Edit1;
        TEdit *Edit2;
        TButton *Button1;
        TButton *Button2;
        TLabel *Label6;
        TEdit *Edit4;
        TGroupBox *GroupBox1;
        TRadioGroup *RadioGroup3;
        TRadioGroup *RadioGroup1;
        TGroupBox *GroupBox2;
        TRadioGroup *RadioGroup2;
        TLabel *Label3;
        TEdit *Edit3;
        TRadioGroup *RadioGroup4;
        TCheckBox *CheckBox1;
        TEdit *Edit5;
        TLabel *Label5;
        TLabel *Label4;
        TEdit *Edit6;
        void __fastcall Button1Click(TObject *Sender);
        void __fastcall Button2Click(TObject *Sender);
        void __fastcall FormActivate(TObject *Sender);
private:	// User declarations
public:		// User declarations
        int close;
        int oF2;                         //флаг генерации начальной попул€ции "0"-случайна€, "1"-равномерна€
        int oF3;                         //флаг типа выбора родительских пар дл€ скрещивани€
        int oF4;                         //флаг типа кроссинговера
        int oF5;                         //флаг типа селекции
        int oLong;                       //длина хромосомы
        int oSize;                       //размер попул€ции
        int oPMut;                       //веро€тность мутации
        int oChil;
        int oFS;
        int oNFS;
        int oNP;

        __fastcall TForm3(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm3 *Form3;
//---------------------------------------------------------------------------
#endif
