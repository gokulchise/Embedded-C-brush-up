#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    unsigned cases=0;
    for(unsigned g=0;g<256;++g) for(unsigned slot=0;slot<2;++slot) for(size_t cut=0;cut<=8;++cut) {
        Store s; memset(&s,255,sizeof s);
        uint16_t gen=(uint16_t)(65280U+g);
        encode((Record){gen,100},slot?s.b:s.a);
        encode((Record){(uint16_t)(gen-1U),50},slot?s.a:s.b);
        assert(save(&s,200,cut)==(cut==8)); Record r;
        assert(load(&s,&r)); assert(r.value==(cut==8?200:100));
        assert(r.gen==(cut==8?(uint16_t)(gen+1U):gen));
        /* Reboot and retry; every previous interrupted target can be erased again. */
        assert(save(&s,300,8)); assert(load(&s,&r)&&r.value==300);
        ++cases;
    }
    for(size_t cut=0;cut<=8;++cut) { Store s; memset(&s,255,sizeof s); Record r; assert(save(&s,42,cut)==(cut==8)); assert(load(&s,&r)==(cut==8)); }
    Store s; memset(&s,255,sizeof s); assert(save(&s,123,8)); Record r;
    assert(!save(&s,4096,8)&&load(&s,&r)&&r.value==123);
    encode((Record){32768,20},s.b); assert(!save(&s,42,8));
    printf("%u update cut/retry cases; 9 first-write cuts; rollback: PASS\n",cases);
    return 0;
}
