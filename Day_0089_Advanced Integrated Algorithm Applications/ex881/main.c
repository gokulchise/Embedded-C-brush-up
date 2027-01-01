#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Intersection of availability windows */
typedef struct{unsigned l,r;} Span;
static size_t intersect(const Span *a,size_t n,const Span *b,size_t m,Span out[6]){size_t i=0,j=0,k=0;while(i<n&&j<m){unsigned l=a[i].l>b[j].l?a[i].l:b[j].l,r=a[i].r<b[j].r?a[i].r:b[j].r;if(l<r)out[k++]=(Span){l,r};if(a[i].r<b[j].r)++i;else ++j;}return k;}

int main(void)
{
Span a[]={{0,3},{4,6},{8,10}},b[]={{1,4},{5,9},{10,11}},o[6];size_t n=intersect(a,3,b,3,o);assert(n==3);for(unsigned t=0;t<12;t++){bool aa=false,bb=false,cc=false;for(size_t i=0;i<3;i++){aa|=a[i].l<=t&&t<a[i].r;bb|=b[i].l<=t&&t<b[i].r;}for(size_t i=0;i<n;i++)cc|=o[i].l<=t&&t<o[i].r;assert(cc==(aa&&bb));}puts("3 intersections; 12 time points: PASS");
return 0;
}
