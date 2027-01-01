#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {unsigned index;uint32_t generation;} Handle;
typedef struct {bool live;uint32_t generation;int value;} Slot;
typedef struct {Slot s[2];} Registry;
static bool valid(const Registry *r,Handle h){return h.index<2&&r->s[h.index].live&&r->s[h.index].generation==h.generation;}
static bool reserve(Registry *r,Handle *out){for(unsigned i=0;i<2;i++){Slot *s=&r->s[i];if(!s->live&&s->generation<UINT32_MAX){++s->generation;s->live=true;s->value=0;*out=(Handle){i,s->generation};return true;}}return false;}
static bool release(Registry *r,Handle h){if(!valid(r,h))return false;r->s[h.index].live=false;return true;}
int main(void){Registry r={0};Handle a,b,c;CHECK(reserve(&r,&a)&&reserve(&r,&b));CHECK(!reserve(&r,&c));CHECK(release(&r,a)&&reserve(&r,&c));CHECK(c.index==a.index&&c.generation!=a.generation);CHECK(!release(&r,a)&&valid(&r,c));CHECK(release(&r,c));r.s[c.index].generation=UINT32_MAX;CHECK(!reserve(&r,&a));puts("Full registry, stale handle, exhaustion: PASS");}
