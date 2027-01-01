#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned i=0;i<1024;++i)
    {Record r={(uint8_t)(i%4),(uint16_t)(i*63U)};uint8_t a[5];encode(r,a);Record o={0};assert(decode(a,&o)&&o.cause==r.cause&&o.count==r.count);
     for(unsigned j=0;j<40;++j){uint8_t b[5];memcpy(b,a,5);b[j/8]^=(uint8_t)(1U<<(j%8));assert(!decode(b,&o));assert(o.cause==r.cause&&o.count==r.count);}}
    puts("1024 retained records; 40960 bit corruptions rejected: PASS");
    return 0;
}
