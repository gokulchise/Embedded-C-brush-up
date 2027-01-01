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
static bool counting(int *a,size_t n){
    size_t hist[3]={0};
    for(size_t i=0;i<n;++i){if(a[i]<-1 || a[i]>1) return false; ++hist[a[i]+1];}
    size_t p=0;
    for(size_t k=0;k<3;++k) for(size_t j=0;j<hist[k];++j) a[p++]=(int)k-1;
    return true;
}
static void sort(int *a,size_t n){assert(counting(a,n));int invalid[]={1,2,-1};assert(!counting(invalid,3));assert(invalid[0]==1 && invalid[1]==2 && invalid[2]==-1);}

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
