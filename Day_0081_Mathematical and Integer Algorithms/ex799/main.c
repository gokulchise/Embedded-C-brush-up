#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool prime(uint32_t n){if(n<2)return false;if(n%2==0)return n==2;for(uint32_t d=3;d<=n/d;d+=2)if(n%d==0)return false;return true;}
int main(void){unsigned count=0;for(uint32_t n=0;n<=4096;n++){bool ref=n>=2;for(uint32_t d=2;d<n;d++)if(n%d==0){ref=false;break;}assert(prime(n)==ref);if(ref)count++;}assert(!prime(UINT32_MAX));assert(prime(UINT32_C(4294967291)));printf("4097 small integers; %u primes; 32-bit limits: PASS\n",count);}
