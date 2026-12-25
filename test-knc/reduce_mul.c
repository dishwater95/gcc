#include <immintrin.h>

double reduce(double* values)
{
	__m512d val = _mm512_load_pd(values);
	return _mm512_reduce_mul_pd(val);
}
