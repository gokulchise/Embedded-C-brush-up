#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){for(unsigned m=0;m<65536;++m){uint8_t a[16],b[17],c[16];size_t nb=0,nc=0;for(unsigned i=0;i<16;++i)a[i]=(m&(1U<<i))?(uint8_t)(i+1):0;assert(encode(a,16,b,17,&nb)&&nb==17);for(size_t i=0;i<nb;++i)assert(b[i]);assert(decode(b,nb,c,16,&nc)&&nc==16&&!memcmp(a,c,16));}uint8_t b[]={3,1},c[16]={77};size_t nc=99;assert(!decode(b,2,c,16,&nc)&&nc==99&&c[0]==77);uint8_t bad[]={2,0};assert(!decode(bad,2,c,16,&nc));assert(encode(NULL,0,b,2,&nc)&&nc==1&&b[0]==1);puts("65536 COBS zero-pattern round-trips; malformed rollback: PASS");}
