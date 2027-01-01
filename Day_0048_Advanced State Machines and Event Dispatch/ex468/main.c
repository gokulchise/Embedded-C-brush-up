#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {bool running;unsigned starts;} Motor;
static bool start(Motor *m,bool ready,bool interlock){if(!m||m->running||!ready||!interlock||m->starts==UINT_MAX)return false; m->running=true;++m->starts;return true;}
int main(void){for(unsigned i=0;i<8;i++){Motor m={(i&4U)!=0,10};bool ok=(i==3);CHECK(start(&m,(i&1U)!=0,(i&2U)!=0)==ok);CHECK(m.running==((i&4U)!=0||ok));CHECK(m.starts==10U+(unsigned)ok);} puts("8 guard combinations; rejection preserves state: PASS");}
