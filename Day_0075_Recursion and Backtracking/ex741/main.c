#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool solve(const unsigned *a,size_t n,unsigned t){if(!t)return true;if(!n)return false;return (a[0]<=t&&solve(a+1,n-1,t-a[0]))||solve(a+1,n-1,t);}
int main(void){const unsigned a[]={1,3,4,7,9,12,18,22};for(unsigned t=0;t<=80;++t){bool e=false;for(unsigned m=0;m<256;++m){unsigned s=0;for(unsigned i=0;i<8;++i)if(m&(1U<<i))s+=a[i];if(s==t)e=true;}assert(solve(a,8,t)==e);}puts("81 targets compared with exhaustive subsets: PASS");}

