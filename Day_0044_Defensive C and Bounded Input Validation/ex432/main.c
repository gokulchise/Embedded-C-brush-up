#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool walk(const size_t *next,size_t n,size_t start,size_t *out){if(!next||!out)return false;size_t steps=0;while(start!=SIZE_MAX){if(start>=n||steps>=n)return false;start=next[start];++steps;}*out=steps;return true;}
int main(void){size_t a[]={1,2,SIZE_MAX},n=0;CHECK(walk(a,3,0,&n)&&n==3);a[2]=0;CHECK(!walk(a,3,0,&n)&&n==3);a[2]=9;CHECK(!walk(a,3,0,&n));CHECK(walk(a,3,SIZE_MAX,&n)&&n==0);puts("3-node chain; cycle and invalid index: PASS");}
