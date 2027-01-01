#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#define CAP_ADC UINT32_C(1)
#define LEN 6U
typedef bool (*Read)(void *,uint16_t *);
typedef struct{uint32_t caps;unsigned bits;void *ctx;Read read;} Board;
static bool encode(const Board *b,uint8_t *out,size_t n){
    if(!b||!out||n<LEN||!(b->caps&CAP_ADC)||!b->read||b->bits<8||b->bits>16)return false;
    uint16_t raw;if(!b->read(b->ctx,&raw))return false;
    uint32_t max=(UINT32_C(1)<<b->bits)-1U;if(raw>max)return false;
    uint32_t value=((uint32_t)raw*10000U+max/2U)/max;
    uint8_t tmp[LEN]={0xAA,1,0x10,(uint8_t)(value>>8),(uint8_t)value,0};
    for(size_t i=0;i<LEN-1;++i)tmp[LEN-1]^=tmp[i];
    memcpy(out,tmp,LEN);return true;
}
static bool mock(void *ctx,uint16_t *out){*out=*(const uint16_t *)ctx;return true;}
static bool fail(void *ctx,uint16_t *out){(void)ctx;(void)out;return false;}
int main(void){uint16_t a=1023,b=4095;Board x={CAP_ADC,10,&a,mock},y={CAP_ADC,12,&b,mock};uint8_t p[LEN],q[LEN];
    CHECK(encode(&x,p,LEN)&&encode(&y,q,LEN)&&memcmp(p,q,LEN)==0);CHECK(p[3]==0x27&&p[4]==0x10);
    for(size_t i=0;i<LEN;++i)printf("%02" PRIX8 "%s",p[i],i+1==LEN?"\n":" ");
    a=1024;CHECK(!encode(&x,p,LEN)&&memcmp(p,q,LEN)==0);a=1023;
    CHECK(!encode(&x,p,LEN-1)&&memcmp(p,q,LEN)==0);x.caps=0;CHECK(!encode(&x,p,LEN));x.caps=CAP_ADC;x.read=fail;CHECK(!encode(&x,p,LEN)&&memcmp(p,q,LEN)==0);
    puts("10/12-bit full-scale equivalence; capability, range and failure rollback: PASS");}
