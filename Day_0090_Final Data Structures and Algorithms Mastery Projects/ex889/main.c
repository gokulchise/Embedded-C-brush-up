#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Fragment-safe fixed-length stream parser */
typedef struct{uint8_t a[3];size_t n;bool active;} Parser;
static bool feed(Parser *p,uint8_t b,uint8_t out[2]){if(!p->active){if(b==0xA5){p->active=true;p->n=0;}return false;}p->a[p->n++]=b;if(p->n!=3)return false;p->active=false;p->n=0;if((uint8_t)(p->a[0]^p->a[1])!=p->a[2])return false;out[0]=p->a[0];out[1]=p->a[1];return true;}

int main(void)
{
uint8_t a[]={0,0xA5,1,2,3,0xA5,3,4,0,0xA5,0xA5,2,0xA7};for(size_t split=0;split<=sizeof a;split++){Parser p={0};uint8_t out[2];unsigned got=0;for(unsigned part=0;part<2;part++){size_t l=part?split:0,r=part?sizeof a:split;for(size_t i=l;i<r;i++)if(feed(&p,a[i],out)){assert(got<2&&out[0]==(got?0xA5:1)&&out[1]==2);++got;}}assert(got==2&&!p.active);}puts("14 fragmentation splits; valid/invalid frames: PASS");
return 0;
}
