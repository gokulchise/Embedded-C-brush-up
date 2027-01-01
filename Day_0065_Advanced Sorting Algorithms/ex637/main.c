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
static void merge(int *a,int *tmp,size_t l,size_t m,size_t r)
{
    size_t i=l,j=m,k=l;
    while(i<m && j<r) tmp[k++]=a[i]<=a[j]?a[i++]:a[j++];
    while(i<m) tmp[k++]=a[i++];
    while(j<r) tmp[k++]=a[j++];
    memcpy(a+l,tmp+l,(r-l)*sizeof *a);
}
static void split(int *a,int *tmp,size_t l,size_t r){
    if(r-l<2) return;
    size_t m=l+(r-l)/2;
    split(a,tmp,l,m); split(a,tmp,m,r); merge(a,tmp,l,m,r);
}
static void sort(int *a,size_t n){int tmp[8]; assert(n<=8); split(a,tmp,0,n);}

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
