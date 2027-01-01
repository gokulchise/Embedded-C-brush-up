#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Coalesced event counters */
typedef struct{uint8_t count[4];unsigned pending;} Events;
static bool post(Events *e,unsigned id){if(id>=4)return false;if(e->count[id]<UINT8_MAX)++e->count[id];e->pending|=1U<<id;return true;}
static bool take(Events *e,unsigned *id,uint8_t *count){for(unsigned i=0;i<4;i++)if(e->pending&(1U<<i)){*id=i;*count=e->count[i];e->count[i]=0;e->pending&=~(1U<<i);return true;}return false;}

int main(void)
{
Events e={0};for(unsigned i=0;i<300;i++)assert(post(&e,2));assert(post(&e,0)&&!post(&e,4));unsigned id;uint8_t n;assert(take(&e,&id,&n)&&id==0&&n==1);assert(take(&e,&id,&n)&&id==2&&n==255);assert(!take(&e,&id,&n));puts("Saturation, coalescing and drain ordering: PASS");
return 0;
}
