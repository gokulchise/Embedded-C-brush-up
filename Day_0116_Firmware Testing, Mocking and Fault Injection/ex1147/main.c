#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    const int cases[][2]={{-1000,-100},{-101,-100},{-100,-100},{-99,-99},{0,0},{99,99},{100,100},{101,100},{1000,100}};
    for(size_t i=0;i<sizeof cases/sizeof cases[0];++i) assert(clamp(cases[i][0])==cases[i][1]);
    puts("9 boundary cases: PASS");
    return 0;
}
