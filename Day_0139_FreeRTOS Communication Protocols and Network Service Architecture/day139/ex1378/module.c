#include "module.h"
#include "demo.h"

typedef struct {unsigned total,sent;bool fault;} Tx;
static bool progress(Tx *t,unsigned n){if(t->fault)return false;if(t->sent>t->total||n>t->total-t->sent){t->fault=true;return false;}t->sent+=n;return true;}
void run_demo(void){unsigned cases=0;for(unsigned total=0;total<=32;++total)for(unsigned sent=0;sent<=total;++sent)for(unsigned n=0;n<=33;++n){Tx t={total,sent,false};bool ok=n<=total-sent;CHECK(progress(&t,n)==ok);CHECK(t.sent==sent+(ok?n:0)&&t.fault==!ok);++cases;}printf("%u TX progress cases: PASS\n",cases);}
