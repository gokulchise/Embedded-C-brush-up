#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {OFF,READY,UNKNOWN} State;
typedef struct {State state;bool hardware_on;} Driver;
static bool init(Driver *d,bool ok){if(d->state!=OFF||!ok)return false;d->hardware_on=true;d->state=READY;return true;}
static bool shutdown(Driver *d,bool ok){if(d->state!=READY)return false;if(!ok){d->state=UNKNOWN;return false;}d->hardware_on=false;d->state=OFF;return true;}
static bool recover(Driver *d,bool ok){if(d->state!=UNKNOWN||!ok)return false;d->hardware_on=false;d->state=OFF;return true;}
int main(void){Driver d={0};CHECK(!init(&d,false));CHECK(init(&d,true));CHECK(!shutdown(&d,false)&&d.state==UNKNOWN);CHECK(!init(&d,true)&&!recover(&d,false));CHECK(recover(&d,true)&&!d.hardware_on);CHECK(init(&d,true)&&shutdown(&d,true));puts("Lifecycle, uncertain shutdown, recovery: PASS");}
