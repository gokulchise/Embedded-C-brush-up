#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Integrated bounded industrial sensor service */
enum{N=3};
typedef struct{uint16_t raw[N];uint8_t count[N];unsigned valid,active,pending;} Service;
typedef struct{unsigned id;uint16_t raw;uint8_t count;bool active;} Report;
static const unsigned priority[N]={1,3,2};
static bool update(Service *s,unsigned id,uint16_t raw){if(!s||id>=N||raw>4095)return false;unsigned bit=1U<<id;s->raw[id]=raw;s->valid|=bit;if(raw>=3000&&!(s->active&bit)){s->active|=bit;s->pending|=bit;if(s->count[id]<UINT8_MAX)++s->count[id];}else if(raw<=2500)s->active&=~bit;return true;}
static bool report(Service *s,Report *out){if(!s||!out)return false;unsigned best=N;for(unsigned i=0;i<N;i++)if((s->pending&(1U<<i))&&(best==N||priority[i]>priority[best]))best=i;if(best==N)return false;*out=(Report){best,s->raw[best],s->count[best],(s->active&(1U<<best))!=0};s->count[best]=0;s->pending&=~(1U<<best);return true;}

int main(void)
{
unsigned checks=0;const uint16_t values[]={2000,2750,3500};for(unsigned code=0;code<100000;code++){Service s={0};bool active[N]={0},valid[N]={0};unsigned counts[N]={0};uint16_t raw[N]={0};unsigned x=code;for(unsigned j=0;j<5;j++){unsigned op=x%10;x/=10;if(op<9){unsigned id=op/3;uint16_t v=values[op%3];raw[id]=v;valid[id]=true;if(v==3500&&!active[id]){active[id]=true;++counts[id];}if(v==2000)active[id]=false;assert(update(&s,id,v));}else{unsigned best=N;const unsigned order[]={1,2,0};for(unsigned i=0;i<N;i++)if(counts[order[i]]){best=order[i];break;}Report r={99,99,99,false};assert(report(&s,&r)==(best!=N));if(best<N){assert(r.id==best&&r.raw==raw[best]&&r.count==counts[best]&&r.active==active[best]);counts[best]=0;}else assert(r.id==99&&r.raw==99&&r.count==99&&!r.active);}for(unsigned i=0;i<N;i++){assert(s.raw[i]==raw[i]&&s.count[i]==counts[i]);assert(((s.valid>>i)&1U)==(unsigned)valid[i]);assert(((s.active>>i)&1U)==(unsigned)active[i]);assert(((s.pending>>i)&1U)==(unsigned)(counts[i]!=0));}++checks;}}Service s={0};for(unsigned i=0;i<300;i++){assert(update(&s,1,3500));assert(update(&s,1,2000));}Service old=s;assert(!update(&s,3,0)&&!update(&s,1,4096));assert(s.valid==old.valid&&s.active==old.active&&s.pending==old.pending);for(unsigned i=0;i<N;i++)assert(s.raw[i]==old.raw[i]&&s.count[i]==old.count[i]);Report r;assert(report(&s,&r)&&r.id==1&&r.count==255&&r.raw==2000&&!r.active);assert(!report(&s,&r));printf("100000 histories; %u sensor service states; saturation and rollback: PASS\n",checks);
return 0;
}
