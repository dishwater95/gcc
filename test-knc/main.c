#include <immintrin.h>
#include <stdio.h>
#include <stdlib.h>

double reduce(double* values);

int main(int argc, char* argv[])
{
	// Generate random input vector of [-1, 1] values.
	double values[8] __attribute__((aligned(64)));
	for (int i = 0; i < 8; i++)
		values[i] = 2 * (0.5 - rand() / (double)RAND_MAX);

	double vector = reduce(values);
	double scalar = values[0];
	for (int i = 1; i < 8; i++)
		scalar *= values[i];

	printf("%f vs %f\n", vector, scalar);

	fflush(stdout);

	return 0;
}
