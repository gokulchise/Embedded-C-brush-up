#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool field(unsigned pos,unsigned w,uint32_t *m){if(pos>=32U||w==0U||w>32U-pos)return false;*m=(uint32_t)((UINT64_C(1)<<w)-1U);return true;}
static bool get(uint32_t r,unsigned p,unsigned w,uint32_t *out){uint32_t m;if(!out||!field(p,w,&m))return false;*out=(r>>p)&m;return true;}
static bool set(uint32_t *r,unsigned p,unsigned w,uint32_t v){uint32_t m;if(!r||!field(p,w,&m)||v>m)return false;*r=(*r&~(m<<p))|(v<<p);return true;}
int main(void){uint32_t r=0xA5A50003U,v;CHECK(set(&r,4,4,11)&&r==0xA5A500B3U);CHECK(get(r,4,4,&v)&&v==11);printf("Register=0x%08" PRIX32 "\n",r);CHECK(!set(&r,31,2,0)&&r==0xA5A500B3U);CHECK(!set(&r,4,4,16));CHECK(set(&r,0,32,UINT32_MAX));CHECK(get(r,0,32,&v)&&v==UINT32_MAX);puts("Field validation PASS");}
