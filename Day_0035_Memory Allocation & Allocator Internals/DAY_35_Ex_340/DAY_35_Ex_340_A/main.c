#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include <stdalign.h>
typedef struct {unsigned char *base;size_t cap,used;} Arena;
static void *take(Arena *a,size_t n,size_t alignment)
{
    if(!a || !a->base || !n || !alignment || (alignment&(alignment-1U)) || _Alignof(max_align_t)%alignment!=0U || a->used>a->cap)return NULL;
    size_t rem=a->used&(alignment-1U), pad=rem?alignment-rem:0U;
    if(pad>a->cap-a->used || n>a->cap-a->used-pad)return NULL;
    size_t off=a->used+pad;a->used=off+n;return a->base+off;
}
int main(void){Arena a={malloc(64),64,0};assert(a.base);unsigned char *byte=take(&a,1,1);uint32_t *word=take(&a,sizeof(uint32_t),_Alignof(uint32_t));assert(byte && word);*byte=7;*word=3500;assert(*byte==7 && *word==3500);assert((uintptr_t)word%_Alignof(uint32_t)==0U);size_t before=a.used;assert(!take(&a,64,1) && a.used==before);a.used=0;assert(take(&a,64,1)==a.base);free(a.base);puts("Aligned bump allocation, exhaustion and reset: PASS");}

