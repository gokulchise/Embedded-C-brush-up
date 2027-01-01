#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

static bool wr(void *p,uint8_t v){*(uint8_t*)p=v;return true;}
static bool fail(void *p,uint8_t v){(void)p;(void)v;return false;}
int main(void){unsigned cases=0;for(unsigned a=0;a<16;++a)for(unsigned m=0;m<16;++m)for(unsigned v=0;v<16;++v){uint8_t hw=(uint8_t)a;Bank b={(uint8_t)a,wr,&hw};bool ok=(v&~m)==0;assert(update(&b,(uint8_t)m,(uint8_t)v)==ok);assert(b.value==(ok?((a&~m)|v):a)&&hw==b.value);++cases;}
uint8_t hw=3;Bank b={3,fail,&hw};assert(!update(&b,1,0)&&b.value==3&&hw==3);puts("4096 masked bank cases; failed write: PASS");}
