/* Exercise 662: Bounded configuration undo history */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct {unsigned value,history[4];size_t n;} Config;
static bool set(Config *c,unsigned v){if(v>1000||c->n==4)return false;c->history[c->n++]=c->value;c->value=v;return true;}
static bool undo(Config *c){if(!c->n)return false;c->value=c->history[--c->n];return true;}
int main(void){Config c={.value=100};for(unsigned i=2;i<=5;++i)assert(set(&c,i*100U));assert(!set(&c,600)&&c.value==500);for(unsigned i=4;i>0;--i){assert(undo(&c)&&c.value==i*100U);printf("%u ",c.value);}assert(!undo(&c)&&!set(&c,1001));puts("\nBounded undo history: PASS");}
