/* Exercise 768: Prefix XOR interval checksum */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};int main(void){uint8_t a[N]={1,4,7,9,11,2,3,6},p[N+1]={0};for(size_t i=0;i<N;++i)p[i+1]=(uint8_t)(p[i]^a[i]);unsigned cases=0;for(size_t l=0;l<=N;++l)for(size_t r=l;r<=N;++r){uint8_t x=0;for(size_t i=l;i<r;++i)x=(uint8_t)(x^a[i]);assert((uint8_t)(p[r]^p[l])==x);++cases;}printf("%u XOR intervals: PASS\n",cases);return 0;}
