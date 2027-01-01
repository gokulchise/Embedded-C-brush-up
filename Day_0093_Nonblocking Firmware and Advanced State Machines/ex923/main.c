#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    const State ref[4][6]={{RUN,OFF,OFF,OFF,OFF,OFF},{RUN,PAUSE,RUN,OFF,FAULT,RUN},{PAUSE,PAUSE,RUN,OFF,FAULT,PAUSE},{FAULT,FAULT,FAULT,FAULT,FAULT,OFF}};
    for (unsigned s=0;s<4;++s) for(unsigned e=0;e<6;++e) assert(dispatch((State)s,(Event)e)==ref[s][e]);
    puts("24 hierarchical transitions: PASS");
    return 0;
}
