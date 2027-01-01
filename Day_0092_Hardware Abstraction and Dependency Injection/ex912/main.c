#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {unsigned fail;bool selected;unsigned calls;} SpiMock;
static bool select_spi(void *ctx,bool on){SpiMock *m=ctx;++m->calls;if((on&&m->fail==1)||(!on&&m->fail==3))return false;m->selected=on;return true;}
static bool transfer_spi(void *ctx,uint8_t tx,uint8_t *rx){SpiMock *m=ctx;++m->calls;assert(m->selected);*rx=tx;return m->fail!=2;}
int main(void) {
for(unsigned f=0;f<4;f++){SpiMock m={f,false,0};Spi s={select_spi,transfer_spi,&m};uint8_t rx=99;assert(exchange(&s,42,&rx)==(Result)f);assert(rx==(f==0?42:99));assert(m.calls==(f==1?1U:3U));assert(m.selected==(f==3));}
puts("4 SPI outcomes including cleanup failure: PASS");
return 0;
}
