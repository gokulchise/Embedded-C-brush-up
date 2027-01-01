#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

enum{N=1024};
static void sieve(bool p[N+1]){for(size_t i=0;i<=N;i++)p[i]=i>=2;for(size_t i=2;i<=N/i;i++)if(p[i])for(size_t j=i*i;j<=N;j+=i)p[j]=false;}
int main(void){bool p[N+1];sieve(p);unsigned n=0;for(size_t i=0;i<=N;i++){bool ref=i>=2;for(size_t j=2;j<i;j++)if(i%j==0){ref=false;break;}assert(p[i]==ref);if(p[i])n++;}assert(n==172);printf("1025 entries; %u primes: PASS\n",n);}
