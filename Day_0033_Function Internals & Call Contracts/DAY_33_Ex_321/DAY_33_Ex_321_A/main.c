#include "check.h"
#include <stdint.h>
#include <inttypes.h>
static unsigned print_u16(uint16_t v){printf("u16=%" PRIu16 "\n",v);return 1;}
static unsigned print_i32(int32_t v){printf("i32=%" PRId32 "\n",v);return 2;}
static unsigned print_float(float v){printf("float=%.2f\n",(double)v);return 3;}
#define PRINT(x) _Generic((x),uint16_t:print_u16,int32_t:print_i32,float:print_float)((x))
int main(void)
{
    uint16_t v=3500;
    CHECK(PRINT(v++)==1U&&v==3501U);
    CHECK(PRINT((int32_t)-365)==2U);
    CHECK(PRINT(3.3f)==3U);
#ifdef TEST_UNSUPPORTED
    (void)PRINT((void *)0);
#endif
    puts("Typed dispatch and single evaluation: PASS");return 0;
}
