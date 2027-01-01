#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned m=0;m<4;++m) for(unsigned f=0;f<32;++f) for(uint32_t c=0;c<32;++c) {
        uint8_t a[7]; memset(a,0xCC,sizeof a); uint32_t v=UINT32_MAX-c;
        bool ok=m<3&&f<16; assert(encode(m,f,v,a)==ok);
        if(ok) { uint32_t ref=0; unsigned x=0; for(unsigned i=2;i<6;++i) ref=ref*256U+a[i]; for(unsigned i=0;i<7;++i) x^=a[i]; assert(ref==v&&x==0&&a[0]==m&&a[1]==f); }
        else for(unsigned i=0;i<7;++i) assert(a[i]==0xCC);
        ++cases;
    } printf("%u diagnostic encodes: PASS\n",cases);
    return 0;
}
