#ifndef _CHEPERAKPU_H
#define _CHEPERAKPU_H

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include "mkmath\mkmath.h"
#include <stdlib.h>
#include <vector>
//#include <richedit.h>
#include "resource.h"

#define WINDOW_WIDTH      760   // размер окна(рабочей области)
#define WINDOW_HEIGHT     480
#define MIN_SPEED 50
#define NOR_SPEED 20
#define MAX_SPEED 1

#define LENG_BUFFER 256
typedef char TYP_BUFFER[LENG_BUFFER];

void SetModeSpeed(int Sp);

#endif