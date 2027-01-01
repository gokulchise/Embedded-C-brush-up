/* Exercise 765: Minimum sampling points for closed intervals */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct{int l,r;} Span;
static size_t points(Span *a,size_t n,int *out){for(size_t i=1;i<n;++i){Span x=a[i];size_t j=i;while(j&&a[j-1].r>x.r){a[j]=a[j-1];--j;}a[j]=x;}size_t k=0;for(size_t i=0;i<n;++i)if(!k||out[k-1]<a[i].l)out[k++]=a[i].r;return k;}
int main(void){Span a[]={{1,3},{2,4},{4,6},{6,8}};int p[4];size_t n=points(a,4,p);assert(n==2&&p[0]==3&&p[1]==6);for(size_t i=0;i<4;++i){bool hit=false;for(size_t j=0;j<n;++j)if(p[j]>=a[i].l&&p[j]<=a[i].r)hit=true;assert(hit);}puts("Sampling points 3, 6; all intervals hit: PASS");return 0;}
