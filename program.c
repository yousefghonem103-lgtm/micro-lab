/*
 * program.c -- example code taken directly from the course slides
 * CS:APP Chapter 3 (CMU 15-213 lectures 05, 06 and 07).
 *
 * The functions below are copied from the slides exactly as written.
 * Only main() is new: it calls each function once so the program runs.
 *
 *   Lecture 05  Machine-Level Programming I: Basics
 *     swap          moves, operands, simple addressing modes   (slide 28)
 *     arith         leaq, salq, imulq, arithmetic expressions  (slide 42)
 *
 *   Lecture 06  Machine-Level Programming II: Control
 *     gt            condition codes, cmpq / setg / movzbl      (slide 9)
 *     absdiff       conditional branches (jump or cmov)        (slides 12, 16)
 *
 *   Lecture 07  Machine-Level Programming III: Procedures
 *     mult2         passing data: arguments and return value  (slide 8)
 *     multstore     passing control: call / ret, saving %rbx   (slide 8)
 *     incr          passing data through a pointer             (slide 33)
 *     call_incr     stack frame, local data, call / ret        (slide 34)
 *     call_incr2    callee-saved register %rbx                 (slide 43)
 *     pcount_r      recursion, callee-saved register %rbx      (slide 46)
 *
 * Build and GDB instructions: see README.md
 */

#include <stdio.h>
#include <stdlib.h>

/* ---- Lecture 05, slide 28 ---- */
void swap
	(long *xp, long *yp)
{
	long t0 = *xp;
	long t1 = *yp;
	*xp = t1;
	*yp = t0;
}

/* ---- Lecture 05, slide 42 ---- */
long arith
	(long x, long y, long z)
{
	long t1 = x+y;
	long t2 = z+t1;
	long t3 = x+4;
	long t4 = y * 48;
	long t5 = t3 + t4;
	long rval = t2 * t5;
	return rval;
}

/* ---- Lecture 06, slide 9 ---- */
int gt (long x, long y)
{
	return x > y;
}

/* ---- Lecture 06, slide 12 ---- */
long absdiff
	(long x, long y)
{
	long result;
	if (x > y)
		result = x-y;
	else
		result = y-x;
	return result;
}

/* ---- Lecture 07, slide 8 ---- */
long mult2
	(long a, long b)
{
	long s = a * b;
	return s;
}

/* ---- Lecture 07, slide 8 ---- */
void multstore
	(long x, long y, long *dest)
{
	long t = mult2(x, y);
	*dest = t;
}

/* ---- Lecture 07, slide 33 ---- */
long incr(long *p, long val) {
	long x = *p;
	long y = x + val;
	*p = y;
	return x;
}

/* ---- Lecture 07, slide 34 ---- */
long call_incr() {
	long v1 = 15213;
	long v2 = incr(&v1, 3000);
	return v1+v2;
}

/* ---- Lecture 07, slide 43 ---- */
long call_incr2(long x) {
	long v1 = 15213;
	long v2 = incr(&v1, 3000);
	return x+v2;
}

/* ---- Lecture 07, slide 46 ---- */
/* Recursive popcount */
long pcount_r(unsigned long x) {
	if (x == 0)
		return 0;
	else
		return (x & 1)
			+ pcount_r(x >> 1);
}

/* ---- main: NOT from the slides; it only calls the functions above ---- */
int main(int argc, char *argv[])
{
	long n = 5;
	if (argc > 1)
		n = strtol(argv[1], NULL, 10);

	long a = n, b = n + 10;
	swap(&a, &b);
	printf("swap(&a,&b)     : a=%ld b=%ld\n", a, b);
	printf("arith(n,3,2)    : %ld\n", arith(n, 3, 2));
	printf("gt(n,3)         : %d\n", gt(n, 3));
	printf("absdiff(n,10)   : %ld\n", absdiff(n, 10));
	long dest = 0;
	multstore(n, 7, &dest);
	printf("multstore(n,7,&d): %ld\n", dest);
	printf("call_incr()     : %ld\n", call_incr());
	printf("call_incr2(n)   : %ld\n", call_incr2(n));
	printf("pcount_r(255)   : %ld\n", pcount_r(255));

	return 0;
}
