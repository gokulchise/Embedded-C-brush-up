#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
typedef struct {uint16_t raw;} Adc;
typedef struct {int32_t value;bool failed;} I2c;
typedef bool (*Read)(void *,int32_t *);
static uint16_t adc_read(const Adc *a){return a->raw;}
static bool i2c_read(const I2c *d,int32_t *v){if(d->failed)return false;*v=d->value;return true;}
static bool adc_adapter(void *ctx,int32_t *v)
{
    if(!ctx||!v) return false;
    uint16_t raw=adc_read(ctx);if(raw>4095U)return false;
    *v=(int32_t)(((uint32_t)raw*3300U+2047U)/4095U);return true;
}
static bool i2c_adapter(void *ctx,int32_t *v)
{
    return ctx&&v&&i2c_read(ctx,v);
}
int main(void)
{
    Adc a={2048};I2c b={3300,false};Read f[]={adc_adapter,i2c_adapter};
    void *ctx[]={&a,&b};int32_t v=0;
    for(size_t i=0;i<2U;++i){CHECK(f[i](ctx[i],&v));printf("Driver %zu: %" PRId32 " mV\n",i,v);}
    b.failed=true;CHECK(!f[1](&b,&v)&&v==3300);
    a.raw=4096;CHECK(!f[0](&a,&v)&&v==3300);
    CHECK(!f[0](NULL,&v));CHECK(!f[1](&b,NULL));
    puts("Compatible typed adapters: PASS");return 0;
}
