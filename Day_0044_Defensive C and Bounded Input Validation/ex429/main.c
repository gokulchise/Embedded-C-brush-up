#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool lookup(const int *a,size_t n,int64_t index,int *out){if(!a||!out||index<0||(uintmax_t)index>=n)return false;*out=a[(size_t)index];return true;}
int main(void){int a[]={100,200,300},out=0;CHECK(lookup(a,3,2,&out)&&out==300);CHECK(!lookup(a,3,-1,&out)&&out==300);CHECK(!lookup(a,3,INT64_MAX,&out));CHECK(!lookup(a,3,3,&out));CHECK(!lookup(a,0,0,&out));printf("Value=%d; signed index checks: PASS\n",out);}
