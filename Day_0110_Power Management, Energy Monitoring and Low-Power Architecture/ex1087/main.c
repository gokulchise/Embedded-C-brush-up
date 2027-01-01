#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t v=0;v<=500;++v)for(int i=-50;i<=50;++i)assert(power(v,i)==(int64_t)((double)v*i));assert(power(UINT32_MAX,INT32_MIN)==(int64_t)UINT32_MAX*INT32_MIN);puts("50601 signed power cases: PASS");}
