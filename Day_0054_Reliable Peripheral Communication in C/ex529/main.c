#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum{RX,TX,GUARD} State;
typedef struct{State state;uint32_t since;bool drive;} Link;
static bool start(Link *l){if(l->state!=RX)return false;l->state=TX;l->drive=true;return true;}
static void poll(Link *l,uint32_t now,bool tc){if(l->state==TX&&tc){l->state=GUARD;l->since=now;}else if(l->state==GUARD&&(uint32_t)(now-l->since)>=2U){l->state=RX;l->drive=false;}}
int main(void){Link l={0};CHECK(start(&l));poll(&l,UINT32_MAX-1U,false);CHECK(l.drive&&l.state==TX);poll(&l,UINT32_MAX,true);CHECK(l.drive&&l.state==GUARD&&!start(&l));poll(&l,0,false);CHECK(l.drive);poll(&l,1,false);CHECK(!l.drive&&l.state==RX);puts("TX complete, 2-tick guard and wrap: PASS");}
