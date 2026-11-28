/* FPU ABI test: the callees.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include "abi.h"
float f1(float a) { return a * 3.0f + 0.25f; }
float f17(float a0,float a1,float a2,float a3,float a4,float a5,float a6,float a7,float a8,float a9,float a10,float a11,float a12,float a13,float a14,float a15,float a16)
{ return a0 + 2*a1 + 3*a2 + 4*a3 + 5*a4 + 6*a5 + 7*a6 + 8*a7 + 9*a8 + 10*a9 + 11*a10 + 12*a11 + 13*a12 + 14*a13 + 15*a14 + 16*a15 + 17*a16; }
float fmix(int i0, float f0, int i1, float f1, double d, float f2, long long ll, float f3)
{ return i0 + 2*f0 + 3*i1 + 4*f1 + 5*(float)d + 6*f2 + 7*(float)ll + 8*f3; }
_Complex float fc(_Complex float a, float b, _Complex float c) { return a * b + 2 * c; }
_Complex float fc15(float a0,float a1,float a2,float a3,float a4,float a5,float a6,float a7,float a8,float a9,float a10,float a11,float a12,float a13,float a14, _Complex float z, float b)
{ float s = a0 + a1*2 + a2*3 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10 + a11 + a12 + a13 + a14*5; return z * s + b * 7; }
struct s1 fs1(struct s1 a, float b) { struct s1 r = { a.x * 2 + b }; return r; }
struct s2 fs2(struct s2 a, float b) { struct s2 r = { a.y + b, a.x - b }; return r; }
struct s3 fs3(struct s3 a, float b) { struct s3 r = { a.z, a.y * b, a.x }; return r; }
float fva(int n, ...) { va_list ap; double s = 0; va_start(ap, n); for (int i = 0; i < n; i++) s = s * 3 + va_arg(ap, double); va_end(ap); return (float)s; }
float fvn(float named, int n, ...) { va_list ap; double s = named; va_start(ap, n); for (int i = 0; i < n; i++) s = s * 3 + va_arg(ap, double); va_end(ap); return (float)s; }
/* Unnamed complex floats: one 8-byte argument (not split into two floats),
   on the stack when only a7 is left. */
float fvc5(int a, int b, int c, int d, int e, ...) { va_list ap; va_start(ap, e); _Complex float x = va_arg(ap, _Complex float); int k = va_arg(ap, int); _Complex float y = va_arg(ap, _Complex float); va_end(ap); return __real__ x * 1000 + __imag__ x * 100 + k * 10 + __real__ y + __imag__ y * 0.5f + a + b + c + d + e; }
float fvc4(int a, int b, int c, int d, ...) { va_list ap; va_start(ap, d); _Complex float x = va_arg(ap, _Complex float); int k = va_arg(ap, int); _Complex float y = va_arg(ap, _Complex float); va_end(ap); return __real__ x * 1000 + __imag__ x * 100 + k * 10 + __real__ y + __imag__ y * 0.5f + a + b + c + d; }
double fd(float a, double b, float c) { return a + 2 * b + 3 * c; }
float fints(int a,int b,int c,int d,int e,int f,int g, float x, int h, float y) { return a+2*b+3*c+4*d+5*e+6*f+7*g + 8*x + 9*h + 10*y; }
float fcb(cb_t cb, float a, float b) { return cb(a, b) * 2 + cb(b, a); }
float fsub(float a, float b) { return a - b * 0.5f; }
int fcmp(float a, float b) { return (a < b) + 2 * (a == b) + 4 * (a > b) + 8 * __builtin_isunordered(a, b); }
unsigned short fh(float a, unsigned char c, float b, short s) { return (unsigned short)(a * c + b * s); }
