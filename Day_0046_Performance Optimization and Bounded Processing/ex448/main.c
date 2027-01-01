#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
typedef struct { int32_t gain, offset; } Calibration;
static const uint8_t map[]={0,UINT8_MAX,1,UINT8_MAX,2};
static const Calibration table[]={{2,-10},{3,5},{1,-20}};
static bool calibrate(unsigned ch,int32_t raw,int32_t *out){
    if(!out || ch>=sizeof map/sizeof map[0] || map[ch]==UINT8_MAX)return false;
    Calibration c=table[map[ch]]; int64_t v=(int64_t)raw*c.gain+c.offset;
    if(v<INT32_MIN || v>INT32_MAX)return false;
    *out=(int32_t)v;return true;
}
int main(void){ int32_t v=0; CHECK(calibrate(2,100,&v)&&v==305);
    printf("Channel 2: %" PRId32 "\n",v);
    CHECK(!calibrate(1,100,&v)&&v==305);CHECK(!calibrate(5,0,&v)&&v==305);
    CHECK(!calibrate(0,INT32_MAX,&v)&&v==305);CHECK(calibrate(4,100,&v)&&v==80);
    puts("Compact lookup, absent channel and overflow: PASS"); }
