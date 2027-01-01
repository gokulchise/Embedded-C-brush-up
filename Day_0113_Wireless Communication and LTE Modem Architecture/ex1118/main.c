#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    const char *a[]={"OK","ERROR","+CME ERROR: 3","+CMS ERROR: 1","+CEREG: 1","NOT OK","OKAY","",NULL};
    Kind e[]={OK,ERROR,EXT_ERROR,EXT_ERROR,REG_LINE,OTHER,OTHER,OTHER,OTHER};
    for(size_t i=0;i<sizeof e/sizeof e[0];++i) assert(classify(a[i])==e[i]);
    puts("9 response classifications: PASS");
    return 0;
}
