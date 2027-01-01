#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#define TEMP UINT32_C(1)
#define VOLT UINT32_C(2)
typedef bool (*Read)(void *,uint16_t *);
typedef struct{uint32_t caps;void *ctx;Read temp,volt;} Board;
static bool read(const Board *b,uint32_t cap,uint16_t *out){if(!b||!out||(cap!=TEMP&&cap!=VOLT)||(b->caps&cap)==0)return false;Read f=cap==TEMP?b->temp:b->volt;if(!f)return false;uint16_t v;if(!f(b->ctx,&v))return false;*out=v;return true;}
static bool temp(void *ctx,uint16_t *out){*out=*(const uint16_t *)ctx;return true;}
static bool fail(void *ctx,uint16_t *out){(void)ctx;*out=0;return false;}
int main(void){uint16_t raw=365,v=0;Board b={TEMP,&raw,temp,NULL};CHECK(read(&b,TEMP,&v)&&v==365);CHECK(!read(&b,VOLT,&v)&&v==365);b.caps|=VOLT;CHECK(!read(&b,VOLT,&v)&&v==365);b.volt=fail;CHECK(!read(&b,VOLT,&v)&&v==365);printf("Temperature=%u; unsupported and failed reads: PASS\n",(unsigned)v);}
