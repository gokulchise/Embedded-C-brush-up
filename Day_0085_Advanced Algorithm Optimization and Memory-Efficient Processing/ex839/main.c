#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Packed boolean status table */
typedef struct { uint8_t bits[8]; } Flags;
static bool set(Flags *f,size_t i,bool on){
    if(!f||i>=64)return false;
    uint8_t bit=(uint8_t)(1U<<(i%8));
    if(on)f->bits[i/8]|=bit; else f->bits[i/8]&=(uint8_t)~bit;
    return true;
}
static bool get(const Flags *f,size_t i,bool *out){
    if(!f||!out||i>=64)return false;
    *out=(f->bits[i/8]&(1U<<(i%8)))!=0;return true;
}

int main(void)
{
Flags f={0};bool v;
for(size_t i=0;i<64;i++)assert(set(&f,i,i%2==0));
for(size_t i=0;i<64;i++)assert(get(&f,i,&v)&&v==(i%2==0));
for(size_t i=0;i<64;i++)assert(set(&f,i,false));
for(size_t i=0;i<64;i++)assert(get(&f,i,&v)&&!v);
assert(!set(&f,64,true)&&!get(&f,64,&v));
puts("64 flags in 8 bytes; bounds and clear: PASS");
return 0;
}
