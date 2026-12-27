all: reduce_mul swizzle smoke cpp scalar stringop

reduce_mul: reduce_mul.o main_gcc.o
	k1om-mpss-linux-gcc -O3 $^ -o $@

main_gcc.o: main.c
	k1om-mpss-linux-gcc -std=c99 -O3 -c $< -o $@

reduce_mul.o: reduce_mul.s
	k1om-mpss-linux-gcc -O3 -c $< -o $@

reduce_mul.s: reduce_mul.c
	k1om-mpss-linux-gcc -mavx512f -O3 -c $< -o $@ -S

swizzle: swizzle.c
	k1om-mpss-linux-gcc -mavx512f -O3 $< -o $@

smoke: smoke.c
	k1om-mpss-linux-gcc -mavx512f -O3 $< -o $@

cpp: cpp.cc
	k1om-mpss-linux-g++ -std=c++11 -O3 $< -o $@

scalar: scalar.c
	k1om-mpss-linux-gcc -std=c99 -O3 $< -o $@

stringop: stringop.c
	k1om-mpss-linux-gcc -O3 $< -o $@

clean:
	rm -rf reduce_mul swizzle smoke cpp scalar stringop *.s *.o
