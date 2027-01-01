#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t a[32];for(unsigned i=0;i<32;++i)a[i]=(uint8_t)(i*11U);
    unsigned cases=0;
    for(size_t n=1;n<=32;++n)for(size_t k=1;k<=n;++k)for(unsigned bad=0;bad<2;++bad){
        Update u={0};uint16_t c=crc16(0xffff,a,n);assert(start(&u,n,(uint16_t)(c^bad)));
        assert(!start(&u,n,c));assert(!finish(&u));assert(write_chunk(&u,0,a,k));
        assert(!write_chunk(&u,k+1,a,1));if(k<n)assert(write_chunk(&u,k,a+k,n-k));
        assert(finish(&u)==!bad);assert(u.state==(bad?FAILED:READY));++cases;
    }
    Update u={0};assert(start(&u,1,0));abort_update(&u);assert(!finish(&u));
    printf("%u staging cases; abort and gap rejection: PASS\n",cases);
    return 0;
}
