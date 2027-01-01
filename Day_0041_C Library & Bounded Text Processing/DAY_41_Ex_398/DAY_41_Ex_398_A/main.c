#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
typedef struct{const uint8_t *p;size_t n;} Span;
static bool split(Span s,uint8_t delim,Span *a,Span *b){if(!s.p||!s.n||!a||!b||a==b)return false;const uint8_t *d=memchr(s.p,delim,s.n);if(!d)return false;size_t n=(size_t)(d-s.p);*a=(Span){s.p,n};*b=(Span){d+1,s.n-n-1};return true;}
int main(void){uint8_t buf[]={65,0,66,58,67};Span a={0},b={0};assert(split((Span){buf,5},58,&a,&b));assert(a.n==3&&a.p[1]==0&&b.n==1&&b.p[0]==67);assert(!split((Span){buf,5},99,&a,&b)&&a.n==3);printf("Left=%zu Right=%zu; embedded NUL preserved: PASS\n",a.n,b.n);}
