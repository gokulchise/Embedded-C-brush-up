#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define SENSORS(X) X(TEMP,100) X(VOLT,200) X(CURRENT,50)
#define ENUM(n,t) SENSOR_##n,
typedef enum { SENSORS(ENUM) SENSOR_COUNT } Id;
#define META(n,t) [SENSOR_##n]={#n,t},
static const struct {const char *name; unsigned period;} meta[SENSOR_COUNT]={SENSORS(META)};
int main(void){
    assert(SENSOR_COUNT==3 && meta[SENSOR_CURRENT].period==50U);
    for(size_t i=0;i<SENSOR_COUNT;++i){assert(meta[i].name);printf("%s: %u ms\n",meta[i].name,meta[i].period);}
    puts("Synchronized metadata: PASS");
}
