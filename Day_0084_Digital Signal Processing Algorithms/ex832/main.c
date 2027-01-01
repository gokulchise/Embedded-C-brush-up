#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static double rms(const int16_t a[8])
{
    uint64_t sum=0;for(size_t i=0;i<8;++i){int64_t x=a[i];sum+=(uint64_t)(x*x);}return sqrt((double)sum/8.0);
}
int main(void)
{
    int16_t a[8]={3,-3,3,-3,3,-3,3,-3};assert(rms(a)==3);
    for(size_t i=0;i<8;++i)a[i]=INT16_MIN;
    assert(rms(a)==32768);printf("RMS=%.0f at signed minimum: PASS\n",rms(a));return 0;
}
