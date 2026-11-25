/* Loop test: zero-overhead loops (including LOOPNEZ for loops entered at
 * the bottom, as at -Os) with edge-case trip counts. The output must not
 * depend on the optimization level.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <math.h>

#define NI __attribute__((noinline))
static float fa[1024], fb[1024];
static int ia[1024];

NI float dot(const float *a, const float *b, int n)
{ float s = 0; for (int i = 0; i < n; i++) s += a[i] * b[i]; return s; }
NI int isum(const int *a, int n)
{ int s = 0; for (int i = 0; i < n; i++) s += a[i] ^ i; return s; }
NI unsigned usum(const int *a, unsigned n)
{ unsigned s = 0; for (unsigned i = 0; i < n; i++) s = s * 3 + a[i]; return s; }
NI int count_down(int n)
{ int s = 0; while (n-- > 0) s += n * 7; return s; }
NI int stride(const int *a, int n)
{ int s = 0; for (int i = 1; i < n; i += 3) s += a[i]; return s; }
NI int from(const int *a, int lo, int hi)
{ int s = 0; for (int i = lo; i < hi; i++) s += a[i & 1023]; return s; }
NI int ptrloop(const int *p, const int *e)
{ int s = 0; while (p < e) s += *p++; return s; }
NI int dowhile(int n)
{ int s = 0, i = 0; do { s += i * i; i++; } while (i < n); return s; }
NI void scale(float *y, const float *x, float k, int n)
{ for (int i = 0; i < n; i++) y[i] = x[i] * k + 1.0f; }
NI float sqrts(const float *x, int n)
{ float s = 0; for (int i = 0; i < n; i++) s += sqrtf(x[i]); return s; }
NI int nested(int n, int m)
{ int s = 0; for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) s += i ^ j; return s; }
NI int early(const int *a, int n)
{ for (int i = 0; i < n; i++) if (a[i] == 777) return i; return -1; }

int main(void)
{
	static const int ns[] = { -1, 0, 1, 2, 3, 255, 256, 1000 };
	for (int i = 0; i < 1024; i++) {
		fa[i] = (i % 23) * 0.125f - 1.0f;
		fb[i] = (i % 19) * 0.25f + 0.5f;
		ia[i] = i * 2654435761u >> 7;
	}
	ia[600] = 777;
	for (unsigned k = 0; k < sizeof ns / sizeof ns[0]; k++) {
		int n = ns[k];
		unsigned un = n < 0 ? 0 : n;
		float y0 = 0;
		if (n > 0) { scale(fb + 1, fa, 0.75f, n > 1000 ? 1000 : n); y0 = fb[1]; }
		printf("n=%d dot=%a isum=%d usum=%u down=%d stride=%d from=%d ptr=%d dowhile=%d scale=%a sqrt=%a nested=%d early=%d\n",
		       n, (double)dot(fa, fb, n), isum(ia, n), usum(ia, un), count_down(n), stride(ia, n),
		       from(ia, n, 300), ptrloop(ia, ia + (n < 0 ? 0 : n)), dowhile(n), (double)y0,
		       (double)sqrts(fb, n), nested(n > 50 ? 50 : n, 3), early(ia, n));
	}
	return 0;
}
