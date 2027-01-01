#include "module.h"
#include "demo.h"

typedef struct {uint32_t confirmed,trial,epoch;unsigned left;bool running;} Boot;
static bool install(Boot *b,uint32_t version,bool verified){
 if(!verified||b->trial||version<=b->confirmed)return false;
 b->trial=version;b->left=2;return true;
}
static uint32_t boot(Boot *b){
 b->running=false;
 if(b->trial&&b->left&&b->epoch!=UINT32_MAX){--b->left;++b->epoch;b->running=true;return b->trial;}
 b->trial=0;b->left=0;return b->confirmed;
}
static bool confirm(Boot *b,uint32_t token,bool healthy){
 if(!healthy||!b->running||!b->trial||token!=b->epoch)return false;
 b->confirmed=b->trial;b->trial=0;b->left=0;b->running=false;return true;
}

void run_demo(void)
{
unsigned cases=0;
for(unsigned h=0;h<65536;++h){Boot b={.confirmed=1};unsigned code=h;
 for(unsigned j=0;j<8;++j){unsigned op=code%4;code/=4;Boot old=b;
  if(op==0){bool ok=install(&b,old.confirmed+1,true);CHECK(ok==!old.trial);}
  else if(op==1){uint32_t v=boot(&b);CHECK(v==(old.trial&&old.left?old.trial:old.confirmed));}
  else if(op==2){CHECK(confirm(&b,old.epoch,true)==old.running);}
  else {CHECK(!confirm(&b,old.epoch+1,true));}
  CHECK(b.confirmed>=old.confirmed&&b.left<=2);CHECK(!b.running||b.trial);CHECK(!b.trial||b.trial>b.confirmed);++cases;
 }}
Boot b={.confirmed=1};CHECK(install(&b,2,true));CHECK(boot(&b)==2);CHECK(boot(&b)==2);CHECK(boot(&b)==1);CHECK(!confirm(&b,b.epoch,true));
CHECK(install(&b,3,true));CHECK(boot(&b)==3);CHECK(confirm(&b,b.epoch,true));CHECK(boot(&b)==3);
printf("%u boot state checks; rollback and confirmation: PASS\n",cases);
}
