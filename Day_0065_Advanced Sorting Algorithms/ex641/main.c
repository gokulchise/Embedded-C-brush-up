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
static void sift(int *a,size_t n,size_t i){
    while(i<n/2){
        size_t c=2*i+1;
        if(c+1<n && a[c+1]>a[c]) ++c;
        if(a[i]>=a[c]) return;
        swap(&a[i],&a[c]);i=c;
    }
}
static void sort(int *a,size_t n){
    for(size_t i=n/2;i>0;--i) sift(a,n,i-1);
    for(size_t r=n;r>1;--r){swap(a,a+r-1);sift(a,r-1,0);}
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
