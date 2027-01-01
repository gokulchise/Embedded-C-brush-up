#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){uint32_t f=7;CHECK(snapshot(&f,3)==3&&f==4);CHECK(snapshot(&f,3)==0&&f==4);puts("Captured=3 remaining=4; selective acknowledgement: PASS");}
