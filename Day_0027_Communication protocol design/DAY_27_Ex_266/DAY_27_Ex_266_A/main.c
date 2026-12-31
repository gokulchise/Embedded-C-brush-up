#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#include "sensor.h"
int main(void)
{
    Sensor d={.reg=0xA0U,.ready_after=2U,.sample=3500U}; uint16_t out=0;
    CHECK(Sensor_Init(&d,3U)); CHECK(d.reg==0xA1U);
    CHECK(!Sensor_Read(&d,&out)); CHECK(out==0);
    d.reg|=SENSOR_READY; CHECK(Sensor_Read(&d,&out)); CHECK(out==3500U); CHECK(d.reg==0xA1U);
    d.reg|=SENSOR_READY|SENSOR_ERROR; CHECK(!Sensor_Read(&d,&out)); CHECK(out==3500U); CHECK(d.reg==0xA1U);
    Sensor_Stop(&d); CHECK(d.reg==0xA0U);
    d.ready_after=9U; CHECK(!Sensor_Init(&d,3U)); CHECK(d.reg==0xA0U);
    printf("Sample=%u; ready, W1C, fault and rollback: PASS\n",(unsigned)out);
}
