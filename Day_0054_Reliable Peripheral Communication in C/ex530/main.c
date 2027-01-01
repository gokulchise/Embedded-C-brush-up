#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{bool cs;unsigned calls,asserts,releases,fail;} Bus;
static bool transfer(Bus *b){CHECK(b->cs);return ++b->calls!=b->fail;}
static bool run(Bus *b){if(b->cs)return false;b->cs=true;++b->asserts;bool ok=true;for(unsigned i=0;i<3U;++i){if(!transfer(b)){ok=false;break;}}b->cs=false;++b->releases;return ok;}
int main(void){for(unsigned f=0;f<=3;++f){Bus b={.fail=f};CHECK(run(&b)==(f==0));CHECK(!b.cs&&b.asserts==1&&b.releases==1&&b.calls==(f?f:3));}puts("3 segments; CS held and released on every failure: PASS");}
