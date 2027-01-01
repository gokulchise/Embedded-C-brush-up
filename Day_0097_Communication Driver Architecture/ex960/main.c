#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct { unsigned calls, fail; bool cs, bad_select, bad_cleanup; } Mock;
static bool select_mock(void *ctx,bool on){Mock *m=ctx;if(on?m->bad_select:m->bad_cleanup)return false;m->cs=on;return true;}
static bool transfer_mock(void *ctx,const uint8_t *a,size_t n){Mock*m=ctx;assert(m->cs&&a&&n);return ++m->calls!=m->fail;}
int main(void){uint8_t a[]={1,2};Segment s[3]={{a,1},{a,2},{a,1}};
    for(unsigned fail=0;fail<=3;++fail)for(unsigned c=0;c<2;++c)for(unsigned b=0;b<2;++b){
        Mock m={.fail=fail,.bad_select=b!=0,.bad_cleanup=c!=0}; Bus bus={select_mock,transfer_mock,&m};
        Status r=execute(bus,s,3); Status want=b?SELECT_FAIL:c?(fail?IO_AND_CLEANUP:CLEANUP_FAIL):(fail?IO_FAIL:OK);
        assert(r==want && m.calls==(b?0:fail?fail:3) && m.cs==(!b&&c));
    } puts("16 SPI failure combinations: PASS");}
