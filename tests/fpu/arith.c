/* FPU arithmetic test: checksums of float operations, conversions and libgcc helpers.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <string.h>
#include <math.h>

float __addsf3(float, float); float __subsf3(float, float); float __mulsf3(float, float);
float __divsf3(float, float); float __negsf2(float);
int __eqsf2(float, float); int __nesf2(float, float); int __gtsf2(float, float);
int __gesf2(float, float); int __ltsf2(float, float); int __lesf2(float, float);
int __unordsf2(float, float);
int __fixsfsi(float); unsigned __fixunssfsi(float); long long __fixsfdi(float);
unsigned long long __fixunssfdi(float);
float __floatsisf(int); float __floatunsisf(unsigned); float __floatdisf(long long);
float __floatundisf(unsigned long long);
double __extendsfdf2(float); float __truncdfsf2(double);
float __ieee754_sqrtf(float);

static unsigned s = 12345;
static unsigned rnd(void) { s = s * 1103515245u + 12345u; return s; }
static unsigned fb(float f) { unsigned u; memcpy(&u, &f, 4); return u; }
static float bf(unsigned u) { float f; memcpy(&f, &u, 4); return f; }
static const unsigned special[] = { 0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000, 0xff800000,
	0x7fc00000, 0x00000001, 0x807fffff, 0x00800000, 0x7f7fffff, 0x4f000000, 0xcf000000, 0x5f000000,
	0x3effffff, 0x3f000001, 0x4b800001, 0xdf000001 };
#define NS (sizeof special / sizeof special[0])
static float val(int i)
{
	if (i < (int)NS) return bf(special[i]);
	unsigned r = rnd();
	switch (r & 3) {
	case 0: return bf(r);				/* any bits */
	case 1: return (float)(int)rnd() / 65536.0f;	/* moderate */
	case 2: return bf((r & 0x807fffff) | ((rnd() % 60 + 97) << 23));	/* exponents around 1 */
	default: return (float)(int)(rnd() % 2001 - 1000);	/* small ints */
	}
}
static int isn(float x) { return x != x; }
/* checksum, NaNs canonicalized (payloads may differ) */
static unsigned h;
static void mix(unsigned v) { h = (h ^ v) * 16777619u; }
static void mixf(float x) { mix(isn(x) ? 0x7fc00000 : fb(x)); }
#define N 4000
int main(void)
{
	static float a[N], b[N];
	for (int i = 0; i < N; i++) a[i] = val(i);
	for (int i = 0; i < N; i++) b[i] = val((i * 7 + 3) % N < (int)NS ? (i * 7 + 3) % N : 1000);
	for (int i = 0; i < N; i++) b[i] = (i % 5 == 0) ? a[(i * 13) % N] : b[i];
#define T(name, expr) do { h = 2166136261u; for (int i = 0; i < N; i++) { float x = a[i], y = b[i]; (void)x; (void)y; expr; } printf("%-10s %08x\n", name, h); } while (0)
	T("add", mixf(x + y)); T("sub", mixf(x - y)); T("mul", mixf(x * y)); T("div", mixf(x / y));
	T("neg", mixf(-x)); T("abs", mixf(fabsf(x)));
	T("cmp", mix((x < y) | (x <= y) << 1 | (x == y) << 2 | (x != y) << 3 | (x > y) << 4 | (x >= y) << 5 | isunordered(x, y) << 6));
	T("sel", mixf(x < y ? x : y));
	T("f2i", if (fabsf(x) < 2e9f) mix((unsigned)(int)x)); T("f2u", if (x >= 0 && x < 4e9f) mix((unsigned)x));
	T("i2f", mixf((float)(int)fb(x))); T("u2f", mixf((float)fb(x)));
	T("f2ll", if (fabsf(x) < 9e18f) { long long v = x; mix((unsigned)v); mix((unsigned)(v >> 32)); });
	T("f2ull", if (x >= 0 && x < 1.8e19f) { unsigned long long v = x; mix((unsigned)v); mix((unsigned)(v >> 32)); });
	T("ll2f", mixf((float)(long long)(((unsigned long long)fb(x) << 32) | fb(y))));
	T("ull2f", mixf((float)(((unsigned long long)fb(x) << 32) | fb(y))));
	T("f2d", { double d = x; unsigned long long u; memcpy(&u, &d, 8); if (isn(x)) u = 1; mix((unsigned)u); mix((unsigned)(u >> 32)); });
	T("d2f", mixf((float)((double)x * (double)y)));
	T("sqrt", mixf(sqrtf(x)));
	/* our libgcc helpers, called directly; references: the FPU instructions / exact double */
	T("L.add", mixf(__addsf3(x, y))); T("L.sub", mixf(__subsf3(x, y))); T("L.mul", mixf(__mulsf3(x, y)));
	T("L.div", mixf(__divsf3(x, y))); T("L.neg", mixf(__negsf2(x)));
	T("L.cmp", mix((__eqsf2(x, y) == 0) | (__nesf2(x, y) != 0) << 1 | (__gtsf2(x, y) > 0) << 2 | (__gesf2(x, y) >= 0) << 3 | (__ltsf2(x, y) < 0) << 4 | (__lesf2(x, y) <= 0) << 5 | (__unordsf2(x, y) != 0) << 6));
	T("L.f2i", if (fabsf(x) < 2e9f) mix((unsigned)__fixsfsi(x))); T("L.f2u", if (x >= 0 && x < 4e9f) mix(__fixunssfsi(x)));
	T("L.i2f", mixf(__floatsisf((int)fb(x)))); T("L.u2f", mixf(__floatunsisf(fb(x))));
	T("L.f2ll", if (fabsf(x) < 9e18f) { long long v = __fixsfdi(x); mix((unsigned)v); mix((unsigned)(v >> 32)); });
	T("L.f2ull", if (x >= 0 && x < 1.8e19f) { unsigned long long v = __fixunssfdi(x); mix((unsigned)v); mix((unsigned)(v >> 32)); });
	T("L.ll2f", mixf(__floatdisf((long long)(((unsigned long long)fb(x) << 32) | fb(y)))));
	T("L.ull2f", mixf(__floatundisf(((unsigned long long)fb(x) << 32) | fb(y))));
	T("L.f2d", { double d = __extendsfdf2(x); unsigned long long u; memcpy(&u, &d, 8); if (isn(x)) u = 1; mix((unsigned)u); mix((unsigned)(u >> 32)); });
	T("L.d2f", mixf(__truncdfsf2((double)x * (double)y)));
	T("L.sqrt", mixf(__ieee754_sqrtf(x)));
	/* exactness of div and sqrt against double (no double-rounding issue for these) */
	int bad = 0;
	for (int i = 0; i < N; i++) {
		float x = a[i], y = b[i];
		float q = x / y, r = (float)((double)x / (double)y);
		if (fb(q) != fb(r) && !(isn(q) && isn(r))) bad++;
		float sq = sqrtf(fabsf(x)), sr = (float)sqrt((double)fabsf(x));
		if (fb(sq) != fb(sr) && !(isn(sq) && isn(sr))) bad++;
	}
	printf("inexact div/sqrt: %d\n", bad);
	return 0;
}
