#include <stdio.h>

int main(void)
{
	// Plain scalar code, no AVX512: exercises baseline K1OM codegen.
	double s = 0;
	for (int i = 1; i <= 100; i++) s += i * i;
	printf("scalar %f\n", s);
	fflush(stdout);
	return 0;
}
