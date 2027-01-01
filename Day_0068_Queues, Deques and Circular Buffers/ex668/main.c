/* Exercise 668: Reserved-slot circular buffer */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=8};typedef struct{uint8_t a[CAP];size_t head,tail;}Ring;
static bool push(Ring*r,uint8_t v){size_t next=(r->head+1)%CAP;if(next==r->tail)return false;r->a[r->head]=v;r->head=next;return true;}
static bool pop(Ring*r,uint8_t*v){if(r->head==r->tail||!v)return false;*v=r->a[r->tail];r->tail=(r->tail+1)%CAP;return true;}
int main(void){Ring r={0};uint8_t v=99;for(unsigned j=0;j<32;++j){for(unsigned i=0;i<7;++i)assert(push(&r,(uint8_t)(j+i)));assert(!push(&r,0));for(unsigned i=0;i<7;++i)assert(pop(&r,&v)&&v==j+i);assert(!pop(&r,&v));}puts("32 fill/drain cycles; usable capacity=7: PASS");}
