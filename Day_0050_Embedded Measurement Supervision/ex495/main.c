#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { NORMAL, DEGRADED, INHIBITED } Mode;
static Mode aggregate(bool sensor,bool interlock,bool telemetry){if(!sensor||!interlock)return INHIBITED;return telemetry?NORMAL:DEGRADED;}
int main(void){for(unsigned i=0;i<8;++i){bool s=(i&1)!=0,k=(i&2)!=0,t=(i&4)!=0;Mode expected=(i&3)!=3?INHIBITED:(t?NORMAL:DEGRADED);CHECK(aggregate(s,k,t)==expected);}puts("All 8 health combinations: PASS");}
