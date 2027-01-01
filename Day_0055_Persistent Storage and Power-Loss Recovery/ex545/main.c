#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{unsigned saved,pending,writes;uint32_t since;bool dirty;} Config;
static void update(Config *c,unsigned value,uint32_t now){if(value!=c->pending){c->pending=value;c->since=now;c->dirty=value!=c->saved;}}
static void poll(Config *c,uint32_t now){if(c->dirty&&(uint32_t)(now-c->since)>=50U){c->saved=c->pending;++c->writes;c->dirty=false;}}
int main(void){Config c={0};update(&c,100,0);update(&c,200,20);update(&c,200,30);poll(&c,69);CHECK(!c.writes);poll(&c,70);CHECK(c.writes==1&&c.saved==200);update(&c,300,80);update(&c,200,90);poll(&c,200);CHECK(c.writes==1);puts("Illustrative budget=20000 erases; coalesced writes=1: PASS");}
