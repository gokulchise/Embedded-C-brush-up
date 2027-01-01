#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Adaptive lossless telemetry codec */
static size_t encode(const uint8_t *a,size_t n,uint8_t out[9]){if(!n||n>8)return 0;uint8_t t[17]={1};size_t k=1;for(size_t i=0;i<n;){size_t j=i+1;while(j<n&&a[j]==a[i])++j;t[k++]=(uint8_t)(j-i);t[k++]=a[i];i=j;}if(k<n+1){memcpy(out,t,k);return k;}out[0]=0;memcpy(out+1,a,n);return n+1;}
static size_t decode(const uint8_t *a,size_t n,uint8_t out[8]){if(n<2||n>9)return 0;if(a[0]==0){memcpy(out,a+1,n-1);return n-1;}if(a[0]!=1||n%2==0)return 0;uint8_t t[8];size_t k=0;for(size_t i=1;i<n;i+=2){size_t c=a[i];if(!c||c>8-k)return 0;memset(t+k,a[i+1],c);k+=c;}memcpy(out,t,k);return k;}

int main(void)
{
for(unsigned m=0;m<6561;m++){unsigned x=m;uint8_t a[8],b[9],c[8];for(size_t i=0;i<8;i++){a[i]=(uint8_t)(x%3);x/=3;}size_t n=encode(a,8,b);assert(n<=9&&decode(b,n,c)==8&&!memcmp(a,c,8));}uint8_t bad[]={1,9,0},o[8]={99};assert(!decode(bad,3,o)&&o[0]==99);puts("6561 codec round-trips; malformed rollback: PASS");
return 0;
}
