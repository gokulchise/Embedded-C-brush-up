/* Exercise 775: Sliding-window minimum with monotonic deque */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8,K=3};static void windows(const int *a,int *out){size_t q[N],h=0,t=0;for(size_t i=0;i<N;++i){while(h<t&&q[h]+K<=i)++h;while(h<t&&a[q[t-1]]>=a[i])--t;q[t++]=i;if(i+1>=K)out[i+1-K]=a[q[h]];}}
int main(void){for(unsigned s=0;s<6561;++s){int a[N],out[N-K+1];unsigned x=s;for(size_t i=0;i<N;++i){a[i]=(int)(x%3);x/=3;}windows(a,out);for(size_t i=0;i<=N-K;++i){int m=a[i];for(size_t j=i+1;j<i+K;++j)if(a[j]<m)m=a[j];assert(out[i]==m);}}puts("6561 arrays; 39366 window minima: PASS");return 0;}
