#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static bool enter(bool *masked)
{
    bool saved=*masked;
    *masked=true;
    return saved;
}
static void leave(bool *masked, bool saved)
{
    *masked=saved;
}
int main(void)
{
    for(unsigned i=0;i<2;i++)
    {
        bool m=i!=0;
        bool a=enter(&m), b=enter(&m);
        CHECK(m&&b);
        leave(&m, b);
        CHECK(m);
        leave(&m, a);
        CHECK(m==(i!=0));
    }
    puts("Nested save/restore; initially masked caller: PASS");
}
