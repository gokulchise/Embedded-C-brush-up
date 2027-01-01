/* Exercise 659: Constant-time minimum stack */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum { CAP=8 };
typedef struct {int a[CAP],min[CAP];size_t n;} Stack;
static bool push(Stack *s,int v){if(s->n==CAP)return false;size_t i=s->n;s->a[i]=v;s->min[i]=i&&s->min[i-1]<v?s->min[i-1]:v;++s->n;return true;}
static bool minimum(const Stack *s,int *v){if(!s->n||!v)return false;*v=s->min[s->n-1];return true;}
static bool pop(Stack *s,int *v){if(!s->n||!v)return false;*v=s->a[--s->n];return true;}
int main(void){for(unsigned h=0;h<6561U;++h){Stack s={0};unsigned d=h;int m=0,v=0;for(size_t i=0;i<CAP;++i){assert(push(&s,(int)(d%3U)-1));d/=3U;assert(minimum(&s,&m));int ref=s.a[0];for(size_t j=1;j<s.n;++j)if(s.a[j]<ref)ref=s.a[j];assert(m==ref);}assert(!push(&s,7));while(s.n){assert(pop(&s,&v));if(s.n){int ref=s.a[0];for(size_t j=1;j<s.n;++j)if(s.a[j]<ref)ref=s.a[j];assert(minimum(&s,&m)&&m==ref);}}assert(!minimum(&s,&m));}puts("6561 arrays; minimum restoration: PASS");}
