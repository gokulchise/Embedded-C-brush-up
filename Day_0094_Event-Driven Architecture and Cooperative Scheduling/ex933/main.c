#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned checked=0;
    for(unsigned h=0;h<4096;++h) {
        Policy p={0}; unsigned streak=0;
        for(unsigned i=0;i<6;++i) {
            bool u=(h&(1U<<(2*i)))!=0,o=(h&(2U<<(2*i)))!=0;
            Choice expected=!o?(u?URGENT:NONE):(!u||streak==3?ORDINARY:URGENT);
            assert(choose(&p,u,o)==expected); streak=(u&&o&&expected==URGENT)?streak+1U:0U; assert(p.streak==streak); ++checked;
        }
    }
    printf("%u fairness states: PASS\n",checked);
    return 0;
}
