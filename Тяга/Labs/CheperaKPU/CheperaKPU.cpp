///////////////////////////////////////////////////////////
//  Программа моделирования робота Chepera
//
//  Кафедра "Проблемы управления", МИРЭА, 2005
//  Кадочников Михаил Владимирович
///////////////////////////////////////////////////////////
#define WIN32_LEAN_AND_MEAN  

#include "CheperaKPU.h"
#include "game.h"
#include "fuzzy.h"
#include "fitness.h"
#include "genetic.h"
#pragma comment(lib,"comctl32.lib")


// DEFINES ////////////////////////////////////////////////

// defines for windows interface
#define WINDOW_CLASS_NAME "WIN3DCLASS"  // class name
#define WINDOW_TITLE      "Обучение робота Chepera"
#define wId 400

// game console
int Game_Init();
int Game_Shutdown();

// GLOBALS ////////////////////////////////////////////////

HWND main_window_handle           = NULL; // save the window handle
HWND hStatusWindow				  = NULL;
HINSTANCE main_instance           = NULL; // save the instance
int TimerSpeed=NOR_SPEED;
int Graphs=0;

int hStatusWindowParts[5]={300,410,550,650,770};//Границы строки состояния
//SendMessage(hStatusWindow,SB_SETTEXT,1,(LONG)"Сообщение");//Пример посылки сообщения в секцию строки состояния
// FUNCTIONS //////////////////////////////////////////////

LRESULT CALLBACK WindowProc(HWND hwnd, 
						    UINT msg, 
                            WPARAM wparam, 
                            LPARAM lparam)
{
UINT WM_COMMSG=LOWORD(wparam);
static char buffer[256];
switch(msg)
	{	
	case WM_COMMAND:
		{
			switch(WM_COMMSG)
			{
					case IDM_CONTEXT_SUB1:{TimerSpeed=MIN_SPEED;}break;
					case IDM_CONTEXT_SUB2:{TimerSpeed=NOR_SPEED;}break;
					case IDM_CONTEXT_SUB3:{TimerSpeed=MAX_SPEED;}break;
					case ID_MENU_NEW:{if(MessageBox(main_window_handle,"Вы уверены, что хотите создать новую случайную популяцию?","Внимание!",MB_YESNO|MB_ICONQUESTION)==IDYES) NewPopul(); }break;
					case ID_MENU_OPEN: CheperaFileOpen(); break;
					case ID_MENU_SAVE: CheperaFileSaveAs(1); break;
					case ID_MENU_SAVE_AS:CheperaFileSaveAs(); break;
					case ID_MENU_EXIT: {PostMessage(main_window_handle,WM_CLOSE,0,0);} break;
					default:{OnCommand(LOWORD(wparam));}break;
			}
			if ((WM_COMMSG==IDM_CONTEXT_SUB1)||(WM_COMMSG==IDM_CONTEXT_SUB2)||(WM_COMMSG==IDM_CONTEXT_SUB3))
			{
				KillTimer(main_window_handle,1);
				SetTimer(main_window_handle,1,TimerSpeed,NULL);
			}
		}break;
	case WM_INITMENU:
		{
			nokeyb(0);
		}break;
	case WM_EXITMENULOOP:
		{
			nokeyb(1);
			SendMessage(hStatusWindow,SB_SETTEXT,0,(LONG)"Ready");
		}break;
	case WM_MENUSELECT:
		{
			if (LoadString(main_instance, WM_COMMSG, buffer, 255))
				SendMessage(hStatusWindow,SB_SETTEXT,0,(LONG)buffer);
			else SendMessage(hStatusWindow,SB_SETTEXT,0,(LONG)"Ready");
		}break;

	case WM_LBUTTONDOWN:
		{
			OnLButtonDown(lparam);
		}break;
	case WM_RBUTTONDOWN:
		{
			OnRButtonDown(main_window_handle, TimerSpeed);
		}break;
	case WM_TIMER:
		{
			GameMain();
		} break;
	case WM_CLOSE:
		{
			DestroyWindow(main_window_handle);
		}break;
	case WM_DESTROY: 
		{
		// kill the application			
		PostQuitMessage(0);
		return(0);
		} break;

	default:break;

    } // end switch

// process any messages that we didn't take care of 
return (DefWindowProc(hwnd, msg, wparam, lparam));

} // end WinProc

// WINMAIN ////////////////////////////////////////////////

int WINAPI WinMain(	HINSTANCE hinstance,
					HINSTANCE hprevinstance,
					LPSTR lpcmdline,
					int ncmdshow)
{
// this is the winmain function
WNDCLASSEX winclass; // this will hold the class we create
HWND	   hwnd;	 // generic window handle

MSG		   msg;		 // generic message

// first fill in the window class stucture
winclass.cbSize         = sizeof(WNDCLASSEX);
winclass.style			= CS_DBLCLKS | CS_OWNDC | 
                          CS_HREDRAW | CS_VREDRAW;
winclass.lpfnWndProc	= WindowProc;
winclass.cbClsExtra		= 0;
winclass.cbWndExtra		= 0;
winclass.hInstance		= hinstance;
winclass.hIcon			= LoadIcon(hinstance, MAKEINTRESOURCE(IDI_ICON1));
winclass.hCursor		= LoadCursor(NULL, IDC_ARROW); 
winclass.hbrBackground	= (HBRUSH)GetStockObject(WHITE_BRUSH);
winclass.lpszMenuName	= MAKEINTRESOURCE(IDR_MAINFRAME);
winclass.lpszClassName	= WINDOW_CLASS_NAME;
winclass.hIconSm        = LoadIcon(hinstance, MAKEINTRESOURCE(IDI_ICON2));

// register the window class
if (!RegisterClassEx(&winclass))
	return(0);

// create the window
if (!(hwnd = CreateWindowEx(NULL,              // extended style
                            WINDOW_CLASS_NAME, // class
						    WINDOW_TITLE, // title
						    (WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION | WS_MINIMIZEBOX | WS_VISIBLE), 
					 	    0,0,	  // initial x,y
						    WINDOW_WIDTH,WINDOW_HEIGHT,  // initial width, height
						    NULL,	  // handle to parent 
						    NULL,	  // handle to menu
						    hinstance,// instance of this application
						    NULL)))   // extra creation parms
return(0);

// save the window handle and instance in a global
main_window_handle = hwnd;
main_instance      = hinstance;

RECT window_rect = {0,0,WINDOW_WIDTH-1,WINDOW_HEIGHT-1};


// make the call to adjust window_rect
AdjustWindowRectEx(&window_rect,
     GetWindowStyle(main_window_handle),
     GetMenu(main_window_handle) != NULL,
     GetWindowExStyle(main_window_handle));

// now resize the window with a call to MoveWindow()
MoveWindow(main_window_handle,
           0, // x position
           0, // y position
           window_rect.right - window_rect.left, // width
           window_rect.bottom - window_rect.top, // height
           FALSE);

// отображаем строку состояния
InitCommonControls();
hStatusWindow=CreateStatusWindow(WS_CHILD | WS_VISIBLE, "Ready",hwnd,wId);
SendMessage(hStatusWindow,SB_SETPARTS,5,(LPARAM)hStatusWindowParts);
// show the window, so there's no garbage on first render
ShowWindow(main_window_handle, SW_SHOW);


// perform all game console specific initialization
Game_Init();
int TimeCounter;
TimeCounter=50;
// enter main event loop
while (GetMessage(&msg,NULL,0,0))
	{
		if (Graphs==1)
		{
			KillTimer(main_window_handle,1);
			while (TRUE)
			{
				if(PeekMessage(&msg,NULL,0,0,PM_REMOVE))
				{
					if((msg.message==WM_QUIT)||(Graphs==0))	break;
					// translate any accelerator keys
					TranslateMessage(&msg);

					// send the message to the window proc
					DispatchMessage(&msg);

				} // end while
				if (TimeCounter==50)
				{
					PostMessage(main_window_handle,WM_TIMER,0,0);
					TimeCounter=0;
				}
				TimeCounter++;
			}
			SetTimer(main_window_handle,1,TimerSpeed,NULL);
			if(msg.message==WM_QUIT) break;
		}
		// translate any accelerator keys
		TranslateMessage(&msg);

		// send the message to the window proc
		DispatchMessage(&msg);

	} // end while

// shutdown game and release all resources
Game_Shutdown();


// return to Windows like this
return(msg.wParam);

} // end WinMain

void SetModeSpeed(int Sp)
{
	Graphs=Sp;
}

///////////////////////////////////////////////////////////

int Game_Init()
{
	srand( (unsigned)GetTickCount() );
	Init_Game(main_window_handle, main_instance,hStatusWindow);
	InitFuzzy(main_window_handle,main_instance);
	InitFitness(main_window_handle,main_instance);
	InitGenetic(main_window_handle,hStatusWindow);
	SetTimer(main_window_handle,1,TimerSpeed,NULL);
return(0);

} // end Game_Init

///////////////////////////////////////////////////////////

int Game_Shutdown()
{
	KillTimer(main_window_handle,1);
	Destroy_Game();
return(0);
} // end Game_Shutdown

//////////////////////////////////////////////////////////
