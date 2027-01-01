#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
typedef struct {Health health;Fault fault;uint32_t stamp;bool latched;} Supervisor;
static Decision poll(Supervisor *s,uint32_t now){if(s->latched)return EXPIRED;Decision d=window(now-s->stamp,s->health.votes==7);if(d==EXPIRED){fault(&s->fault,now,7U&~s->health.votes);s->latched=true;}else if(d==FEED){if(!advance(&s->health)){fault(&s->fault,now,8);s->latched=true;return EXPIRED;}s->stamp=now;}return d;}
int main(void){Supervisor s={.health={.epoch=1},.stamp=UINT32_MAX-19U};uint32_t t=s.stamp;CHECK(vote(&s.health,1,7));CHECK(poll(&s,t+39U)==WAIT);CHECK(poll(&s,t+40U)==FEED&&s.health.epoch==2);CHECK(!vote(&s.health,1,7));CHECK(vote(&s.health,2,3));CHECK(poll(&s,t+80U)==MISSING);CHECK(poll(&s,t+140U)==EXPIRED);CHECK(s.latched&&s.fault.first_cause==4&&s.fault.count==1);CHECK(poll(&s,t+141U)==EXPIRED&&s.fault.count==1);puts("Feed at 40 ticks; stale votes rejected");puts("Missing task bit=4; expired at 100 ticks; fault latched: PASS");}
