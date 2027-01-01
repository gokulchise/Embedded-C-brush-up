#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { MISSING, INVALID, STALE, FRESH } Quality;
typedef struct { bool present,valid;uint32_t stamp;int32_t value;} Sample;
static Quality quality(Sample s,uint32_t now,uint32_t max_age){if(!s.present)return MISSING;if(!s.valid||!max_age)return INVALID;return (uint32_t)(now-s.stamp)>=max_age?STALE:FRESH;}
int main(void){Sample s={0};CHECK(quality(s,0,100)==MISSING);s=(Sample){true,false,0,365};CHECK(quality(s,0,100)==INVALID);s.valid=true;s.stamp=UINT32_MAX-49U;CHECK(quality(s,49,100)==FRESH);CHECK(quality(s,50,100)==STALE);puts("Missing, invalid, fresh at 99 and stale at 100 ms: PASS");}
