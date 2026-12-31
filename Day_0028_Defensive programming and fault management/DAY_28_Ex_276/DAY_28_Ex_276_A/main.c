#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#include "supervisor.h"
int main(void)
{
    Supervisor s={0}; uint64_t first,second;
    CHECK(Supervisor_Start(&s,UINT32_MAX-4U,10U,2U)); first=s.id;
    Supervisor_Poll(&s,4U); CHECK(s.state==SUP_BUSY);
    Supervisor_Poll(&s,5U); CHECK(s.state==SUP_CANCELLING);
    CHECK(!Supervisor_Complete(&s,first,true,999U));
    CHECK(Supervisor_CancelAck(&s,first,6U)); CHECK(s.state==SUP_BUSY); second=s.id; CHECK(second!=first);
    CHECK(!Supervisor_Complete(&s,first,true,999U)); CHECK(Supervisor_Complete(&s,second,true,3500U));
    CHECK(s.state==SUP_DONE && s.last_good==3500 && s.has_value);
    CHECK(Supervisor_Start(&s,20U,10U,1U)); CHECK(Supervisor_Complete(&s,s.id,false,123U));
    CHECK(s.state==SUP_FAILED && s.last_good==3500);
    CHECK(Supervisor_Start(&s,30U,10U,1U)); Supervisor_Poll(&s,40U); CHECK(s.state==SUP_CANCELLING);
    CHECK(!Supervisor_CancelAck(&s,s.id-1U,41U)); CHECK(Supervisor_CancelAck(&s,s.id,41U)); CHECK(s.state==SUP_FAILED);
    printf("Last good=%u; timeout, retry, cancellation, stale ID: PASS\n",s.last_good);
}
