#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {bool fail;unsigned calls;} I2cMock;
static bool transfer_i2c(void *ctx,uint8_t addr,const uint8_t *tx,size_t tn,uint8_t *rx,size_t rn){I2cMock *m=ctx;++m->calls;assert(addr==0x48&&tn==1&&rn==1&&tx[0]==0x10);*rx=0xAB;return !m->fail;}
int main(void) {
I2cMock m={false,0};I2c i={transfer_i2c,&m};uint8_t v=0;assert(read_reg(&i,0x48,0x10,&v)&&v==0xAB);m.fail=true;assert(!read_reg(&i,0x48,0x10,&v)&&v==0xAB);assert(!read_reg(&i,0x80,0x10,&v)&&m.calls==2);puts("Combined I2C transfer, error and address rejection: PASS");
return 0;
}
