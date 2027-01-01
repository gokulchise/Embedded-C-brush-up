#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(uint32_t a=0;a<32;++a)for(uint32_t l=0;l<32;++l){Sample s={123,UINT32_MAX-8,true};uint16_t v=9;assert(latest(&s,s.stamp+a,l,&v)==(a<=l));assert(v==(a<=l?123:9));}puts("1024 freshness checks across rollover: PASS");}
