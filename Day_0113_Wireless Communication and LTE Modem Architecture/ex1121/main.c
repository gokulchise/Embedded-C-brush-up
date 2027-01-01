#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=1;i<128;++i){char a[2]={(char)i,0}, o[96]="old"; bool ok=(i>=65&&i<=90)||(i>=97&&i<=122)||(i>=48&&i<=57)||i==45||i==46; assert(build(a,o,sizeof o)==ok); if(!ok)assert(!strcmp(o,"old"));}
    char o[96]="old"; assert(!build("internet",o,4)&&!strcmp(o,"old")); assert(build("internet",o,sizeof o)); puts(o); puts("127 character checks; capacity: PASS");
    return 0;
}
