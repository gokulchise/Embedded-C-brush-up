#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{unsigned next,owner;bool busy,expired;uint32_t since;} Bus;
static bool grant(Bus *b,unsigned ready,uint32_t now){if(b->busy)return false;for(unsigned i=0;i<3;++i){unsigned k=(b->next+i)%3U;if(ready&(1U<<k)){b->owner=k;b->next=(k+1U)%3U;b->busy=true;b->expired=false;b->since=now;return true;}}return false;}
static void poll(Bus *b,uint32_t now){if(b->busy&&(uint32_t)(now-b->since)>=10U)b->expired=true;}
static bool release(Bus *b,unsigned owner,bool quiet){if(!b->busy||b->owner!=owner||!quiet)return false;b->busy=false;return true;}
int main(void){Bus b={0};for(unsigned i=0;i<6;++i){CHECK(grant(&b,7,i)&&b.owner==i%3U);CHECK(!grant(&b,7,i));CHECK(release(&b,b.owner,true));}CHECK(grant(&b,1,UINT32_MAX));poll(&b,9);CHECK(b.expired&&!grant(&b,7,9)&&!release(&b,0,false));CHECK(release(&b,0,true));puts("Round robin, lease expiry and quiescence: PASS");}
