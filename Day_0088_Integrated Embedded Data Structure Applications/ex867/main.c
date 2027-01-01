#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Sparse device registry */
typedef struct{unsigned dense[8],pos[8],n;} Registry;
static bool has(const Registry *r,unsigned id){return id<8&&r->pos[id]<r->n&&r->dense[r->pos[id]]==id;}
static bool add(Registry *r,unsigned id){if(id>=8||has(r,id))return false;r->pos[id]=r->n;r->dense[r->n++]=id;return true;}
static bool del(Registry *r,unsigned id){if(!has(r,id))return false;unsigned i=r->pos[id],v=r->dense[--r->n];r->dense[i]=v;r->pos[v]=i;return true;}

int main(void)
{
unsigned checks=0;for(unsigned m=0;m<4096;m++){Registry r={0};unsigned state=0,x=m;for(unsigned i=0;i<4;i++){unsigned id=x&3U;bool ins=(x&4U)!=0;x>>=3;unsigned bit=1U<<id;bool ok=ins?!(state&bit):(state&bit)!=0;assert((ins?add(&r,id):del(&r,id))==ok);if(ins)state|=bit;else state&=~bit;for(unsigned k=0;k<8;k++)assert(has(&r,k)==((state&(1U<<k))!=0));++checks;}}printf("%u sparse registry states: PASS\n",checks);
return 0;
}
