#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct{int result;unsigned calls;} Mock;
static int combined(void *ctx,uint8_t addr,const uint8_t *tx,size_t nt,uint8_t *rx,size_t nr){Mock*m=ctx;assert(addr>=8&&addr<=0x77&&nt==1&&nr==2);++m->calls;rx[0]=tx[0];rx[1]=0x34;return m->result;}
int main(void){unsigned cases=0;for(unsigned a=0;a<128;++a)for(int r=-1;r<=3;++r){Mock m={r,0};uint16_t v=0xFFFF;bool ok=read_reg(combined,&m,(uint8_t)a,0x12,&v);bool valid=a>=8&&a<=0x77;assert(ok==(valid&&r==2));assert(v==(ok?0x1234:0xFFFF));assert(m.calls==(unsigned)valid);++cases;}printf("%u address/result combinations: PASS\n",cases);}
