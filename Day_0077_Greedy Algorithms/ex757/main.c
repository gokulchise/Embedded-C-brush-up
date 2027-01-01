/* Exercise 757: Earliest-finish interval selection */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct { int s,e; unsigned id; } Job;
static unsigned choose(Job *a, size_t n){
 for(size_t i=1;i<n;++i){Job x=a[i];size_t j=i;while(j && a[j-1].e>x.e){a[j]=a[j-1];--j;}a[j]=x;}
 int end=INT_MIN;unsigned mask=0;for(size_t i=0;i<n;++i)if(a[i].s>=end){mask|=1U<<a[i].id;end=a[i].e;}return mask;
}
int main(void){Job a[]={{1,4,0},{0,2,1},{2,3,2},{3,5,3}};assert(choose(a,4)==14U);puts("Selected IDs 1, 2, 3: PASS");return 0;}
