#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){Fault f={0};fault(&f,20,3);fault(&f,30,4);CHECK(f.first_time==20&&f.first_cause==3&&f.count==2);f.count=UINT32_MAX;fault(&f,40,5);CHECK(f.count==UINT32_MAX&&f.first_cause==3);puts("First fault time=20 cause=3; saturation: PASS");}
