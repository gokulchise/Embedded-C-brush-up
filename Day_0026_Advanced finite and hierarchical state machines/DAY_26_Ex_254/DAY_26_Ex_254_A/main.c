#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "flash.h"
#define ENTRY 4U
static bool append(Flash *f,uint8_t code,uint8_t value,size_t budget)
{
    const uint8_t p[]={code,value,(uint8_t)(code^value),0xA5U};
    for(size_t a=0;a<FLASH_SIZE;a+=ENTRY){
        bool empty=true;for(size_t j=0;j<ENTRY;j++)if(f->bytes[a+j]!=0xFFU)empty=false;
        if(empty){for(size_t j=0;j<ENTRY;j++)if(j>=budget||!flash_program(f,a+j,p[j]))return false;return true;}
    }return false;
}
static size_t scan(const Flash *f)
{
    size_t n=0;for(size_t a=0;a<FLASH_SIZE;a+=ENTRY){const uint8_t *p=f->bytes+a;
        if(p[3]==0xA5U&&(uint8_t)(p[0]^p[1])==p[2]){++n;printf("Code=%u Value=%u\n",(unsigned)p[0],(unsigned)p[1]);}}
    return n;
}
int main(void)
{
    Flash f;flash_init(&f);assert(append(&f,1,10,4));assert(!append(&f,2,20,2));assert(append(&f,3,30,4));assert(scan(&f)==2U);
    for(size_t i=3;i<FLASH_SIZE/ENTRY;i++) {
        assert(append(&f,4,40,4));
    }
    assert(!append(&f,5,50,4));
    puts("Torn record skipped; full journal rejected: PASS");
}
