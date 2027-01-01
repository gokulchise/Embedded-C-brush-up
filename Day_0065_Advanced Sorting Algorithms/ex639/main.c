#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void swap(int *a,int *b){int t=*a;*a=*b;*b=t;}
typedef struct {size_t lo,hi;} Range;
static Range partition(int *a,size_t n,int pivot){
    size_t l=0,i=0,r=n;
    while(i<r){
        if(a[i]<pivot) swap(&a[l++],&a[i++]);
        else if(a[i]>pivot) swap(&a[i],&a[--r]);
        else ++i;
    }
    return (Range){l,r};
}

int main(void){
    unsigned cases=0;
    for(unsigned h=0;h<6561U;++h){
        int a[8], before[3]={0}, after[3]={0}; unsigned x=h;
        for(size_t i=0;i<8;++i){a[i]=(int)(x%3U)-1; x/=3U; ++before[a[i]+1];}
        Range r=partition(a,8,0);
        for(size_t i=0;i<8;++i){assert(i<r.lo?a[i]<0:i<r.hi?a[i]==0:a[i]>0); ++after[a[i]+1];}
        for(size_t i=0;i<3;++i) assert(before[i]==after[i]);
        ++cases;
    }
    printf("%u partitions verified.\n",cases);return 0;
}
