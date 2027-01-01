#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int cmp(const void *a, const void *b)
{
    int x=*(const int *)a, y=*(const int *)b;
    return (x>y)-(x<y);
}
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
static bool select_k(int *a,size_t n,size_t k,int *out){
    if(k>=n || !out) return false;
    while(n){Range r=partition(a,n,a[n/2]);
        if(k<r.lo) n=r.lo;
        else if(k>=r.hi){a+=r.hi;n-=r.hi;k-=r.hi;}
        else {*out=a[k];return true;}
    }return false;
}

int main(void){
    unsigned cases=0;
    for(unsigned h=0;h<6561U;++h){int r[8],a[8];unsigned x=h;
        for(size_t i=0;i<8;++i){r[i]=(int)(x%3U)-1;x/=3U;}memcpy(a,r,sizeof a);qsort(r,8,sizeof *r,cmp);
        for(size_t k=0;k<8;++k){int out=99;assert(select_k(a,8,k,&out)&&out==r[k]);++cases;}
        int out=99;assert(!select_k(a,8,8,&out)&&out==99);
    }printf("%u order statistics verified.\n",cases);return 0;
}
