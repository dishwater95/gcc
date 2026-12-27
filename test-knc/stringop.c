#include <string.h>
#include <stdio.h>

/* Threshold-sensitive stringops: 256-byte memcpy/memset sit right on the
   KNC stringop crossover, where the knc_cost tuning picks a wider (faster)
   expansion than the generic tune table.  Exercises the tuning region so a
   newer branch can validate the patch set's effect here.  */

static char a[512] __attribute__((aligned(64)));
static char b[512] __attribute__((aligned(64)));

int main(void)
{
  for (int i = 0; i < 512; i++) a[i] = i;
  long long acc = 0;
  for (int it = 0; it < 100000; it++) { memcpy(b, a, 256); acc += b[255]; }
  for (int it = 0; it < 100000; it++) { memset(a, it & 1, 256); acc += a[0]; }
  printf("%lld\n", acc);
  return 0;
}