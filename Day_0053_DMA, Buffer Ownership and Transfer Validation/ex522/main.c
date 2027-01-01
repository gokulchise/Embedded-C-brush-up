#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static bool progress(size_t initial, size_t residual, size_t width, size_t *out)
{
    if(!out||!width||residual>initial||(initial-residual)>SIZE_MAX/width)return false;
    *out=(initial-residual)*width;
    return true;
}
int main(void)
{
    size_t n=99;
    CHECK(progress(16, 5, 2, &n)&&n==22);
    CHECK(!progress(16, 17, 2, &n)&&n==22);
    CHECK(!progress(SIZE_MAX, 0, 2, &n)&&n==22);
    CHECK(progress(16, 16, 2, &n)&&n==0);
    puts("16 items, residual 5, width 2 => 22 bytes; bounds: PASS");
}
