/* Exercise 671: Two-span ring-buffer read view */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=8};typedef struct{uint8_t a[CAP];size_t h,n;}Ring;typedef struct{const uint8_t*p;size_t n;}Span;
static void spans(const Ring*q,Span out[2]){size_t first=q->n<CAP-q->h?q->n:CAP-q->h;out[0]=(Span){q->a+q->h,first};out[1]=(Span){q->a,q->n-first};}
int main(void){for(size_t h=0;h<CAP;++h)for(size_t n=0;n<=CAP;++n){Ring q={.h=h,.n=n};for(size_t i=0;i<CAP;++i)q.a[i]=(uint8_t)i;Span s[2];spans(&q,s);assert(s[0].n+s[1].n==n);size_t j=0;for(size_t k=0;k<2;++k)for(size_t i=0;i<s[k].n;++i)assert(s[k].p[i]==(h+j++)%CAP);assert(j==n);}puts("72 head/length cases; zero-copy spans: PASS");}
