#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {size_t n; uint16_t values[];} Packet;
static Packet *create(size_t n)
{
    if(n > (SIZE_MAX-sizeof(Packet))/sizeof(uint16_t)) return NULL;
    Packet *p=malloc(sizeof(Packet)+n*sizeof(uint16_t));
    if(!p)return NULL;
    p->n=n; for(size_t i=0;i<n;++i)p->values[i]=0;
    return p;
}
int main(void){Packet *p=create(3);assert(p && p->n==3 && p->values[2]==0);p->values[1]=3500;printf("Packet: count=%zu value=%u\n",p->n,(unsigned)p->values[1]);free(p);assert(!create(SIZE_MAX));p=create(0);assert(p && p->n==0);free(p);puts("Flexible array and overflow: PASS");}

