#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Retry r={0}; for(unsigned j=0;j<10;++j){for(unsigned i=0;i<100;++i)assert(failed(&r)==(1U<<(i<5?i:5))); connected(&r);} puts("1000 capped backoff steps: PASS");
    return 0;
}
