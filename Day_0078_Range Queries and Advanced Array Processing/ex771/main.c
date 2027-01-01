/* Exercise 771: Fenwick tree point update and range sum */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};static void add(int64_t *t,size_t i,int v){for(++i;i<=N;i+=i&(~i+1U))t[i]+=v;}
static int64_t prefix(const int64_t *t,size_t r){int64_t s=0;for(;r;r-=r&(~r+1U))s+=t[r];return s;}
int main(void){int64_t t[N+1]={0},a[N]={0};unsigned c=0;for(size_t step=0;step<32;++step){size_t i=step%N;int v=(int)step-12;add(t,i,v);a[i]+=v;for(size_t l=0;l<=N;++l)for(size_t r=l;r<=N;++r){int64_t s=0;for(size_t j=l;j<r;++j)s+=a[j];assert(prefix(t,r)-prefix(t,l)==s);++c;}}printf("%u dynamic range sums: PASS\n",c);return 0;}
