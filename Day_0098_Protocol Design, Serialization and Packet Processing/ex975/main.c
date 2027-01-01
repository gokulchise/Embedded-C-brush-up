#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){unsigned bad=0;for(unsigned i=0;i<256;++i){Reading r={(uint8_t)(i%4),(uint8_t)i,(uint16_t)(i*16U)};uint8_t a[SIZE];Reading out={0};assert(encode(r,a,SIZE)&&decode(a,SIZE,&out)&&r.id==out.id&&r.seq==out.seq&&r.raw==out.raw);for(unsigned b=0;b<SIZE*8U;++b){a[b/8]^=(uint8_t)(1U<<(b%8));out=(Reading){99,99,99};assert(!decode(a,SIZE,&out)&&out.id==99&&out.seq==99&&out.raw==99);a[b/8]^=(uint8_t)(1U<<(b%8));++bad;}}printf("256 frame round-trips; %u single-bit corruptions rejected: PASS\n",bad);}
