#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define JOIN_RAW(a,b) a##b
#define JOIN(a,b) JOIN_RAW(a,b)
#define STR_RAW(x) #x
#define STR(x) STR_RAW(x)
#define CHANNEL 3
int main(void){
    int JOIN(sensor_,CHANNEL)=365;
    assert(sensor_3==365);
    assert(strcmp(STR(JOIN(sensor_,CHANNEL)),"sensor_3")==0);
    printf("%s=%d; PASS\n",STR(JOIN(sensor_,CHANNEL)),sensor_3);
}
