#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum { IDLE,RUN,FAULT,STATES } State;
typedef enum { START,STOP,TRIP,EVENTS } Event;
typedef struct { bool ok; State next; } Cell;
static const Cell table[STATES][EVENTS]={
 {{true,RUN},{true,IDLE},{true,FAULT}},
 {{false,RUN},{true,IDLE},{true,FAULT}},
 {{false,FAULT},{false,FAULT},{true,FAULT}}};
static bool step(State *s, Event e){
 if(!s||(unsigned)*s>=STATES||(unsigned)e>=EVENTS)return false;
 Cell c=table[*s][e]; if(c.ok)*s=c.next; return c.ok;
}
int main(void){
 const int expected[3][3]={{RUN,IDLE,FAULT},{-1,IDLE,FAULT},{-1,-1,FAULT}};
 for(unsigned i=0;i<3;i++)for(unsigned j=0;j<3;j++){
 State s=(State)i; int k=expected[i][j]; CHECK(step(&s,(Event)j)==(k>=0)); CHECK(s==(State)(k>=0?(unsigned)k:i)); }
 State s=IDLE;CHECK(!step(&s,(Event)99)&&s==IDLE);puts("9 transitions; explicit rejection: PASS");}
