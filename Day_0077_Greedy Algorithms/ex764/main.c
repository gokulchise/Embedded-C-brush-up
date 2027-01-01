/* Exercise 764: Minimum interval coverage */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct{int l,r;} Span;
static int cover(const Span *a,size_t n,int goal){int pos=0,count=0;while(pos<goal){int far=pos;for(size_t i=0;i<n;++i)if(a[i].l<=pos&&a[i].r>far)far=a[i].r;if(far==pos)return -1;pos=far;++count;}return count;}
int main(void){Span a[]={{0,2},{0,3},{2,5},{3,6},{5,9}};assert(cover(a,5,9)==3);assert(cover(a,5,10)==-1);assert(cover(a,5,0)==0);puts("Target 9: 3 spans; gap and empty target: PASS");return 0;}
