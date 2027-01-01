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

static bool rank(uint32_t m,unsigned p,unsigned *out){if(!out||p>32U)return false;unsigned r=0;for(unsigned i=0;i<p;++i)r+=(m>>i)&1U;*out=r;return true;}
static bool select_bit(uint32_t m,unsigned k,unsigned *out){if(!out)return false;for(unsigned i=0;i<32U;++i)if((m>>i)&1U){if(k==0U){*out=i;return true;}--k;}return false;}
int main(void){uint32_t m=0x80000089U;unsigned p,r;CHECK(rank(m,7,&r)&&r==2);CHECK(select_bit(m,2,&p)&&p==7);printf("Rank before channel 7=%u; select(2)=%u\n",r,p);for(unsigned k=0;k<4;++k){CHECK(select_bit(m,k,&p));CHECK(rank(m,p,&r)&&r==k);}CHECK(!select_bit(m,4,&p));puts("Channel map PASS");}
