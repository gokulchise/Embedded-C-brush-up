#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {uint8_t *p;size_t n;} Owner;
static bool move(Owner *dst,Owner *src){if(!dst||!src||dst==src||dst->p||dst->n||!src->p||!src->n)return false;*dst=*src;*src=(Owner){0};return true;}
static void release(Owner *o){free(o->p);*o=(Owner){0};}
int main(void){Owner a={malloc(3),3},b={0},c={malloc(1),1};CHECK(a.p&&c.p);a.p[0]=42;CHECK(!move(&c,&a)&&a.p[0]==42);CHECK(!move(&a,&a));CHECK(move(&b,&a)&&!a.p&&!a.n&&b.n==3&&b.p[0]==42);CHECK(!move(&a,&a));release(&a);release(&b);release(&c);puts("Move ownership; occupied and self-move rejection: PASS");}
