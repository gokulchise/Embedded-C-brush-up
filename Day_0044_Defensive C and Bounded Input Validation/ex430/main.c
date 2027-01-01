#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool decode(const uint8_t *p,size_t n,uint16_t *out,size_t cap,size_t *count){if(!p||!out||!count||n<1)return false;size_t k=p[0];if(k>cap||n-1!=k*2)return false;for(size_t i=0;i<k;++i)out[i]=(uint16_t)(((uint32_t)p[1+2*i]<<8)|p[2+2*i]);*count=k;return true;}
int main(void){uint8_t p[]={2,0,100,1,244,0};uint16_t out[2]={0};size_t n=0;CHECK(decode(p,5,out,2,&n)&&n==2&&out[0]==100&&out[1]==500);for(size_t i=0;i<5;++i)CHECK(!decode(p,i,out,2,&n));CHECK(!decode(p,6,out,2,&n));CHECK(!decode(p,5,out,1,&n));CHECK(n==2&&out[0]==100&&out[1]==500);puts("Count=2 values=100,500; exact extent: PASS");}
