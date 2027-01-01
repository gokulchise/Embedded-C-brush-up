#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

static Result apply(void *ctx,Mode want){(void)want;return *(Result*)ctx;}
int main(void){for(unsigned m=0;m<3;++m)for(unsigned w=0;w<3;++w)for(unsigned l=0;l<2;++l)for(unsigned r=0;r<3;++r){Clock c={(Mode)m,l};Result b=(Result)r;bool admit=!l&&m<2&&w<2;bool ok=admit&&(m==w||r==APPLIED);assert(change(&c,(Mode)w,apply,&b)==ok);assert(c.mode==(ok?(Mode)w:admit&&r==UNCERTAIN?UNKNOWN:(Mode)m));}puts("54 clock admission/outcome cases: PASS");}
