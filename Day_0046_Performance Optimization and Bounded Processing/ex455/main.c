#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
typedef struct{uint32_t gain,offset,scale,bias;} Config;
static bool refresh(Config *c,uint32_t gain,uint32_t offset){
    if(!c||gain<1||gain>1000||offset>1000)return false;
    Config next={gain,offset,gain*2U,offset*gain};*c=next;return true;
}
static uint64_t convert(const Config *c,uint32_t raw){return (uint64_t)raw*c->scale+c->bias;}
int main(void){Config c={0};CHECK(refresh(&c,3,10));CHECK(convert(&c,100)==630);
    CHECK(!refresh(&c,1001,0)&&convert(&c,100)==630);CHECK(refresh(&c,2,5));CHECK(convert(&c,100)==410);
    printf("Old=630 New=%" PRIu64 "\n",convert(&c,100));puts("Transactional refresh: PASS");}
