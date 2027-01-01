#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
typedef struct{char data[16];size_t n;} Builder;
static bool append(Builder *b,const char *p,size_t n){if(!b||!p||b->n>=sizeof b->data||b->data[b->n]!=0||n>sizeof b->data-b->n-1||memchr(p,0,n))return false;memmove(b->data+b->n,p,n);b->n+=n;b->data[b->n]=0;return true;}
int main(void){Builder b={0};assert(append(&b,"TEMP=",5)&&append(&b,"365",3));assert(!append(&b,"12345678",8));assert(strcmp(b.data,"TEMP=365")==0&&b.n==8);assert(append(&b,b.data,4));assert(strcmp(b.data,"TEMP=365TEMP")==0);printf("%s; failed append preserves state: PASS\n",b.data);}
