#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){Limit l={0};uint32_t t=UINT32_MAX-49U;CHECK(allow(&l,t));CHECK(!allow(&l,t+1U));CHECK(!allow(&l,t+99U));CHECK(allow(&l,t+100U)&&l.suppressed==2);puts("100-tick interval; suppressed=2; rollover: PASS");}
