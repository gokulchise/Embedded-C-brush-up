#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool program(uint8_t *dst,const uint8_t *src,size_t n){for(size_t i=0;i<n;++i)if((dst[i]&src[i])!=src[i])return false;for(size_t i=0;i<n;++i)dst[i]&=src[i];return true;}
int main(void){uint8_t f[]={255,255,255,255},a[]={0xF0,0xAA,0,0x55},b[]={0,0xFF,0,0};CHECK(program(f,a,4));CHECK(!program(f,b,4)&&memcmp(f,a,4)==0);uint8_t c[]={0xE0,0xA0,0,0x05};CHECK(program(f,c,4)&&memcmp(f,c,4)==0);puts("1-to-0 programming; rejected write preserves bytes: PASS");}
