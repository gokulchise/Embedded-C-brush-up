#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static uint8_t crc(const uint8_t *p,size_t n){unsigned c=0;for(size_t i=0;i<n;++i){c^=p[i];for(unsigned j=0;j<8;++j)c=((c<<1)^((c&128U)?7U:0U))&255U;}return (uint8_t)c;}
static bool encode(uint16_t period,uint8_t p[6]){if(period<10||period>1000)return false;p[0]=0xA5;p[1]=1;p[2]=(uint8_t)(period>>8);p[3]=(uint8_t)period;p[4]=crc(p,4);p[5]=0;return true;}
static bool decode(const uint8_t *p,size_t n,uint16_t *out){if(!p||!out||n!=6||p[0]!=0xA5||p[1]!=1||p[4]!=crc(p,4)||p[5]!=0)return false;uint16_t v=(uint16_t)(((unsigned)p[2]<<8)|p[3]);if(v<10||v>1000)return false;*out=v;return true;}
int main(void){uint8_t p[6];uint16_t v=0;CHECK(encode(200,p)&&decode(p,6,&v)&&v==200);for(size_t i=0;i<6;++i)printf("%02X ",(unsigned)p[i]);puts("");for(size_t i=0;i<6;++i)for(unsigned j=0;j<8;++j){p[i]^=(uint8_t)(1U<<j);CHECK(!decode(p,6,&v)&&v==200);p[i]^=(uint8_t)(1U<<j);}puts("48 single-bit corruptions rejected: PASS");}
