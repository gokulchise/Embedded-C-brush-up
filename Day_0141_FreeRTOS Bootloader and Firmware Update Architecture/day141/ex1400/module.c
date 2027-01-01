#include "module.h"
#include "demo.h"

typedef struct {uint8_t b[16];unsigned next;} Stage;
static bool write_chunk(Stage *s,unsigned off,const uint8_t *b,unsigned n){
 if(!b||!n||off>16||n>16-off||off>s->next)return false;
 if(off<s->next)return n<=s->next-off&&!memcmp(s->b+off,b,n);
 memcpy(s->b+off,b,n);s->next+=n;return true;
}

void run_demo(void)
{
unsigned cases=0;uint8_t b[16];for(unsigned i=0;i<16;++i)b[i]=(uint8_t)i;
for(unsigned used=0;used<=16;++used)for(unsigned off=0;off<=17;++off)for(unsigned n=0;n<=17;++n){
 Stage s={0};memcpy(s.b,b,used);s.next=used;
 uint8_t p[17]={0};for(unsigned i=0;i<17;++i)p[i]=(uint8_t)(off+i);
 bool ok=n&&off<=used&&off+n<=16&&(off==used||off+n<=used);
 CHECK(write_chunk(&s,off,p,n)==ok);CHECK(s.next==(ok&&off==used?used+n:used));++cases;
}
Stage s={0};CHECK(write_chunk(&s,0,b,4));uint8_t bad=99;CHECK(!write_chunk(&s,1,&bad,1));
printf("%u staging decisions; conflicting replay: PASS\n",cases);
}
