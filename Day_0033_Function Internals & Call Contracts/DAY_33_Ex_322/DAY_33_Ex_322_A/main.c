#include "check.h"
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdarg.h>
#include <math.h>
typedef struct {uint8_t id;double voltage;int32_t reading;} Report;
_Static_assert(_Generic(+(int32_t)0, int32_t: 1, default: 0), "int32_t must survive integer promotion");
static bool decode(Report *out,unsigned schema,...)
{
    if(!out||schema!=1U)return false;
    va_list ap;va_start(ap,schema);
    int id=va_arg(ap,int);double volts=va_arg(ap,double);
    int32_t reading=va_arg(ap,int32_t);va_end(ap);
    if(id<0||id>UINT8_MAX||!isfinite(volts))return false;
    *out=(Report){(uint8_t)id,volts,reading};return true;
}
int main(void)
{
    uint8_t id=2;float volts=3.3f;Report r={0};
    CHECK(decode(&r,1U,(int)id,volts,(int32_t)-365));
    CHECK(r.id==2U&&r.voltage==(double)volts&&r.reading==-365);
    printf("ID=%u Voltage=%.2f Reading=%" PRId32 "\n",(unsigned)r.id,r.voltage,r.reading);
    CHECK(!decode(&r,1U,256,3.3,(int32_t)0)&&r.id==2U);
    CHECK(!decode(&r,0U));CHECK(!decode(NULL,1U));
    puts("Variadic promotions and schema checks: PASS");return 0;
}
