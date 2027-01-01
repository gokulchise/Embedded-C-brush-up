#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {IDLE,STARTING,RUN,FAULT} State;
enum { START=1,STOP=2,RESET=4,TRIP=8 };
typedef struct {State state;unsigned pending;uint32_t since;bool output;} Supervisor;
static void poll(Supervisor *s,uint32_t now,bool safe){unsigned e=s->pending;s->pending=0;
 if(!safe||(e&TRIP)){s->state=FAULT;}
 else if(s->state==FAULT){if(e&RESET)s->state=IDLE;}
 else if(e&STOP)s->state=IDLE;
 else if(s->state==IDLE&&(e&START)){s->state=STARTING;s->since=now;}
 else if(s->state==STARTING&&(uint32_t)(now-s->since)>=20U)s->state=RUN;
 s->output=s->state==RUN&&safe;
}
int main(void){Supervisor s={0};s.pending=START;poll(&s,UINT32_MAX-9U,true);CHECK(s.state==STARTING&&!s.output);poll(&s,9,true);CHECK(!s.output);poll(&s,10,true);CHECK(s.output);s.pending=START|TRIP;poll(&s,11,true);CHECK(s.state==FAULT&&!s.output);s.pending=START;poll(&s,12,true);CHECK(s.state==FAULT);s.pending=RESET|START;poll(&s,13,true);CHECK(s.state==IDLE&&!s.output);s.pending=START;poll(&s,14,true);poll(&s,34,true);CHECK(s.output);poll(&s,35,false);CHECK(!s.output&&s.state==FAULT);puts("Startup delay across wrap; trip, reset, explicit restart, interlock: PASS");}
