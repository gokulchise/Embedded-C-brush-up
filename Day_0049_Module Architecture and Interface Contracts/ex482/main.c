#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {unsigned owner;uint32_t token;} Lease;
static bool acquire(Lease *l,unsigned owner,uint32_t *out){if(!owner||!out||l->owner||l->token==UINT32_MAX)return false;l->owner=owner;*out=++l->token;return true;}
static bool release(Lease *l,unsigned owner,uint32_t token){if(!owner||l->owner!=owner||l->token!=token)return false;l->owner=0;return true;}
int main(void){Lease l={0};uint32_t a,b;CHECK(acquire(&l,1,&a));CHECK(!acquire(&l,2,&b));CHECK(!release(&l,2,a));CHECK(release(&l,1,a));CHECK(acquire(&l,1,&b));CHECK(!release(&l,1,a)&&l.owner==1);CHECK(release(&l,1,b));puts("Exclusive lease and stale release protection: PASS");}
