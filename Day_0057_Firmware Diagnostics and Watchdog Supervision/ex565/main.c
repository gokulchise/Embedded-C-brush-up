#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){Reset r={0};reset_event(&r,true);reset_event(&r,true);CHECK(!r.degraded);reset_event(&r,true);CHECK(r.degraded);reset_event(&r,false);CHECK(r.degraded&&r.streak==0);CHECK(!recover(&r,false,true));CHECK(!recover(&r,true,false));CHECK(recover(&r,true,true)&&!r.degraded);puts("Three watchdog resets; explicit stable recovery: PASS");}
