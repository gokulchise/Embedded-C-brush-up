#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef struct{size_t bytes;size_t slots[3];bool used[3];} Pool;
static bool admit(Pool *p,size_t n,size_t *id){if(!p||!id||p->bytes>16||n>16-p->bytes)return false;for(size_t i=0;i<3;++i)if(!p->used[i]){p->used[i]=true;p->slots[i]=n;p->bytes+=n;*id=i;return true;}return false;}
static bool release(Pool *p,size_t id){if(!p||id>=3||!p->used[id]||p->slots[id]>p->bytes)return false;p->bytes-=p->slots[id];p->used[id]=false;p->slots[id]=0;return true;}
int main(void){Pool p={0};size_t a,b,c,id=99;CHECK(admit(&p,8,&a));CHECK(!admit(&p,9,&id)&&id==99);CHECK(admit(&p,4,&b)&&admit(&p,1,&c));CHECK(!admit(&p,1,&id));CHECK(release(&p,b)&&!release(&p,b));CHECK(admit(&p,7,&id)&&p.bytes==16);CHECK(release(&p,a)&&release(&p,c)&&release(&p,id)&&p.bytes==0);puts("Independent byte/job quotas and release: PASS");}
