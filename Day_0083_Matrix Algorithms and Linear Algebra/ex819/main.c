#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void multiply(const int16_t a[6], const int16_t b[6], int64_t out[4])
{
    for(size_t r=0;r<2;++r)
        for(size_t c=0;c<2;++c){
            int64_t s=0;
            for(size_t k=0;k<3;++k) s+=(int64_t)a[r*3+k]*b[k*2+c];
            out[r*2+c]=s;
        }
}
int main(void)
{
    int16_t a[6]={1,2,3,4,5,6},b[6]={7,8,9,10,11,12}; int64_t out[4];
    multiply(a,b,out);
    assert(out[0]==58 && out[1]==64 && out[2]==139 && out[3]==154);
    for(size_t i=0;i<6;++i) a[i]=b[i]=INT16_MIN;
    multiply(a,b,out);
    for(size_t i=0;i<4;++i) assert(out[i]==INT64_C(3221225472));
    puts("[58 64; 139 154]; widened signed limit products: PASS"); return 0;
}
