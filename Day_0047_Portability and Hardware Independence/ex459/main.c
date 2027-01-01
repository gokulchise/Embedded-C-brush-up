#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
int main(void){uint32_t x=UINT32_MAX;int32_t y=INT32_MIN;uint16_t a[4]={0};size_t n=sizeof a;ptrdiff_t delta=&a[3]-a;
    printf("u32=%" PRIu32 " i32=%" PRId32 "\n",x,y);printf("Array size=%zu bytes; distance=%td elements\n",n,delta);
    CHECK(n==4*sizeof a[0]&&delta==3);puts("Portable formatting: PASS");}
