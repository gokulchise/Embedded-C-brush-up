#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned o=0;o<5;++o)for(unsigned i=0;i<5;++i)
    {
        Mutex m=
        {
            o
        };
        bool ok=i<4&&!o;
        assert(lock(&m,i)==ok);
        assert(m.owner==(ok?i+1:o));
        m.owner=o;
        ok=i<4&&o==i+1;
        assert(unlock(&m,i)==ok);
        assert(m.owner==(ok?0:o));
    }
    puts("50 mutex decisions: PASS");
    return 0;
}
