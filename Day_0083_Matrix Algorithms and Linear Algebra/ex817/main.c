#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void add(const int16_t a[6], const int16_t b[6], int32_t out[6])
{
    for (size_t i=0;i<6;++i) out[i]=(int32_t)a[i]+b[i];
}
int main(void)
{
    int16_t a[6]={1,2,3,-4,INT16_MAX,INT16_MIN};
    int16_t b[6]={6,5,4,3,INT16_MAX,INT16_MIN};
    int32_t out[6]; add(a,b,out);
    const int32_t expected[6]={7,7,7,-1,65534,-65536};
    for(size_t i=0;i<6;++i) assert(out[i]==expected[i]);
    puts("6 elements including signed limits: PASS");
    return 0;
}
