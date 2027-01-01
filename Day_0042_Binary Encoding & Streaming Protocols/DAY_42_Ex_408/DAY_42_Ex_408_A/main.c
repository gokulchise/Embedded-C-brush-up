#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t a[]={0,15};Writer w={a,16,0};CHECK(write_bits(&w,3,5));CHECK(write_bits(&w,9,294));CHECK(a[0]==0xB2&&a[1]==0x6F);CHECK(!write_bits(&w,3,8)&&w.pos==12&&a[1]==0x6F);CHECK(!write_bits(&w,5,0)&&w.pos==12);printf("%02X %02X; field fit and preservation: PASS\n",(unsigned)a[0],(unsigned)a[1]);}
