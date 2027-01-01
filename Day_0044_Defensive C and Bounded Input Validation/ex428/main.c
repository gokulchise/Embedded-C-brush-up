#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool copy_range(uint8_t *dst,size_t cap,const uint8_t *src,size_t len,size_t off,size_t n){
 if(!dst||!src||off>len||n>len-off||n>cap)return false;
 memmove(dst,src+off,n);return true;
}
int main(void){uint8_t b[]={10,20,30,40,50}; CHECK(copy_range(b,5,b,5,2,3)); CHECK(b[0]==30&&b[1]==40&&b[2]==50);uint8_t before[5];memcpy(before,b,5);CHECK(!copy_range(b,5,b,5,SIZE_MAX,1));CHECK(!copy_range(b,5,b,5,4,SIZE_MAX));CHECK(!copy_range(b,1,b,5,0,2));CHECK(!memcmp(b,before,5));puts("30 40 50; hostile offsets and overlap: PASS");}
