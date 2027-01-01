#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>
static bool parse(const char *s,size_t n,uint32_t *out){char buf[32];if(!s||!out||!n||n>=sizeof buf)return false;for(size_t i=0;i<n;++i)if(s[i]<'0'||s[i]>'9')return false;memcpy(buf,s,n);buf[n]=0;errno=0;char *end;unsigned long x=strtoul(buf,&end,10);if(errno==ERANGE||end!=buf+n||x>UINT32_MAX)return false;*out=(uint32_t)x;return true;}
int main(void){uint32_t x=0;assert(parse("4294967295",10,&x)&&x==UINT32_MAX);assert(!parse("4294967296",10,&x));assert(!parse("-1",2,&x));assert(!parse(" 1",2,&x));assert(!parse("12x",3,&x));assert(!parse("1\0",2,&x));assert(x==UINT32_MAX);printf("Maximum=%" PRIu32 "; strict parsing: PASS\n",x);}
