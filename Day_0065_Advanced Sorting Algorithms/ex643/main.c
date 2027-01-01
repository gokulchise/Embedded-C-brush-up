#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int cmp(const void *a,const void *b){uint32_t x=*(const uint32_t *)a,y=*(const uint32_t *)b;return (x>y)-(x<y);}
static void sort(uint32_t *a,size_t n){
    uint32_t tmp[8]; assert(n<=8);
    for(unsigned shift=0;shift<32;shift+=8){
        size_t count[256]={0},pos=0;
        for(size_t i=0;i<n;++i) ++count[(a[i]>>shift)&255U];
        for(size_t i=0;i<256;++i){size_t c=count[i];count[i]=pos;pos+=c;}
        for(size_t i=0;i<n;++i) tmp[count[(a[i]>>shift)&255U]++]=a[i];
        memcpy(a,tmp,n*sizeof *a);
    }
}

int main(void){
    uint32_t x=123U;
    for(unsigned t=0;t<2000;++t){
        uint32_t a[8],r[8];
        for(size_t i=0;i<8;++i){x=x*UINT32_C(1664525)+UINT32_C(1013904223);a[i]=x;}
        a[0]=UINT32_MAX;a[1]=0;a[2]=a[3];memcpy(r,a,sizeof a);sort(a,8);qsort(r,8,sizeof *r,cmp);
        for(size_t i=0;i<8;++i) assert(a[i]==r[i]);
    }
    puts("2000 radix arrays matched qsort.");return 0;
}
