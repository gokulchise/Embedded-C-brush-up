/* Exercise 657: Bounded array stack */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum { CAP=4 };
typedef struct { int a[CAP]; size_t n; } Stack;
static bool push(Stack *s,int v){if(s->n==CAP)return false;s->a[s->n++]=v;return true;}
static bool peek(const Stack *s,int *v){if(!s->n||!v)return false;*v=s->a[s->n-1];return true;}
static bool pop(Stack *s,int *v){if(!peek(s,v))return false;--s->n;return true;}
int main(void){Stack s={0};int v=99;assert(!pop(&s,&v)&&v==99);for(int i=1;i<=CAP;++i)assert(push(&s,i));assert(!push(&s,5));assert(peek(&s,&v)&&v==4&&s.n==CAP);for(int i=CAP;i>0;--i){assert(pop(&s,&v)&&v==i);printf("%d ",v);}puts("\nLIFO, overflow and underflow: PASS");}
