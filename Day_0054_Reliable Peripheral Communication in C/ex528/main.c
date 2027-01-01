#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool update(bool *paused,unsigned n){if(!paused||n>16U)return false;if(n>=12U)*paused=true;else if(n<=6U)*paused=false;return true;}
int main(void){bool p=false; CHECK(update(&p,11)&&!p);CHECK(update(&p,12)&&p);CHECK(update(&p,16)&&p);CHECK(update(&p,7)&&p);CHECK(!update(&p,17)&&p);CHECK(update(&p,6)&&!p);puts("Pause=12 resume=6 headroom=4; hysteresis: PASS");}
