#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { OK,NOT_SENT,UNCERTAIN,PERMANENT } Status;
typedef struct { Status outcomes[3]; size_t attempts; } Transport;
static Status call(Transport *t) { CHECK(t->attempts<3); return t->outcomes[t->attempts++]; }
static Status execute(Transport *t,bool idempotent,unsigned budget)
{
    if(!t || budget==0 || budget>3) return PERMANENT;
    Status result=PERMANENT;
    for(unsigned i=0;i<budget;i++) { result=call(t);
        if(result==OK || result==PERMANENT || (result==UNCERTAIN && !idempotent)) break; }
    return result;
}
int main(void)
{
    Transport a={{NOT_SENT,UNCERTAIN,OK},0}; CHECK(execute(&a,true,3)==OK && a.attempts==3);
    Transport b={{UNCERTAIN,OK,OK},0}; CHECK(execute(&b,false,3)==UNCERTAIN && b.attempts==1);
    Transport c={{PERMANENT,OK,OK},0}; CHECK(execute(&c,true,3)==PERMANENT && c.attempts==1);
    Transport d={{NOT_SENT,NOT_SENT,OK},0}; CHECK(execute(&d,false,2)==NOT_SENT && d.attempts==2);
    puts("Idempotent retry, uncertain non-idempotent stop, budget: PASS");
}
