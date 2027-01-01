#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static uint64_t fib(unsigned n,uint64_t a[41],bool known[41]){if(!known[n]){a[n]=n<2?n:fib(n-1,a,known)+fib(n-2,a,known);known[n]=true;}return a[n];}
int main(void){for(unsigned n=0;n<=40;++n){uint64_t a[41]={0},x=0,y=1;bool known[41]={0};for(unsigned i=0;i<n;++i){uint64_t t=x+y;x=y;y=t;}assert(fib(n,a,known)==x);}puts("41 Fibonacci values; memoization: PASS");}

