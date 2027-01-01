#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool render(const uint8_t *p,size_t n,char *out,size_t cap){static const char hex[]="0123456789ABCDEF";if(!out||(!p&&n)||!cap||n>SIZE_MAX/3||(n&&3*n>cap))return false;size_t j=0;for(size_t i=0;i<n;++i){if(i)out[j++]=' ';out[j++]=hex[p[i]>>4];out[j++]=hex[p[i]&15U];}out[j]='\0';return true;}
int main(void){uint8_t a[]={0,10,27,255};char out[12];CHECK(render(a,4,out,sizeof out));CHECK(strcmp(out,"00 0A 1B FF")==0);CHECK(!render(a,4,out,11)&&strcmp(out,"00 0A 1B FF")==0);CHECK(!render(a,SIZE_MAX,out,sizeof out));puts(out);CHECK(render(NULL,0,out,1)&&!out[0]);puts("Capacity and control-byte rendering: PASS");}
