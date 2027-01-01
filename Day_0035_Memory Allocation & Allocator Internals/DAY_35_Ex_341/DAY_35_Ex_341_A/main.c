#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {int32_t value;} Sample;
typedef struct {Sample slots[4];uint8_t used;} Pool;
static bool allocate(Pool *p,unsigned *out){if(!p || !out)return false;for(unsigned i=0;i<4;++i){uint8_t bit=(uint8_t)(1U<<i);if(!(p->used&bit)){p->used|=bit;p->slots[i]=(Sample){0};*out=i;return true;}}return false;}
static Sample *get(Pool *p,unsigned id){return p && id<4U && (p->used&(1U<<id))? &p->slots[id]:NULL;}
static bool release(Pool *p,unsigned id){if(!get(p,id))return false;p->used=(uint8_t)(p->used&~(1U<<id));return true;}
int main(void){Pool p={0};unsigned id[4],extra=99;for(unsigned i=0;i<4;++i){assert(allocate(&p,&id[i]));get(&p,id[i])->value=(int32_t)i;}assert(!allocate(&p,&extra)&&extra==99);assert(release(&p,id[1]));assert(!release(&p,id[1]));assert(allocate(&p,&extra)&&extra==id[1]);assert(get(&p,extra)->value==0);puts("4 slots: full, release, reuse and double-release: PASS");}

