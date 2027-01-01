#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {uint32_t generation;bool armed;} Timer;
static bool arm(Timer *t,uint32_t *token){if(!t||!token||t->generation==UINT32_MAX)return false;*token=++t->generation;t->armed=true;return true;}
static bool complete(Timer *t,uint32_t token){if(!t->armed||token!=t->generation)return false;t->armed=false;return true;}
int main(void){Timer t={0};uint32_t a,b;CHECK(arm(&t,&a));t.armed=false;CHECK(!complete(&t,a));CHECK(arm(&t,&b));CHECK(!complete(&t,a)&&t.armed);CHECK(complete(&t,b));CHECK(!complete(&t,b));t.generation=UINT32_MAX;CHECK(!arm(&t,&a));puts("Stale, duplicate and exhausted tokens: PASS");}
