#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static bool set(uint64_t *s,unsigned id,bool on){if(id>=64U)return false;uint64_t mask=UINT64_C(1)<<id;if(on)*s|=mask;else *s&=~mask;return true;}
static bool has(uint64_t s,unsigned id){return id<64U&&(s&(UINT64_C(1)<<id))!=0;}
int main(void){uint64_t a=0,b=0;assert(set(&a,1,true)&&set(&a,63,true));assert(set(&b,1,true)&&set(&b,2,true));assert(!set(&a,64,true));assert(has(a|b,63)&&has(a|b,2));assert(a&b);assert(has(a&~b,63)&&!has(a&~b,1));assert(set(&a,63,false)&&!has(a,63));puts("Union, intersection, difference and bit 63: PASS");}
