#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>
static bool format(char *out,size_t cap,const char *fmt,...){char tmp[64];if(!out||!cap||!fmt)return false;va_list a,b;va_start(a,fmt);va_copy(b,a);int n=vsnprintf(NULL,0,fmt,a);va_end(a);if(n<0||(size_t)n>=cap||(size_t)n>=sizeof tmp){va_end(b);return false;}int m=vsnprintf(tmp,sizeof tmp,fmt,b);va_end(b);if(m!=n)return false;memcpy(out,tmp,(size_t)n+1);return true;}
int main(void){char out[16]="OLD";assert(format(out,sizeof out,"%s=%d","TEMP",365));assert(!format(out,5,"%s=%d","TEMP",400));assert(strcmp(out,"TEMP=365")==0);printf("%s; two-pass rollback: PASS\n",out);}
