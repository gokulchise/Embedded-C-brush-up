#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "device.h"
int main(void){Device *a=device_get(0),*b=device_get(1);CHECK(a&&b&&a!=b&&!device_get(2));CHECK(device_set(a,365));CHECK(device_set(b,42));CHECK(device_read(a)==365&&device_read(b)==42);CHECK(!device_set(a,-1));puts("Opaque independent instances: PASS");}
