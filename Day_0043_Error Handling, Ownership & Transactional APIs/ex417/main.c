#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {OK, INVALID, RANGE} Status;
static Status convert(unsigned raw,unsigned *mv){if(!mv)return INVALID;if(raw>4095U)return RANGE;*mv=(raw*3300U+2047U)/4095U;return OK;}
int main(void){unsigned mv=999;CHECK(convert(2048,&mv)==OK&&mv==1650);CHECK(convert(4096,&mv)==RANGE&&mv==1650);CHECK(convert(0,NULL)==INVALID);printf("ADC=%u mV; typed status and preservation: PASS\n",mv);}
