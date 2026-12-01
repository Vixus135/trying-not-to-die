/*  mkmath.h

    Обьявления функций и переменных для библиотеки математических функций

    Кафедра "Проблемы управления", МИРЭА, 2005
    Кадочников Михаил Владимирович
*/

#ifndef __MKMATH_H
#define __MKMATH_H

#define M_PI        3.14159265358979323846 //число ПИ
#define M_PI_2      1.57079632679489661923 //число ПИ/2
#define M_PI_4      0.785398163397448309616//число ПИ/4
#define M_SQRT2     1.41421356237309504880 //корень из 2
#define M_SQRT_2    0.707106781186547524401// (1/M_SQRT2)

int iabs(int __x);
double fabs(double __x);
double floor(double __x);
double sin(double __x);
double cos(double __x);
double asin(double __x);
double acos(double __x);
double atan(double __x);
double sqrt(double x);

//#include "mkmath.cpp"

#endif