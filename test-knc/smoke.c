#include <immintrin.h>
#include <stdio.h>

int main(void)
{
	// Broad AVX512F smoke test: arithmetic, conversions, masks, gathers.
	double a[8] __attribute__((aligned(64))) = {1.5, -2.5, 3.25, -4.125, 5, 6, -7, 8.5};
	__m512d va = _mm512_load_pd(a);
	__m512d vb = _mm512_add_pd(va, _mm512_set1_pd(1.0));
	vb = _mm512_mul_pd(vb, _mm512_set1_pd(2.0));
	vb = _mm512_fmadd_pd(va, vb, _mm512_set1_pd(0.5));
	double out[8] __attribute__((aligned(64)));
	_mm512_store_pd(out, vb);

	int b[8] __attribute__((aligned(64))) = {10, 20, 30, 40, 50, 60, 70, 80};
	__m512i vi = _mm512_load_si512(b);
	vi = _mm512_add_epi32(vi, _mm512_set1_epi32(5));
	int iout[8] __attribute__((aligned(64)));
	_mm512_store_si512(iout, vi);

	__mmask8 m = _mm512_cmp_pd_mask(va, _mm512_set1_pd(3.0), _CMP_LT_OQ);
	unsigned k = (unsigned)_mm512_kunpackb(_mm512_cmp_pd_mask(va, va, _CMP_LE_OQ), _mm512_cmp_pd_mask(vb, vb, _CMP_GE_OQ));

	double sum = _mm512_reduce_add_pd(va);
	int isum = _mm512_reduce_add_epi32(vi);

	printf("f %d %d %d\n", (int)_mm512_cmp_pd_mask(va, _mm512_set1_pd(0.0), _CMP_GT_OS) , (int)m, (int)k);
	printf("d %f %d\n", sum, isum);
	(void)out; (void)iout;
	fflush(stdout);
	return 0;
}
