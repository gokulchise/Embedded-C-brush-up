#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#ifndef FEATURE
#define FEATURE 1
#endif
_Static_assert(FEATURE==0 || FEATURE==1,"FEATURE must be 0 or 1");
#if FEATURE
static void feature_run(void){puts("Feature enabled");}
#endif
int main(void){
#if FEATURE
feature_run();
#else
puts("Feature disabled");
#endif
puts("Feature validation: PASS");}
