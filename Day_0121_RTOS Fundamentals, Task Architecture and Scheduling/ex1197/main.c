#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned i=0;i<5;++i) for(unsigned p=0;p<9;++p) for(unsigned t=0;t<9;++t) for(unsigned b=0;b<9;++b) {
        Task out={99,99,99,99},c={i,p,t,b}; bool ok=i<4&&p<8&&t&&b&&b<=t;
        assert(configure(&out,c)==ok);
        assert(out.id==(ok?i:99)&&out.priority==(ok?p:99)&&out.period==(ok?t:99)&&out.budget==(ok?b:99)); ++cases;
    }
    printf("%u task descriptor cases: PASS\n",cases);
    return 0;
}
