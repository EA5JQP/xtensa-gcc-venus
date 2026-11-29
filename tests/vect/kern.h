/* Vectorizer test (V2SFmode on the HiFi4 FPU): see run.sh.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#define K_(a, b) a##_##b
#define K2(a, b) K_(a, b)
#define K(name) K2(name, V)
void K(vadd)(float *restrict c, const float *restrict a, const float *restrict b, int n);
void K(vmul)(float *restrict c, const float *restrict a, const float *restrict b, int n);
void K(axpy)(float *restrict c, const float *restrict a, float k, int n);
float K(dot)(const float *restrict a, const float *restrict b, int n);
float K(vmax)(const float *a, int n);
void K(fir)(float *restrict y, const float *restrict x, const float *restrict h, int n, int taps);
