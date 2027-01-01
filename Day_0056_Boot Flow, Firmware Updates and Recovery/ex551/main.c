#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){Assembly a={.total=6};const uint8_t p[]="ABCDEF";CHECK(append(&a,0,p,3));CHECK(!append(&a,4,p,2));CHECK(!append(&a,0,p,3));CHECK(!append(&a,3,p,4));CHECK(a.used==3);CHECK(append(&a,3,p+3,3));CHECK(a.used==6&&!memcmp(a.data,p,6));printf("%.*s; offset and extent checks: PASS\n",6,(char*)a.data);}
