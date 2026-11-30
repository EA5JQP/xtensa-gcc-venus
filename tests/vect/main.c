/* Vectorizer test (V2SFmode on the HiFi4 FPU): see run.sh.
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <string.h>
#include <math.h>
#define V vec
#include "kern.h"
#undef V
#define V ref
#include "kern.h"
#undef V
static unsigned ccount(void) { unsigned c; __asm__ volatile ("rsr.ccount %0" : "=a"(c)); return c; }
#define M 300
static float A[M + 40] __attribute__((aligned(8))), B[M + 40] __attribute__((aligned(8))),
             C1[M + 40] __attribute__((aligned(8))), C2[M + 40] __attribute__((aligned(8)));
static int bad;
static void chk(const char *w, int n, int o, float x, float y, int exact) {
  if (exact ? memcmp(&x, &y, 4) != 0 : fabsf(x - y) > 1e-4f * (1 + fabsf(y))) { if (bad++ < 10) { unsigned ux, uy; memcpy(&ux, &x, 4); memcpy(&uy, &y, 4); printf("MISMATCH %s n=%d offsets=%d: %08x vs %08x\n", w, n, o, ux, uy); } }
}
int main(void) {
  unsigned s = 12345;
  for (int i = 0; i < M + 40; i++) { s = s * 1103515245 + 12345; A[i] = (int)(s >> 16 & 0xffff) / 4096.0f - 8; s = s * 1103515245 + 12345; B[i] = (int)(s >> 16 & 0xffff) / 8192.0f - 4; }
  /* Each array at its own offset (0 or 1 float): every mix of aligned and
     unaligned loads and stores. */
  for (int n = 0; n <= 37; n++) for (int m = 0; m < 8; m++) {
    int oc = m & 1, oa = m >> 1 & 1, ob = m >> 2 & 1, o = m;
    const float *a = A + oa, *b = B + ob;
    vadd_vec(C1 + oc, a, b, n); vadd_ref(C2 + oc, a, b, n); for (int i = 0; i < n; i++) chk("vadd", n, o, C1[oc+i], C2[oc+i], 1);
    vmul_vec(C1 + oc, a, b, n); vmul_ref(C2 + oc, a, b, n); for (int i = 0; i < n; i++) chk("vmul", n, o, C1[oc+i], C2[oc+i], 1);
    memcpy(C1, B, sizeof C1); memcpy(C2, B, sizeof C2);
    axpy_vec(C1 + oc, a, 0.75f, n); axpy_ref(C2 + oc, a, 0.75f, n); for (int i = 0; i < n; i++) chk("axpy", n, o, C1[oc+i], C2[oc+i], 1);
    chk("dot", n, o, dot_vec(a, b, n), dot_ref(a, b, n), EXACT_RED);
    chk("vmax", n, o, vmax_vec(a, n), vmax_ref(a, n), 1);
    fir_vec(C1 + oc, a, b, n, 7); fir_ref(C2 + oc, a, b, n, 7); for (int i = 0; i < n; i++) chk("fir", n, o, C1[oc+i], C2[oc+i], EXACT_RED);
  }
  unsigned t0, t1, tv, tr;
#define T(call) (t0 = ccount(), call, t1 = ccount(), t1 - t0)
  tv = T(vadd_vec(C1, A, B, 256)); tr = T(vadd_ref(C2, A, B, 256)); printf("vadd  %u.%02u vs %u.%02u cycles/elem\n", tv / 256, tv * 100 / 256 % 100, tr / 256, tr * 100 / 256 % 100);
  tv = T(vmul_vec(C1, A, B, 256)); tr = T(vmul_ref(C2, A, B, 256)); printf("vmul  %u.%02u vs %u.%02u\n", tv / 256, tv * 100 / 256 % 100, tr / 256, tr * 100 / 256 % 100);
  tv = T(axpy_vec(C1, A, 0.5f, 256)); tr = T(axpy_ref(C2, A, 0.5f, 256)); printf("axpy  %u.%02u vs %u.%02u\n", tv / 256, tv * 100 / 256 % 100, tr / 256, tr * 100 / 256 % 100);
  volatile float r; tv = T(r = dot_vec(A, B, 256)); tr = T(r = dot_ref(A, B, 256)); printf("dot   %u.%02u vs %u.%02u\n", tv / 256, tv * 100 / 256 % 100, tr / 256, tr * 100 / 256 % 100);
  tv = T(r = vmax_vec(A, 256)); tr = T(r = vmax_ref(A, 256)); printf("vmax  %u.%02u vs %u.%02u\n", tv / 256, tv * 100 / 256 % 100, tr / 256, tr * 100 / 256 % 100);
  tv = T(fir_vec(C1, A, B, 128, 32)); tr = T(fir_ref(C2, A, B, 128, 32)); printf("fir32 %u.%02u vs %u.%02u cycles/output\n", tv / 128, tv * 100 / 128 % 100, tr / 128, tr * 100 / 128 % 100);
  printf("%s (%d mismatches)\n", bad ? "FAIL" : "PASS", bad);
  return bad != 0;
}
