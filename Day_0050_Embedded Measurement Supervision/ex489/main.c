#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint32_t id; bool open; } Session;
static bool begin(Session *s){if(!s||s->open||s->id==UINT32_MAX)return false; ++s->id;s->open=true;return true;}
static bool admit(const Session *s,uint32_t id){return s&&s->open&&s->id==id;}
int main(void){Session s={0};CHECK(begin(&s));uint32_t old=s.id;CHECK(admit(&s,old));s.open=false;CHECK(!admit(&s,old));CHECK(begin(&s));CHECK(!admit(&s,old)&&admit(&s,2));s=(Session){UINT32_MAX,false};CHECK(!begin(&s));puts("Stale sessions and generation exhaustion: PASS");}
