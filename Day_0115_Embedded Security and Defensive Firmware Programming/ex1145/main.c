#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static bool mock_verify(void *ctx,const uint8_t *a,size_t n,const uint8_t *tag,size_t m)
{
    assert(a && n==3 && tag && m==16); return *(bool *)ctx;
}
int main(void)
{
    uint8_t a[3]={1,2,0},tag[16]={0};
    for(unsigned i=0;i<256;++i) for(unsigned good=0;good<2;++good) {
        a[2]=(uint8_t)i; bool g=good!=0; uint8_t v=255;
        bool ok=i<=100 && g;
        assert(decode(a,3,tag,16,mock_verify,&g,&v)==ok);
        assert(v==(ok?i:255));
    }
    puts("512 envelope decisions: PASS");
    return 0;
}
