#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {CAL,IDLE,RUN,FAULT} State;
typedef struct {State state;bool deferred;} M;
static void start(M *m){if(m->state==CAL)m->deferred=true;else if(m->state==IDLE)m->state=RUN;}
static void complete(M *m,bool ok){if(m->state!=CAL)return;bool replay=m->deferred;m->deferred=false;m->state=ok?(replay?RUN:IDLE):FAULT;}
static void stop(M *m){m->deferred=false;if(m->state==RUN)m->state=IDLE;}
int main(void){M m={CAL,false};start(&m);start(&m);CHECK(m.deferred);complete(&m,true);CHECK(m.state==RUN&&!m.deferred);m=(M){CAL,false};start(&m);stop(&m);complete(&m,true);CHECK(m.state==IDLE);m=(M){CAL,false};start(&m);complete(&m,false);CHECK(m.state==FAULT&&!m.deferred);puts("Replay on success; discard on stop/failure: PASS");}
