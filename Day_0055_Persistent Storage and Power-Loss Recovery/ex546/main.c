#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define N 16U
typedef struct{uint8_t slot[2][N];} Flash;
typedef struct{uint32_t gen;uint16_t period;} Record;
static uint16_t crc(const uint8_t *p,size_t n){uint32_t c=65535;for(size_t i=0;i<n;++i){c^=(uint32_t)p[i]<<8;for(unsigned j=0;j<8;++j)c=((c<<1)^((c&32768U)?0x1021U:0U))&65535U;}return (uint16_t)c;}
static void encode(uint8_t p[N],Record r){memset(p,255,N);p[0]=0xA5;p[1]=1;for(unsigned i=0;i<4;++i)p[2+i]=(uint8_t)(r.gen>>(24U-8U*i));p[6]=(uint8_t)(r.period>>8);p[7]=(uint8_t)r.period;uint16_t c=crc(p,8);p[8]=(uint8_t)(c>>8);p[9]=(uint8_t)c;p[15]=0;}
static bool decode(const uint8_t p[N],Record *r){if(p[0]!=0xA5||p[1]!=1||p[15]!=0||crc(p,8)!=(uint16_t)(((unsigned)p[8]<<8)|p[9]))return false;for(size_t i=10;i<15;++i)if(p[i]!=255)return false;Record t={0};for(unsigned i=0;i<4;++i)t.gen=(t.gen<<8)|p[2+i];t.period=(uint16_t)(((unsigned)p[6]<<8)|p[7]);if(t.period<10||t.period>1000)return false;*r=t;return true;}
/* -1: no record, -2: conflicting/ambiguous records. */
static int boot(const Flash *f,Record *out){Record a,b;bool va=decode(f->slot[0],&a),vb=decode(f->slot[1],&b);if(!va&&!vb)return -1;if(va&&vb){uint32_t d=a.gen-b.gen;if(!d||d==UINT32_C(0x80000000))return -2;if(d<UINT32_C(0x80000000)){*out=a;return 0;}}else if(va){*out=a;return 0;}*out=b;return 1;}
/* cut is number of simulated elementary operations allowed. */
static bool save(Flash *f,uint16_t period,unsigned cut){if(period<10||period>1000)return false;Record old={0};int active=boot(f,&old);if(active==-2)return false;unsigned dst=active==0?1U:0U;Record next={active<0?0U:old.gen+1U,period};uint8_t p[N];encode(p,next);unsigned step=0;for(size_t i=0;i<N;++i){if(step++==cut)return false;f->slot[dst][i]=255;}for(size_t i=0;i<N-1U;++i){if(step++==cut)return false;f->slot[dst][i]&=p[i];}if(memcmp(f->slot[dst],p,N-1U)!=0)return false;if(step==cut)return false;f->slot[dst][15]&=p[15];Record check;return decode(f->slot[dst],&check)&&check.gen==next.gen&&check.period==period;}
int main(void){Flash base;memset(&base,255,sizeof base);Record r;CHECK(boot(&base,&r)==-1);CHECK(save(&base,100,32));CHECK(save(&base,200,32));for(unsigned cut=0;cut<=32;++cut){Flash f=base;CHECK(save(&f,300,cut)==(cut==32));CHECK(boot(&f,&r)>=0&&r.period==(cut==32?300:200));}Flash f=base;CHECK(save(&f,300,32));int idx=boot(&f,&r);CHECK(idx>=0&&r.period==300);f.slot[(unsigned)idx][6]^=1U;CHECK(boot(&f,&r)>=0&&r.period==200);CHECK(!save(&f,1001,32));encode(f.slot[0],(Record){UINT32_MAX,100});encode(f.slot[1],(Record){0,200});CHECK(boot(&f,&r)==1&&r.period==200);encode(f.slot[0],(Record){UINT32_C(0x80000000),100});CHECK(boot(&f,&r)==-2&&!save(&f,400,32));puts("33 power-cut boundaries; old/new recovery, CRC fallback and generation wrap: PASS");}
