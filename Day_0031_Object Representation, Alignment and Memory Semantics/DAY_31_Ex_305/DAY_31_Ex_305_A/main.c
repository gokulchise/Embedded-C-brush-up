#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool consume(uint8_t *data,size_t capacity,size_t *len,size_t n) {
    if (!data||!len||*len>capacity||n>*len) return false;
    memmove(data,data+n,*len-n); *len-=n; return true;
}
int main(void) {
    uint8_t data[]={10,20,30,40,50}; size_t n=sizeof data;
    assert(!consume(data,sizeof data,&n,6)&&n==5&&data[0]==10);
    assert(consume(data,sizeof data,&n,2)&&n==3);
    assert(data[0]==30&&data[1]==40&&data[2]==50);
    printf("Remaining: %u %u %u\n",(unsigned)data[0],(unsigned)data[1],(unsigned)data[2]);
    assert(consume(data,sizeof data,&n,0)&&n==3); assert(consume(data,sizeof data,&n,3)&&n==0);
    n=6; assert(!consume(data,sizeof data,&n,0)&&n==6); puts("Overlap and bounds: PASS");
}
