#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {IDLE,RUN,PAUSED,FAULT} State;
typedef enum {START,PAUSE,RESUME,STOP,TRIP} Event;
static bool active_parent(State *s,Event e){if(e==STOP){*s=IDLE;return true;}if(e==TRIP){*s=FAULT;return true;}return false;}
static bool dispatch(State *s,Event e){if(*s==IDLE&&e==START){*s=RUN;return true;}if(*s==RUN&&e==PAUSE){*s=PAUSED;return true;}if(*s==PAUSED&&e==RESUME){*s=RUN;return true;}if(*s==RUN||*s==PAUSED)return active_parent(s,e);return false;}
int main(void){State s=IDLE;CHECK(dispatch(&s,START)&&s==RUN);CHECK(dispatch(&s,PAUSE)&&s==PAUSED);CHECK(dispatch(&s,RESUME)&&s==RUN);CHECK(dispatch(&s,STOP)&&s==IDLE);CHECK(dispatch(&s,START));CHECK(dispatch(&s,PAUSE));CHECK(dispatch(&s,TRIP)&&s==FAULT);CHECK(!dispatch(&s,START));puts("Child handling and parent STOP/TRIP: PASS");}
