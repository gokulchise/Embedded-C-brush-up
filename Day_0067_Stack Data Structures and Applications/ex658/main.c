/* Exercise 658: Two stacks sharing one array */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum { CAP=6 };
typedef struct { int a[CAP]; size_t left,right; } Dual;
static bool push(Dual *s,bool right,int v){if(s->left==s->right)return false;if(right)s->a[--s->right]=v;else s->a[s->left++]=v;return true;}
static bool pop(Dual *s,bool right,int *v){if(!v)return false;if(right){if(s->right==CAP)return false;*v=s->a[s->right++];}else{if(!s->left)return false;*v=s->a[--s->left];}return true;}
int main(void){for(int k=0;k<=CAP;++k){Dual s={.right=CAP};int v=77;for(int i=0;i<k;++i)assert(push(&s,false,i));for(int i=k;i<CAP;++i)assert(push(&s,true,i));assert(!push(&s,false,8)&&!push(&s,true,8));for(int i=CAP;i>k;--i)assert(pop(&s,true,&v)&&v==i-1);for(int i=k;i>0;--i)assert(pop(&s,false,&v)&&v==i-1);assert(!pop(&s,true,&v)&&!pop(&s,false,&v));}puts("7 capacity splits; collision and LIFO: PASS");}
