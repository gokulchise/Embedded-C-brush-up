#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static uint64_t sum(const uint16_t *a,size_t n){if(!n)return 0;if(n==1)return a[0];size_t m=n/2;return sum(a,m)+sum(a+m,n-m);}
int main(void){uint16_t a[128];for(size_t i=0;i<128;++i)a[i]=(uint16_t)(65535U-i);uint64_t e=0;for(size_t n=0;n<=128;++n){assert(sum(a,n)==e);if(n<128)e+=a[n];}printf("129 block sizes; sum=%llu: PASS\n",(unsigned long long)e);}

