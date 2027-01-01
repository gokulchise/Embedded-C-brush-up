/* Exercise 772: Fenwick cumulative-frequency selection */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};static void add(unsigned *t,size_t i,unsigned v){for(++i;i<=N;i+=i&(~i+1U))t[i]+=v;}
static size_t select_rank(const unsigned *t,unsigned k){if(!k||k>t[N])return N;size_t i=0;for(size_t step=N;step;step/=2){size_t j=i+step;if(j<=N&&t[j]<k){k-=t[j];i=j;}}return i;}
int main(void){unsigned a[N]={0,2,1,0,4,0,1,2},t[N+1]={0};for(size_t i=0;i<N;++i)add(t,i,a[i]);unsigned k=0;for(size_t i=0;i<N;++i)for(unsigned j=0;j<a[i];++j)assert(select_rank(t,++k)==i);assert(select_rank(t,0)==N&&select_rank(t,k+1)==N);printf("%u cumulative ranks; invalid ranks: PASS\n",k);return 0;}
