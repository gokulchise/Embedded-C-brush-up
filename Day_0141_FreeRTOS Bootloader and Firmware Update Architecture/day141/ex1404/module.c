#include "module.h"
#include "demo.h"

typedef bool (*Commit)(void *,unsigned);
typedef struct {unsigned left;bool locked;} Trial;
static bool reserve(Trial *t,Commit commit,void *ctx){
 if(t->locked||!t->left||!commit)return false;
 if(!commit(ctx,t->left-1)){t->locked=true;return false;}
 --t->left;return true;
}
typedef struct {unsigned durable,calls;bool ok;} Mock;
static bool save(void *ctx,unsigned n){Mock *m=ctx;++m->calls;if(m->ok)m->durable=n;return m->ok;}

void run_demo(void)
{
unsigned cases=0;for(unsigned left=0;left<8;++left)for(unsigned locked=0;locked<2;++locked)for(unsigned ok=0;ok<2;++ok){
 Trial t={left,locked!=0};Mock m={left,0,ok!=0};bool allowed=left&&!locked&&ok;
 CHECK(reserve(&t,save,&m)==allowed);CHECK(t.left==(allowed?left-1:left));CHECK(m.durable==t.left);
 CHECK(m.calls==(left&&!locked?1U:0U));CHECK(t.locked==(locked|| (left&&!ok)));
 ++cases;}
printf("%u durable reservation cases: PASS\n",cases);
}
