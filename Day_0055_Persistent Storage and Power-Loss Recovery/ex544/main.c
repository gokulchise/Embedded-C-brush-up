#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{bool erased,committed;unsigned gen,value;} Page;
static unsigned boot(const Page p[2]){if(p[1].committed&&(!p[0].committed||p[1].gen>p[0].gen))return p[1].value;return p[0].committed?p[0].value:0;}
static void gc(Page p[2],unsigned cut){if(cut==0)return;p[1]=(Page){false,false,p[0].gen+1U,p[0].value};if(cut==1)return;CHECK(p[1].value==p[0].value);p[1].committed=true;if(cut==2)return;p[0]=(Page){.erased=true};}
int main(void){for(unsigned cut=0;cut<=3;++cut){Page p[2]={{false,true,1,365},{.erased=true}};gc(p,cut);CHECK(boot(p)==365);}puts("All four GC cut points preserve committed value: PASS");}
