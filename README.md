### GCC 8.5.0 cross-compiler for Intel Xeon Phi Knights Corner / k1om

This repository contains the source code for the GCC 8.5.0 branch with the K1OM/KNC patches used by Intel in their Manycore Platform Software Stack 3.8.6 (MPSS) re-applied on top, continuing the gradual update that progressed through the GCC 5.x series (5.2.0 → 5.3.0 → 5.4.0 → 5.5.0), onto GCC 6.5.0, GCC 7.5.0, and now onto GCC 8.5.0. The provided build instructions could be used to e.g. create a modified compiler (include more languages, Fortran for MIC, etc.), or to backport newer version of GCC compiler to older MPSS, if older MPSS is preferred by HPC center/provider.

An important advantage of this GCC series is the availability of AVX512 builtins, e.g. `__m512d` and AVX512 intrinsics, enabling the use of GCC as a replacement for Intel's ICC in case of explicit vector programming. On K1OM the swizzle/reverse/reduce intrinsics are provided as K1OM-native implementations (mask asm / software reduction), since the card implements only a subset of AVX-512 at runtime.

The instructions below build the compiler against the MPSS 3.8.6 SDK and sysroot. The MPSS sysroot has no `usr/lib` directory, while the GCC driver expects a `usr/lib` -> `../lib64` bridge to resolve startfiles (crt1.o, crti.o, crtn.o) and libc. Rather than modifying the read-only SDK sysroot, build a writable sysroot of symlinks:

```
$ cd gcc-8.5.0-knc/
$ mkdir build/
$ cd build/
$ export PATH=/opt/mpss/3.8.6/sysroots/x86_64-mpsssdk-linux/usr/bin/k1om-mpss-linux/:$PATH
$ mkdir -p ../k1om-sysroot/usr ../k1om-sysroot/lib
$ ln -sfn /opt/mpss/3.8.6/sysroots/k1om-mpss-linux/usr/include ../k1om-sysroot/usr/include
$ ln -sfn /opt/mpss/3.8.6/sysroots/k1om-mpss-linux/usr/lib64 ../k1om-sysroot/usr/lib64
$ ln -sfn /opt/mpss/3.8.6/sysroots/k1om-mpss-linux/usr/lib64 ../k1om-sysroot/usr/lib
$ ln -sfn /opt/mpss/3.8.6/sysroots/k1om-mpss-linux/lib64 ../k1om-sysroot/lib64
$ NM_FOR_TARGET=/opt/mpss/3.8.6/sysroots/x86_64-mpsssdk-linux/usr/bin/k1om-mpss-linux/k1om-mpss-linux-nm ../configure --build=x86_64-linux-gnu --host=x86_64-linux-gnu --target=k1om-mpss-linux --prefix=$(pwd)/../install --disable-silent-rules --disable-dependency-tracking --with-ld=/opt/mpss/3.8.6/sysroots/x86_64-mpsssdk-linux/usr/bin/k1om-mpss-linux/k1om-mpss-linux-ld --with-as=/opt/mpss/3.8.6/sysroots/x86_64-mpsssdk-linux/usr/bin/k1om-mpss-linux/k1om-mpss-linux-as --enable-shared --enable-languages=c,c++ --enable-threads=posix --disable-multilib --enable-c99 --enable-long-long --enable-symvers=gnu --enable-libstdcxx-pch --program-prefix=k1om-mpss-linux- --enable-target-optspace --disable-lto --disable-bootstrap --with-system-zlib --with-linker-hash-style=gnu --enable-cheaders=c_global --with-local-prefix=/opt/mpss/3.8.6/sysroots/k1om-mpss-linux/usr --with-sysroot=$(pwd)/../k1om-sysroot --disable-libunwind-exceptions --disable-libssp --disable-libgomp --disable-libmudflap --enable-nls --enable-__cxa_atexit --disable-libitm --without-isl
$ make -j48
$ make -j48 install
$ export PATH=$(pwd)/../install/bin:$PATH
```

Notes on the configure flags:

- `--disable-lto`: the SDK's ld is GNU ld 2.22.52 (2012), which predates the linker plugin API. GCC's plugin-support check has been raised to require binutils >= 2.30 (the k1om-compatible pair validated on-card), so `HAVE_LTO_PLUGIN` stays 0 and no plugin is passed to ld.
- `--disable-libitm`: libitm enforces SSE and cannot be compiled for K1OM once C++ is enabled.
- `--without-isl`: avoids the host system's libisl, whose API version does not match what this GCC expects.
- `NM_FOR_TARGET`: points the build tree's `nm` wrapper at the SDK's `k1om-mpss-linux-nm`. Without it, libgcc's version-script generation fails ("No symbols seen"). The SDK `k1om-mpss-linux` bin dir on PATH also supplies the cross `ar`/`nm`/`as`/`ld` needed at build time.

Notes on the 8.x adaptations of the Intel patch (all validated by the build and the on-card suite):

- `ISA_MOVDIRI` moved to `ix86_isa_flags2` (8.x split the ISA mask space; `options.h` overflows at 64 masks). `__MOVDIRI__` define updated in i386-c.c accordingly.
- `E_<mode>`-style case labels in knc.md/i386.c (insn-modes.h no longer accepts non-literal temporaries as case labels).
- `cet.o` + `t-cet` wired into the k1om arm of config.gcc: GCC 8 references `file_end_indicate_exec_stack_and_cet` at link time; with TARGET_SHSTK off for the knc arch the object is inert.
- `t-msabi` excluded for k1om in libgcc/config.host (its `movaps` unwind objs are not supported on k1om; 7.5.0 predates t-msabi).
- SSE|KNC "either" exception added to the builtin ISA check (`__builtin_ia32_stmxcsr` etc.), matching 7.5.0 semantics.
- `ix86_print_operand` case 'M' falls through for non-x32 (K1OM) so memory-broadcast sources print.
- GCC 8 default-enables `-mvzeroupper` for every tune except KNL; K1OM has no `vzeroupper` instruction, so the default is suppressed for KNC.
- The Intel `knc_cost`/`knc_memcpy`/`knc_memset` tuning tables were not ported: 8.x restructured `processor_costs` (xmm/ymm/zmm move fields, per-mode load/store arrays). They are tuning-only; correctness is unaffected, and the suite passes without them.

### Testing

Create `reduce_mul.c`:

```
#include <immintrin.h>

double reduce(double* values)
{
	__m512d val = _mm512_load_pd(values);
	return _mm512_reduce_mul_pd(val);
}

```

Create `main.c`:

```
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

```

We keep driver stuff and reduction intrinsic call in separate sources, in order to compile `reduce_mul.c` with `-mavx512f` and `main.c` -- without. When in single source, GCC will cease to compile scalar values management logic, due to absence of SSE/AVX instructions also triggered by `-mavx512f`. This is something still to be fixed.

A more complete suite lives in `test-knc/` (`make` there with the installed compiler on PATH). Run each binary with `micnativeloadex` against a booted card (`micctrl status` / `/dev/mic0`):

- `reduce_mul` — AVX-512 vector product vs scalar (`-0.004276 vs -0.004276`)
- `scalar` — baseline K1OM codegen (`338350.000000`)
- `cpp` — C++11 frontend (`6`)
- `swizzle` — `_mm512_swizzle_pd` CDAB lane swap (`2 1 4 3 6 5 8 7`)
- `smoke` — add/mul/fmadd/store arithmetic (`8 8 28.125 26.28125 60.5 84.5 84.5 162`)

The K1OM ISA implements only a subset of AVX-512 at runtime, so the tests are written to stay within it: mask-producing compares (`vcmppd` → k), the mask interleave `kunpckbw` (not a K1OM instruction), GPR→zmm broadcasts, and the scalar int↔double converts all fault or are absent on K1OM and are therefore omitted. The SDK's binutils 2.22.52 also lacks a few encodings (e.g. `vmovupd`, `vcvttsd2si`), which the rewritten sources avoid; the validated 2.30 as/ld encode the full K1OM set byte-for-byte against the SDK `as`.