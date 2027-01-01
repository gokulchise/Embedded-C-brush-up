#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static void perm(unsigned a[4],unsigned pos,bool seen[256],unsigned *n){if(pos==4){unsigned k=0;for(unsigned i=0;i<4;++i)k=4*k+a[i];assert(!seen[k]);seen[k]=true;++*n;return;}for(unsigned i=pos;i<4;++i){unsigned t=a[i];a[i]=a[pos];a[pos]=t;perm(a,pos+1,seen,n);t=a[i];a[i]=a[pos];a[pos]=t;}}
int main(void){unsigned a[]={0,1,2,3},n=0;bool seen[256]={0};perm(a,0,seen,&n);assert(n==24);for(unsigned i=0;i<4;++i)assert(a[i]==i);puts("24 unique permutations; input restored: PASS");}

