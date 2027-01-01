#include "module.h"
#include "demo.h"

typedef struct {uint32_t rev;bool valid;} Slot;
static int select_slot(Slot a,Slot b){bool va=a.valid&&a.rev,vb=b.valid&&b.rev;if(!va&&!vb)return -1;if(!va)return 1;if(!vb)return 0;if(a.rev==b.rev)return -1;return a.rev>b.rev?0:1;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<32;++a)for(unsigned b=0;b<32;++b)for(unsigned mask=0;mask<4;++mask){unsigned x=(mask&1)?a:0,y=(mask&2)?b:0;int r=x==y?-1:x>y?0:1;CHECK(select_slot((Slot){a,(mask&1)!=0},(Slot){b,(mask&2)!=0})==r);++n;}printf("%u slot selections: PASS\n",n);}
