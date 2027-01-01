#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{unsigned pulses,release_at;bool scl_ok,sda_high,stop;} Bus;
static bool recover(Bus *b){if(!b->scl_ok)return false;while(!b->sda_high&&b->pulses<9U){++b->pulses;if(b->pulses==b->release_at)b->sda_high=true;}if(!b->sda_high)return false;b->stop=true;return true;}
int main(void){Bus a={.release_at=4,.scl_ok=true};CHECK(recover(&a)&&a.pulses==4&&a.stop);Bus b={.scl_ok=true};CHECK(!recover(&b)&&b.pulses==9&&!b.stop);Bus c={0};CHECK(!recover(&c)&&c.pulses==0);puts("SDA release at pulse 4; 9-pulse limit and SCL stuck: PASS");}
