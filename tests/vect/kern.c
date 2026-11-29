/* Vectorizer test (V2SFmode on the HiFi4 FPU): see run.sh.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include "kern.h"
void K(vadd)(float *restrict c, const float *restrict a, const float *restrict b, int n) { for (int i = 0; i < n; i++) c[i] = a[i] + b[i]; }
void K(vmul)(float *restrict c, const float *restrict a, const float *restrict b, int n) { for (int i = 0; i < n; i++) c[i] = a[i] * b[i]; }
void K(axpy)(float *restrict c, const float *restrict a, float k, int n) { for (int i = 0; i < n; i++) c[i] += k * a[i]; }
float K(dot)(const float *restrict a, const float *restrict b, int n) { float s = 0; for (int i = 0; i < n; i++) s += a[i] * b[i]; return s; }
float K(vmax)(const float *a, int n) { float m = -1e30f; for (int i = 0; i < n; i++) m = a[i] > m ? a[i] : m; return m; }
void K(fir)(float *restrict y, const float *restrict x, const float *restrict h, int n, int taps) { for (int i = 0; i < n; i++) { float s = 0; for (int t = 0; t < taps; t++) s += x[i + t] * h[t]; y[i] = s; } }
