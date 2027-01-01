#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef enum { IDLE,RUN,FAULT } State;
typedef enum { START,STOP,TRIP,RESET } Event;
static State step(State s,Event e,uint32_t *coverage)
{
    *coverage|=UINT32_C(1)<<((unsigned)s*4U+(unsigned)e);
    if(e==TRIP)return FAULT;
    if(s==FAULT)return e==RESET?IDLE:FAULT;
    if(s==IDLE&&e==START)return RUN;
    if(s==RUN&&e==STOP)return IDLE;
    return s;
}
int main(void){
 const State expected[3][4]={{RUN,IDLE,FAULT,IDLE},{RUN,IDLE,FAULT,RUN},{FAULT,FAULT,FAULT,IDLE}};
 uint32_t cov=0;
 for(unsigned s=0;s<3;++s)for(unsigned e=0;e<4;++e)CHECK(step((State)s,(Event)e,&cov)==expected[s][e]);
 CHECK(cov==UINT32_C(0xFFF));printf("Transition coverage=12/12 (mask=%03" PRIX32 "): PASS\n",cov);
}
