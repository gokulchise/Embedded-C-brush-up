#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool align_up(size_t offset,size_t alignment,size_t *out) {
    if (!out || alignment==0 || (alignment & (alignment-1))!=0) return false;
    size_t remainder=offset & (alignment-1);
    size_t add=remainder?alignment-remainder:0;
    if (offset>SIZE_MAX-add) return false;
    *out=offset+add; return true;
}
int main(void) {
    size_t r=0; assert(align_up(13,8,&r)&&r==16); printf("13 aligned to 8 = %zu\n",r);
    assert(!align_up(SIZE_MAX,8,&r)&&r==16); assert(!align_up(13,3,&r)&&r==16);
    assert(!align_up(13,0,&r)&&r==16); assert(!align_up(13,8,NULL));
    assert(align_up(SIZE_MAX,1,&r)&&r==SIZE_MAX); assert(align_up(16,8,&r)&&r==16);
    puts("Alignment and overflow: PASS");
}
