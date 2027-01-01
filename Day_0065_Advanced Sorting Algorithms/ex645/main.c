#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool combine(const int *a,size_t n,const int *b,size_t m,int *out,size_t cap){
    if(n>cap || m>cap-n) return false;
    size_t i=0,j=0,k=0;
    while(i<n && j<m) out[k++]=a[i]<=b[j]?a[i++]:b[j++];
    while(i<n) out[k++]=a[i++];
    while(j<m) out[k++]=b[j++];
    return true;
}

int main(void){
    int a[]={1,3,5,7},b[]={0,2,4,6};unsigned cases=0;
    for(size_t n=0;n<=4;++n) for(size_t m=0;m<=4;++m){int out[8]={0};assert(combine(a,n,b,m,out,8));size_t k=0;
        for(int v=0;v<8;++v) if((v%2 && (size_t)(v/2)<n)||(!(v%2)&&(size_t)(v/2)<m)) assert(out[k++]==v);
        assert(k==n+m);++cases;
    }int out=42;assert(!combine(a,4,b,4,&out,1)&&out==42);
    printf("%u stream combinations and capacity rejection verified.\n",cases);return 0;
}
