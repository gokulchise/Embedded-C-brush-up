/* Exercise 663: Monotonic stack for next greater value */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static void next_greater(const int *a,size_t n,size_t *out){size_t st[8],top=0;assert(n<=8);for(size_t i=0;i<n;++i){out[i]=n;while(top&&a[st[top-1]]<a[i])out[st[--top]]=i;st[top++]=i;}}
int main(void){for(unsigned h=0;h<6561U;++h){int a[8];size_t out[8];unsigned d=h;for(size_t i=0;i<8;++i){a[i]=(int)(d%3U);d/=3U;}next_greater(a,8,out);for(size_t i=0;i<8;++i){size_t j=i+1;while(j<8&&a[j]<=a[i])++j;assert(out[i]==j);}}puts("6561 arrays; next-greater oracle: PASS");}
