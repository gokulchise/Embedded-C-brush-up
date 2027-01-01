#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<4096;++i)for(unsigned resumed=0;resumed<2;++resumed){Outbox o={.last=UINT16_MAX};Publish a,b;assert(enqueue(&o,(uint16_t)i));assert(enqueue(&o,42));assert(!next(&o,&a));connect(&o,false);assert(next(&o,&a)&&a.raw==i&&a.id==1&&!a.dup);assert(!next(&o,&b));assert(!ack(&o,0));disconnect(&o);assert(!ack(&o,a.id));connect(&o,resumed!=0);assert(next(&o,&b)&&b.raw==i&&b.dup==(resumed!=0)&&b.id==(resumed?1:2));if(!resumed)assert(!ack(&o,a.id));assert(ack(&o,b.id));assert(next(&o,&a)&&a.raw==42&&!a.dup);assert(ack(&o,a.id)&&o.n==0);assert(!next(&o,&b));}
    puts("8192 reconnect/ack scenarios: PASS");
    return 0;
}
