#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {uint32_t tick;uint16_t mv;unsigned id;} Record;
static bool sort_records(Record *a,size_t n){
    if(n>8 || (!a && n)) return false;
    Record tmp[8];
    for(size_t w=1;w<n;w*=2){
        for(size_t l=0;l<n;l+=2*w){size_t m=l+w<n?l+w:n,r=l+2*w<n?l+2*w:n,i=l,j=m,k=l;
            while(i<m && j<r) tmp[k++]=a[i].tick<=a[j].tick?a[i++]:a[j++];
            while(i<m) tmp[k++]=a[i++];
            while(j<r) tmp[k++]=a[j++];
        }
        memcpy(a,tmp,n*sizeof *a);
    }return true;
}

int main(void){
    unsigned cases=0,count=1;
    for(size_t n=0;n<=8;++n,count*=3U) for(unsigned h=0;h<count;++h){
        Record a[8],r[8];unsigned x=h;
        for(size_t i=0;i<n;++i){a[i]=(Record){x%3U,(uint16_t)(100U+i),(unsigned)i};x/=3U;}
        memcpy(r,a,n*sizeof *a);assert(sort_records(a,n));size_t p=0;
        for(uint32_t t=0;t<3;++t) for(size_t i=0;i<n;++i) if(r[i].tick==t){assert(a[p].id==r[i].id&&a[p].mv==r[i].mv&&a[p].tick==t);++p;}
        assert(p==n);++cases;
    }Record a={0};assert(!sort_records(&a,9));assert(sort_records(NULL,0));
    printf("%u stable record arrays verified.\n",cases);return 0;
}
