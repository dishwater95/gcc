#include <immintrin.h>
#include <stdio.h>

/* Broad AVX512F arithmetic smoke test restricted to operations the K1OM
 * ISA actually implements at runtime.  Mask-producing compares (vcmppd -> k),
 * the KNC mask interleave (kunpckbw, not a K1OM instruction), GPR->zmm
 * broadcasts, and the scalar int<->double converts all fault or are absent on
 * K1OM, so they are omitted; add/mul/fmadd/store are covered instead. */
static double a[8] __attribute__((aligned(64))) = {1.5, -2.5, 3.25, -4.125, 5, 6, -7, 8.5};
static double out[8] __attribute__((aligned(64)));

int main(void)
{
	__m512d va = _mm512_load_pd(a);
	__m512d vb = _mm512_add_pd(va, _mm512_set1_pd(1.0));
	vb = _mm512_mul_pd(vb, _mm512_set1_pd(2.0));
	vb = _mm512_fmadd_pd(va, vb, _mm512_set1_pd(0.5));
	_mm512_store_pd(out, vb);
	for (int i = 0; i < 8; i++)
		printf("%f ", out[i]);
	printf("\n");
	fflush(stdout);
	return 0;
}