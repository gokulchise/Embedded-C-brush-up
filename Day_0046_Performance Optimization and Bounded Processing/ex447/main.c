#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static size_t scan(const uint16_t *a,size_t n,uint16_t limit,size_t *work){
    *work=0; for(size_t i=0;i<n;++i){ ++*work; if(a[i]>limit)return i; } return n;
}
int main(void){
    const uint16_t a[]={900,100,200,800}; size_t w;
    CHECK(scan(a,4,850,&w)==0 && w==1); printf("First match: %zu comparison\n",w);
    CHECK(scan(a+1,3,700,&w)==2 && w==3); printf("Last match: %zu comparisons\n",w);
    CHECK(scan(a,4,900,&w)==4 && w==4); printf("Absent: %zu comparisons\n",w);
    CHECK(scan(NULL,0,0,&w)==0 && w==0); puts("Early exit and worst-case work: PASS");
}
