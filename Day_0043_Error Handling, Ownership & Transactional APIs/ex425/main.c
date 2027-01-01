#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static bool decode(const uint8_t *p,size_t n,uint16_t *lo,uint16_t *hi){if(!p||n!=4||!lo||!hi||lo==hi)return false;uint16_t a=(uint16_t)(((uint32_t)p[0]<<8)|p[1]),b=(uint16_t)(((uint32_t)p[2]<<8)|p[3]);if(a>b)return false;*lo=a;*hi=b;return true;}
int main(void){uint16_t a=11,b=22;uint8_t good[]={0,100,1,244},bad[]={1,244,0,100};CHECK(!decode(bad,4,&a,&b)&&a==11&&b==22);CHECK(!decode(good,3,&a,&b)&&a==11&&b==22);CHECK(!decode(good,4,&a,&a)&&a==11);CHECK(decode(good,4,&a,&b)&&a==100&&b==500);printf("Low=%u high=%u; multi-output rollback: PASS\n",(unsigned)a,(unsigned)b);}
