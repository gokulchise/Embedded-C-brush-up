#include "module.h"
#include "demo.h"

enum {LEN=10};
typedef struct {uint8_t b[2][LEN];} Store;
typedef struct {uint32_t rev;uint16_t value;} Config;
static uint16_t crc(const uint8_t *p){uint32_t c=0xffff;for(unsigned i=0;i<7;++i){c^=(uint32_t)p[i]<<8;for(unsigned j=0;j<8;++j)c=((c<<1)^((c&0x8000)?0x1021U:0))&0xffff;}return (uint16_t)c;}
static void encode(Config c,uint8_t b[LEN]){b[0]=1;for(unsigned i=0;i<4;++i)b[i+1]=(uint8_t)(c.rev>>(24-8*i));b[5]=(uint8_t)(c.value>>8);b[6]=(uint8_t)c.value;uint16_t v=crc(b);b[7]=(uint8_t)(v>>8);b[8]=(uint8_t)v;b[9]=0;}
static bool decode(const uint8_t b[LEN],Config *out){if(b[0]!=1||b[9]!=0||crc(b)!=(((unsigned)b[7]<<8)|b[8]))return false;uint32_t rev=0;for(unsigned i=1;i<=4;++i)rev=(rev<<8)|b[i];uint16_t value=(uint16_t)(((unsigned)b[5]<<8)|b[6]);if(!rev||value>1000)return false;*out=(Config){rev,value};return true;}
static int recover(const Store *s,Config *out){Config a={0},b={0};bool x=decode(s->b[0],&a),y=decode(s->b[1],&b);if(!x&&!y)return -1;if(x&&y&&a.rev==b.rev)return -2;int id=!y||(x&&a.rev>b.rev)?0:1;*out=id==0?a:b;return id;}
/* cut=0: before erase, cut=1: after erase, cut=11: fully committed. */
static bool commit(Store *s,uint32_t expected,uint16_t value,unsigned cut){Config old={0};int id=recover(s,&old);if(id==-2||old.rev!=expected||expected==UINT32_MAX||value>1000||cut>11)return false;if(!cut)return false;unsigned dst=id==0?1U:0U;uint8_t b[LEN];encode((Config){expected+1,value},b);memset(s->b[dst],0xff,LEN);for(unsigned i=0;i<cut-1;++i)s->b[dst][i]&=b[i];return cut==11;}
void run_demo(void){unsigned n=0;for(unsigned v=0;v<=1000;++v){Store base;memset(&base,0xff,sizeof base);CHECK(commit(&base,0,500,11));CHECK(commit(&base,1,600,11));for(unsigned cut=0;cut<=11;++cut){Store s=base;CHECK(commit(&s,2,(uint16_t)v,cut)==(cut==11));Config out;CHECK(recover(&s,&out)>=0);CHECK(out.rev==(cut==11?3U:2U)&&out.value==(cut==11?v:600));++n;}}
Store s;memset(&s,0xff,sizeof s);CHECK(commit(&s,0,500,11));Config out;CHECK(recover(&s,&out)==0);for(unsigned i=0;i<80;++i){Store bad=s;bad.b[0][i/8]^=(uint8_t)(1U<<(i%8));CHECK(recover(&bad,&out)==-1);}CHECK(!commit(&s,0,600,11));memcpy(s.b[1],s.b[0],LEN);CHECK(recover(&s,&out)==-2);CHECK(!commit(&s,1,600,11));printf("%u simulated power-cut cases; 80 bit corruptions; ambiguous revision rejection: PASS\n",n);}
