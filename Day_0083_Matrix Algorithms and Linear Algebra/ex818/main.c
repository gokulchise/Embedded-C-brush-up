#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void transpose(const int a[6],int b[6])
{
    for(size_t r=0;r<2;++r)
        for(size_t c=0;c<3;++c) b[c*2+r]=a[r*3+c];
}
int main(void)
{
    int a[6]={1,2,3,4,5,6}, b[6];
    transpose(a,b);
    const int expected[6]={1,4,2,5,3,6};
    for(size_t i=0;i<6;++i) assert(b[i]==expected[i]);
    puts("Transpose: [1 4; 2 5; 3 6]: PASS");
    return 0;
}
