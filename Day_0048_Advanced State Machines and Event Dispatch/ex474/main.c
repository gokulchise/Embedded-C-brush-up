#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {bool powered,moving;} M;
static void power(M *m,bool on){m->powered=on;if(!on)m->moving=false;}
static bool motion(M *m,bool go){if(go&&!m->powered)return false;m->moving=go;return true;}
int main(void){M m={0};CHECK(!motion(&m,true));power(&m,true);CHECK(motion(&m,true));CHECK(m.moving);power(&m,false);CHECK(!m.moving);power(&m,true);CHECK(!m.moving);CHECK(motion(&m,true));CHECK(motion(&m,false));puts("Independent regions; power-loss constraint: PASS");}
