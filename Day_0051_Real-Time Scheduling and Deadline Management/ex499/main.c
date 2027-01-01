#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {uint32_t next,period;} Schedule;
static uint32_t due(Schedule *s,uint32_t now){uint32_t elapsed=now-s->next;if(!s->period||s->period>=UINT32_C(0x80000000)||elapsed>=UINT32_C(0x80000000))return 0;uint32_t count=elapsed/s->period+1U;s->next+=count*s->period;return count;}
int main(void){Schedule s={100,20};CHECK(due(&s,99)==0);CHECK(due(&s,167)==4&&s.next==180);s=(Schedule){UINT32_MAX-9,10};CHECK(due(&s,10)==3&&s.next==20);puts("4 due releases, 3 skipped if coalesced; next=180 ms; wrap: PASS");}
