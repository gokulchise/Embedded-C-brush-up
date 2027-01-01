#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static uint32_t rnd(uint32_t *s){*s=*s*UINT32_C(1664525)+UINT32_C(1013904223);return *s;}
static uint8_t checksum(uint8_t init,const uint8_t *p,size_t n){for(size_t i=0;i<n;++i)init^=p[i];return init;}
static uint32_t run(uint32_t seed){uint32_t sig=0;for(unsigned t=0;t<2000;++t){uint8_t p[32];size_t n=rnd(&seed)%33U;for(size_t i=0;i<n;++i)p[i]=(uint8_t)(rnd(&seed)>>24);size_t split=rnd(&seed)%(n+1);uint8_t full=checksum(0,p,n);CHECK(full==checksum(checksum(0,p,split),p+split,n-split));sig=sig*UINT32_C(16777619)+full;}return sig;}
int main(int argc,char **argv){uint32_t seed=UINT32_C(12648430);if(argc>2)return EXIT_FAILURE;if(argc==2){const char *p=argv[1];if(!*p)return EXIT_FAILURE;seed=0;while(*p){if(*p<'0'||*p>'9')return EXIT_FAILURE;uint32_t d=(uint32_t)(*p++-'0');if(seed>(UINT32_MAX-d)/10U)return EXIT_FAILURE;seed=seed*10U+d;}}uint32_t sig=run(seed);CHECK(sig==run(seed));printf("Seed=%" PRIu32 " signature=%08" PRIX32 "; 2000 cases replayed: PASS\n",seed,sig);}
