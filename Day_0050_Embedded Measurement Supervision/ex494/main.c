#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {int32_t value;uint32_t revision;} Reading;
typedef struct {int32_t temp,volt;uint32_t revision;} Snapshot;
static bool publish(Snapshot *s,Reading a,Reading b,uint32_t current){if(!s||a.revision!=current||b.revision!=current)return false;*s=(Snapshot){a.value,b.value,current};return true;}
int main(void){Snapshot s={0};CHECK(publish(&s,(Reading){365,1},(Reading){3300,1},1));CHECK(!publish(&s,(Reading){400,2},(Reading){3200,1},2));CHECK(s.temp==365&&s.revision==1);CHECK(publish(&s,(Reading){400,2},(Reading){3200,2},2));puts("Mixed revisions rejected; coherent snapshot committed: PASS");}
