#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<=65535U;++i) {
        char a[6]; int n=snprintf(a,sizeof a,"%u",i); uint16_t v=0;
        assert(n>0 && parse(a,(size_t)n,&v) && v==i);
    }
    const char *bad[]={"","00","01","65536","-1","+1","1 ","1a","123456"};
    for(size_t i=0;i<sizeof bad/sizeof bad[0];++i) {
        uint16_t v=42; assert(!parse(bad[i],strlen(bad[i]),&v) && v==42);
    }
    puts("65536 decimal round trips; malformed input: PASS");
    return 0;
}
