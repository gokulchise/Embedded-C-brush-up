#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {uint16_t raw;bool fail;unsigned calls;} AdcMock;
static bool read_adc(void *ctx,unsigned ch,uint16_t *out){AdcMock *m=ctx;assert(ch<4);++m->calls;*out=m->raw;return !m->fail;}
int main(void) {
AdcMock m={1234,false,0};Adc a={read_adc,&m};uint16_t v=0;assert(adc_read(&a,3,&v)&&v==1234&&m.calls==1);m.fail=true;assert(!adc_read(&a,0,&v)&&v==1234);m.fail=false;m.raw=4096;assert(!adc_read(&a,0,&v)&&v==1234);assert(!adc_read(&a,4,&v)&&m.calls==3);puts("ADC success, backend failure, range and admission: PASS");
return 0;
}
