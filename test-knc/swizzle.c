#include <immintrin.h>
#include <stdio.h>

int main(void)
{
	double a[8] __attribute__((aligned(64))) = {1, 2, 3, 4, 5, 6, 7, 8};
	__m512d va = _mm512_load_pd(a);
	__m512d r = _mm512_swizzle_pd(va, _MM_SWIZ_REG_CDAB);
	double out[8] __attribute__((aligned(64)));
	_mm512_store_pd(out, r);
	for (int i = 0; i < 8; i++)
		printf("%d ", (int)out[i]);
	printf("\n");
	fflush(stdout);
	return 0;
}
