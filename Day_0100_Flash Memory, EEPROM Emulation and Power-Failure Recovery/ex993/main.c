#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for(unsigned v=0;v<256;++v) for(size_t k=0;k<=8;++k) {
        uint8_t a[SLOT],b[SLOT]; encode((Record){5,(uint16_t)v},a); memset(b,255,SLOT);
        assert(compact(a,b,k)==(k==8)); Record r;
        assert(select_slot(a,b,&r)>=0&&r.value==v);
        assert(decode(a,&r)==(k<8));
    }
    puts("2304 compaction cut cases; at least one record retained: PASS");
    return 0;
}
