#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {int value;} Sample;
static const Sample *const persistent = &(const Sample){100};
static Sample snapshot(void){const Sample *p=&(const Sample){200}; return *p;}
int main(void){Sample copy=snapshot(); assert(persistent->value==100 && copy.value==200); puts("Static compound literal and owned snapshot: PASS");}

