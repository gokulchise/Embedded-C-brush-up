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
static void sort(int *a,size_t n){
    while(n>1){
        Range r=partition(a,n,a[n/2]);
        if(r.lo<n-r.hi){sort(a,r.lo);a+=r.hi;n-=r.hi;}
        else {sort(a+r.hi,n-r.hi);n=r.lo;}
    }
}

int main(void)
{
    unsigned cases=0, count=1;
    for(size_t n=0;n<=8;++n,count*=3U){
        for(unsigned h=0;h<count;++h){
            int a[8]={0}, ref[8]={0}; unsigned x=h;
            for(size_t i=0;i<n;++i){a[i]=(int)(x%3U)-1; x/=3U;}
            memcpy(ref,a,n*sizeof *a);
            qsort(ref,n,sizeof *ref,cmp);
            sort(a,n);
            for(size_t i=0;i<n;++i) assert(a[i]==ref[i]);
            ++cases;
        }
    }
    printf("%u arrays matched qsort.\n",cases);
    return 0;
}
