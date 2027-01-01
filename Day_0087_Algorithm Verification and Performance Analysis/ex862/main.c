#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Guard-byte verification */
static bool copy(uint8_t *d,size_t cap,const uint8_t *s,size_t n){if(!d||!s||n>cap)return false;memcpy(d,s,n);return true;}

int main(void)
{
uint8_t src[8]={1,2,3,4,5,6,7,8};unsigned cases=0;for(size_t c=0;c<=8;c++)for(size_t n=0;n<=8;n++){uint8_t a[10];memset(a,0xA5,sizeof a);assert(copy(a+1,c,src,n)==(n<=c));for(size_t i=0;i<10;i++)assert(a[i]==(n<=c&&i>0&&i<=n?src[i-1]:0xA5));++cases;}printf("%u copy/guard cases: PASS\n",cases);
return 0;
}
