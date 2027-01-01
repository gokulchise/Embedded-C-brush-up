#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
static bool discover(const char *s,size_t cap,size_t *out){if(!s||!out||!cap)return false;const char *end=memchr(s,0,cap);if(!end)return false;*out=(size_t)(end-s);return true;}
int main(void){char s[]={'A','B','\0','C'};size_t n=99;assert(discover(s,4,&n)&&n==2);assert(!discover(s,2,&n)&&n==2);assert(!discover(NULL,0,&n));printf("Length=%zu; unterminated input rejected: PASS\n",n);}
