#include <immintrin.h>
#include <stdio.h>

/* The K1OM assembler/ISA supports the {cdab}-style swizzle via vmovapd, but
 * not the unaligned zmm load (vmovupd) nor the scalar double->int convert
 * (vcvttsd2si) that the original formulation emitted.  Use a file-scope
 * aligned array (so the load becomes vmovapd) and print the doubles directly. */
static double a[8] __attribute__((aligned(64))) = {1, 2, 3, 4, 5, 6, 7, 8};

int main(void)
{
	__m512d va = _mm512_load_pd(a);
	__m512d r = _mm512_swizzle_pd(va, _MM_SWIZ_REG_CDAB);
	_mm512_store_pd(a, r);
	for (int i = 0; i < 8; i++)
		printf("%f ", a[i]);
	printf("\n");
	fflush(stdout);
	return 0;
}