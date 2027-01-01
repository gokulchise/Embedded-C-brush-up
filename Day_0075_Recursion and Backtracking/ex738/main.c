#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned gcd(unsigned a,unsigned b){return b?gcd(b,a%b):a;}
static unsigned ref(unsigned a,unsigned b){if(!a)return b;if(!b)return a;while(a!=b){if(a>b)a-=b;else b-=a;}return a;}
int main(void){for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b)assert(gcd(a,b)==ref(a,b));printf("GCD(84,30)=%u; 65536 pairs: PASS\n",gcd(84,30));}

