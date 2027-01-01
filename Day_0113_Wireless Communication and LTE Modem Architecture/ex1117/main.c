#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for (size_t n=0; n<64; ++n) {
        Parser p={0};
        for(size_t i=0;i<n;++i) assert(feed(&p,'A')==MORE);
        assert(feed(&p,'\r')==MORE);
        assert(feed(&p,'\n')==(n<16?LINE:OVERFLOW));
        if(n<16) assert(strlen(p.buf)==n);
        assert(feed(&p,'O')==MORE); assert(feed(&p,'K')==MORE);
        assert(feed(&p,'\n')==LINE && strcmp(p.buf,"OK")==0);
    }
    puts("64 line lengths; overflow recovery: PASS");
    return 0;
}
