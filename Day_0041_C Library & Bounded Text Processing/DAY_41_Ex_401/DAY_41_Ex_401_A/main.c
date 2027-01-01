#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#include <math.h>
#include <errno.h>
#include <locale.h>
static bool digit(char c){return c>='0'&&c<='9';}
static bool parse(const char *p,size_t n,double *out){char buf[64];if(!p||!out||!n||n>=sizeof buf)return false;size_t i=0,k=0;if(p[i]=='+'||p[i]=='-')++i;while(i<n&&digit(p[i])){++i;++k;}if(i<n&&p[i]=='.'){++i;while(i<n&&digit(p[i])){++i;++k;}}if(!k)return false;if(i<n&&(p[i]=='e'||p[i]=='E')){++i;if(i<n&&(p[i]=='+'||p[i]=='-'))++i;size_t start=i;while(i<n&&digit(p[i]))++i;if(i==start)return false;}if(i!=n)return false;memcpy(buf,p,n);buf[n]=0;errno=0;char *end;double x=strtod(buf,&end);if(errno==ERANGE||end!=buf+n||!isfinite(x))return false;*out=x;return true;}
int main(void){assert(setlocale(LC_NUMERIC,"C"));double x=0;assert(parse("-36.5e0",7,&x)&&x==-36.5);assert(!parse("nan",3,&x)&&!parse("inf",3,&x)&&!parse("1e999",5,&x)&&!parse("0x1p2",5,&x)&&!parse(" 1",2,&x)&&!parse("1e",2,&x));assert(x==-36.5);printf("Value=%.1f; finite decimal grammar: PASS\n",x);}
