#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "sensor.h"
typedef struct {uint32_t now;int32_t value;bool ok;unsigned reads;} Mock;
static uint32_t clock_now(void *p){return ((Mock *)p)->now;}
static bool read_value(void *p,int32_t *out){Mock *m=p;++m->reads;if(!m->ok)return false;*out=m->value;return true;}
int main(void){Mock a={UINT32_MAX-49U,365,true,0},b={0,420,true,0};Config ca={100,250},cb={50,150};Sensor sa,sb;CHECK(Sensor_Init(&sa,ca,(Backend){&a,clock_now,read_value}));CHECK(Sensor_Init(&sb,cb,(Backend){&b,clock_now,read_value}));ca.period=1;CHECK(Sensor_Poll(&sa)==UPDATED&&Sensor_Poll(&sb)==UPDATED);int32_t out=0;CHECK(Sensor_Get(&sa,&out)&&out==365);CHECK(Sensor_Get(&sb,&out)&&out==420);a.now+=99U;CHECK(Sensor_Poll(&sa)==NOT_DUE&&a.reads==1);a.now+=1U;a.ok=false;CHECK(Sensor_Poll(&sa)==READ_FAILED);CHECK(Sensor_Get(&sa,&out)&&out==365);a.now+=150U;CHECK(!Sensor_Get(&sa,&out)&&out==365);a.ok=true;a.value=400;CHECK(Sensor_Poll(&sa)==UPDATED&&Sensor_Get(&sa,&out)&&out==400);CHECK(Sensor_Get(&sb,&out)&&out==420&&b.reads==1);CHECK(!Sensor_Configure(&sa,(Config){0,250}));CHECK(sa.cfg.period==100);puts("Two instances; wrap, read failure, expiry, recovery and config rollback: PASS");}
