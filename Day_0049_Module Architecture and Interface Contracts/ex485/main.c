#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef bool (*Read)(void *,int *);
typedef struct {Read temp,volt;void *tctx,*vctx;} Backend;
typedef struct {int temp,volt;uint32_t version;} Snapshot;
static bool update(const Backend *b,Snapshot *s){if(!b||!s||!b->temp||!b->volt||s->version==UINT32_MAX)return false;Snapshot next={.version=s->version+1};if(!b->temp(b->tctx,&next.temp)||!b->volt(b->vctx,&next.volt))return false;*s=next;return true;}
static bool mock(void *ctx,int *out){if(!ctx)return false;*out=*(int *)ctx;return true;}
int main(void){int t=365,v=3300;Backend b={mock,mock,&t,&v};Snapshot s={0};CHECK(update(&b,&s)&&s.temp==365&&s.volt==3300&&s.version==1);t=400;b.vctx=NULL;CHECK(!update(&b,&s)&&s.temp==365&&s.volt==3300&&s.version==1);b.vctx=&v;CHECK(update(&b,&s)&&s.temp==400&&s.version==2);puts("Two-channel snapshot; second-read failure rollback: PASS");}
