/* FPU ABI test: functions with float, complex, struct and variadic arguments.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdarg.h>
struct s1 { float x; };
struct s2 { float x, y; };
struct s3 { float x, y, z; };
typedef float (*cb_t)(float, float);
float f1(float a);
float f17(float a0,float a1,float a2,float a3,float a4,float a5,float a6,float a7,float a8,float a9,float a10,float a11,float a12,float a13,float a14,float a15,float a16);
float fmix(int i0, float f0, int i1, float f1, double d, float f2, long long ll, float f3);
_Complex float fc(_Complex float a, float b, _Complex float c);
_Complex float fc15(float a0,float a1,float a2,float a3,float a4,float a5,float a6,float a7,float a8,float a9,float a10,float a11,float a12,float a13,float a14, _Complex float z, float b);
struct s1 fs1(struct s1 a, float b);
struct s2 fs2(struct s2 a, float b);
struct s3 fs3(struct s3 a, float b);
float fva(int n, ...);
float fvn(float named, int n, ...);
float fvc5(int a, int b, int c, int d, int e, ...);
float fvc4(int a, int b, int c, int d, ...);
double fd(float a, double b, float c);
float fints(int a,int b,int c,int d,int e,int f,int g, float x, int h, float y);
float fcb(cb_t cb, float a, float b);
float fsub(float a, float b);
int fcmp(float a, float b);
unsigned short fh(float a, unsigned char c, float b, short s);
