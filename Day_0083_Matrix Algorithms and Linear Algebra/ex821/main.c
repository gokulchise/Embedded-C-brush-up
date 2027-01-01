#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static int64_t det(const int16_t a[4]) {return (int64_t)a[0]*a[3]-(int64_t)a[1]*a[2];}
int main(void)
{
    unsigned cases=0;
    for(int a=-3;a<=3;++a) for(int b=-3;b<=3;++b)
    for(int c=-3;c<=3;++c) for(int d=-3;d<=3;++d){
        int16_t m[4]={(int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d};
        assert(det(m)==a*d-b*c); ++cases;
    }
    const int16_t singular[4]={1,2,2,4}; assert(det(singular)==0);
    printf("%u determinants; singular matrix: PASS\n",cases); return 0;
}
