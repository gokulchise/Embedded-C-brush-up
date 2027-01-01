#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

static bool wr(void *p,uint16_t v){*(uint16_t*)p=v;return true;}
static bool fail(void *p,uint16_t v){(void)p;(void)v;return false;}
int main(void){for(unsigned cap=0;cap<=1000;cap+=100)for(unsigned x=0;x<=1000;++x){uint16_t hw=0;Pwm p={(uint16_t)cap,0,wr,&hw};assert(set(&p,(uint16_t)x));assert(hw==(x<cap?x:cap)&&p.applied==hw);p.write=fail;assert(!set(&p,0)&&p.applied==hw);}puts("11011 duty limit cases; failure rollback: PASS");}
