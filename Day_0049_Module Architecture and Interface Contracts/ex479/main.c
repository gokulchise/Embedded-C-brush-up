#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
enum {CAP_READ=1};
typedef bool (*Read)(void *,int *);
typedef struct {unsigned version;size_t size;unsigned caps;Read read;} Ops;
static bool get(const Ops *o,void *ctx,int *out){if(!o||!out||o->version!=1||o->size<sizeof *o||!(o->caps&CAP_READ)||!o->read)return false;int v=0;if(!o->read(ctx,&v))return false;*out=v;return true;}
static bool read_mock(void *ctx,int *out){if(!ctx)return false;*out=*(int *)ctx;return true;}
int main(void){Ops o={1,sizeof(Ops),CAP_READ,read_mock};int input=365,out=0;CHECK(get(&o,&input,&out)&&out==365);o.version=2;CHECK(!get(&o,&input,&out));o.version=1;o.size=1;CHECK(!get(&o,&input,&out));o.size=sizeof o;o.caps=0;CHECK(!get(&o,&input,&out));o.caps=CAP_READ;o.read=NULL;CHECK(!get(&o,&input,&out)&&out==365);puts("Version, extent, capability and callback: PASS");}
