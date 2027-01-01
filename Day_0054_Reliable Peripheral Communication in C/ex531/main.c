#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{char trace[16];size_t n;unsigned step,fail;} Bus;
static bool emit(Bus *b,char c){b->trace[b->n++]=c;b->trace[b->n]=0;return ++b->step!=b->fail;}
static bool readreg(Bus *b){const char seq[]="SWRsAN";bool ok=true;for(size_t i=0;i<sizeof seq-1U;++i){if(!emit(b,seq[i])){ok=false;break;}}(void)emit(b,'P');return ok;}
int main(void){Bus b={0};CHECK(readreg(&b)&&strcmp(b.trace,"SWRsANP")==0);printf("%s\n",b.trace);for(unsigned f=1;f<=6;++f){Bus x={.fail=f};CHECK(!readreg(&x)&&x.trace[x.n-1]=='P');}puts("Repeated START and STOP cleanup: PASS");}
