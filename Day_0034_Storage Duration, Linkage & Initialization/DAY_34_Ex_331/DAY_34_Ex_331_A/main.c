#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {unsigned channel; unsigned interval; bool enabled;} Config;
static const Config configs[4] = {[1]={.channel=1,.interval=100,.enabled=true},[3]={.channel=3,.interval=500}};
int main(void){assert(configs[0].interval==0U && !configs[0].enabled); assert(configs[1].enabled && configs[1].interval==100U); assert(!configs[3].enabled); puts("Designated entries and implicit zero values: PASS");}

