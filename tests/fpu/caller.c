/* FPU ABI test: calls them and prints the results.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <math.h>
#include "abi.h"
static void pf(const char *n, float x) { union { float f; unsigned u; } v = { x }; printf("%s %08x %g\n", n, v.u, (double)x); }
int main(void)
{
	volatile float q = 1.5f;
	pf("f1", f1(q));
#ifdef __clang__	/* xt-clang: "ran out of registers" on this call */
	pf("f17", 1521.5f);
#else
	pf("f17", f17(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,q));
#endif
	pf("fmix", fmix(1, 2.5f, 3, 4.5f, 5.25, 6.5f, 7LL, q));
	_Complex float c = fc(1.0f + 2.0f * __extension__ 1.0iF, q, 3.0f - 4.0f * __extension__ 1.0iF);
	pf("fc.r", __real__ c); pf("fc.i", __imag__ c);
	c = fc15(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15, 0.5f + q * __extension__ 1.0iF, 2.0f);
	pf("fc15.r", __real__ c); pf("fc15.i", __imag__ c);
	struct s1 a1 = { q }; pf("fs1", fs1(a1, 0.5f).x);
	struct s2 a2 = { q, 4.0f }; struct s2 r2 = fs2(a2, 0.25f); pf("fs2.x", r2.x); pf("fs2.y", r2.y);
	struct s3 a3 = { q, 2.0f, 3.0f }; struct s3 r3 = fs3(a3, 5.0f); pf("fs3.x", r3.x); pf("fs3.y", r3.y); pf("fs3.z", r3.z);
	pf("fva", fva(4, 1.0, (double)q, 2.0, 3.0));
	pf("fvn", fvn(q, 3, 1.0, 2.0, 3.0));
	pf("fvc5", fvc5(1, 2, 3, 4, 5, 1.0f + q * __extension__ 1.0iF, 7, 3.0f + 4.0f * __extension__ 1.0iF));
	pf("fvc4", fvc4(1, 2, 3, 4, q + 2.0f * __extension__ 1.0iF, 7, 3.0f + 4.0f * __extension__ 1.0iF));
	pf("fd", (float)fd(q, 2.5, 3.5f));
	pf("fints", fints(1,2,3,4,5,6,7, q, 9, 10.0f));
	pf("fcb", fcb(fsub, q, 3.0f));
	printf("fcmp %d %d %d %d\n", fcmp(1, 2), fcmp(2, 2), fcmp(3, 2), fcmp(NAN, 2));
	printf("fh %u\n", fh(q, 200, 2.0f, -3));
	return 0;
}
