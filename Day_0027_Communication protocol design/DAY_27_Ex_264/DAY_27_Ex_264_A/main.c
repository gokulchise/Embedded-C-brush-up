#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { unsigned polls, ready_at; bool fault; } Device;
typedef enum { READY,TIMEOUT,IO_ERROR } Status;
static Status wait_ready(Device *d,unsigned budget)
{
    if (!d) return IO_ERROR;
    while(budget--) { ++d->polls; if(d->fault) return IO_ERROR;
        if(d->ready_at && d->polls>=d->ready_at) return READY; }
    return TIMEOUT;
}
int main(void)
{
    Device d={0,3,false}; CHECK(wait_ready(&d,3)==READY); CHECK(d.polls==3);
    d=(Device){0,0,false}; CHECK(wait_ready(&d,4)==TIMEOUT); CHECK(d.polls==4);
    d=(Device){0,1,true}; CHECK(wait_ready(&d,4)==IO_ERROR); CHECK(d.polls==1);
    CHECK(wait_ready(&d,0)==TIMEOUT);
    puts("Ready at limit, timeout, fault and zero budget: PASS");
}
