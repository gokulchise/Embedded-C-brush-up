#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {unsigned start,len;} Range;
typedef struct {Range r[8];size_t n;} FreeList;
static bool insert(FreeList *f,unsigned start,unsigned len)
{
    if(!f || f->n>8 || !len || start>=16 || len>16U-start)return false;
    FreeList next=*f;size_t i=0;
    while(i<next.n && next.r[i].start<start)++i;
    unsigned end=start+len;
    if(i && next.r[i-1].start+next.r[i-1].len>start)return false;
    if(i<next.n && end>next.r[i].start)return false;
    if(i && next.r[i-1].start+next.r[i-1].len==start){--i;next.r[i].len+=len;}
    else if(i<next.n && end==next.r[i].start){next.r[i].start=start;next.r[i].len+=len;}
    else{if(next.n==8)return false;memmove(next.r+i+1,next.r+i,(next.n-i)*sizeof(Range));next.r[i]=(Range){start,len};++next.n;}
    if(i+1<next.n && next.r[i].start+next.r[i].len==next.r[i+1].start){next.r[i].len+=next.r[i+1].len;memmove(next.r+i+1,next.r+i+2,(next.n-i-2)*sizeof(Range));--next.n;}
    *f=next;return true;
}
int main(void){FreeList f={0};assert(insert(&f,0,4));assert(insert(&f,8,4));assert(insert(&f,4,4));assert(f.n==1&&f.r[0].len==12);assert(!insert(&f,2,1)&&f.n==1);assert(insert(&f,12,4)&&f.r[0].len==16);puts("Two-sided coalescing, overlap rejection: PASS");}

