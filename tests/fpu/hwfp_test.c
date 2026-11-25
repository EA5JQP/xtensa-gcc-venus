/* hwfp test: array functions and scalar helpers against plain C.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <math.h>
#include "hwfp.h"

#define N 37	/* odd: exercises the tails */
static float a[N] __attribute__((aligned(8))), b[N] __attribute__((aligned(8)));
static float y[N] __attribute__((aligned(8)));
static int bad;

static void near(const char *what, int i, float got, float want, float tol)
{
	if (!(fabsf(got - want) <= tol * (1.0f + fabsf(want)))) {
		printf("%s[%d]: %g, want %g\n", what, i, (double)got, (double)want);
		bad++;
	}
}

int main(void)
{
	float k = 0.75f, dot = 0;
	for (int i = 0; i < N; i++) {
		a[i] = (i - 18) * 0.21f;
		b[i] = 1.5f - i * 0.07f;
		dot += a[i] * b[i];
	}
	near("vdot", 0, hwfp_vdot(a, b, N), dot, 1e-5f);
	for (int i = 0; i < N; i++) y[i] = b[i];
	hwfp_vaxpy(y, &k, a, N);
	for (int i = 0; i < N; i++) near("vaxpy", i, y[i], b[i] + k * a[i], 1e-6f);
	hwfp_vmul(y, a, b, N);
	for (int i = 0; i < N; i++) near("vmul", i, y[i], a[i] * b[i], 1e-6f);
	hwfp_vadd(y, a, b, N);
	for (int i = 0; i < N; i++) near("vadd", i, y[i], a[i] + b[i], 1e-6f);
	hwfp_vtanh(y, a, N);
	for (int i = 0; i < N; i++) near("vtanh", i, y[i], tanhf(a[i]), 1e-4f);
	hwfp_vsigmoid(y, a, N);
	for (int i = 0; i < N; i++) near("vsigmoid", i, y[i], 1 / (1 + expf(-a[i])), 1e-4f);
	hwfp_vglu(y, a, b, N);
	for (int i = 0; i < N; i++) near("vglu", i, y[i], a[i] / (1 + expf(-b[i])), 1e-4f);
	for (int i = 0; i < N; i++) {
		near("madd", i, hwfp_madd(b[i], a[i], k), b[i] + a[i] * k, 1e-6f);
		near("recip", i, hwfp_recip(b[i] + 3), 1 / (b[i] + 3), 1e-6f);
		near("div", i, hwfp_div(a[i], b[i] + 3), a[i] / (b[i] + 3), 1e-6f);
		near("tanh", i, hwfp_tanh(a[i]), tanhf(a[i]), 1e-4f);
		near("sigmoid", i, hwfp_sigmoid(a[i]), 1 / (1 + expf(-a[i])), 1e-4f);
	}
	printf("hwfp: %d bad\n", bad);
	return 0;
}
