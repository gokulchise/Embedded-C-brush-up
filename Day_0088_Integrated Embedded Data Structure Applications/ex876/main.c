#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Integrated diagnostic event manager */
enum{N=4};
typedef struct{unsigned active,pending;uint8_t count[N];} Manager;
typedef struct{unsigned id;uint8_t occurrences;bool active;} Report;
static const unsigned severity[N]={1,3,2,3};
static bool update(Manager *m,unsigned id,bool on){if(!m||id>=N)return false;unsigned bit=1U<<id;if(on){if(!(m->active&bit)){m->pending|=bit;if(m->count[id]<UINT8_MAX)++m->count[id];}m->active|=bit;}else m->active&=~bit;return true;}
static bool dispatch(Manager *m,Report *out){if(!m||!out)return false;unsigned best=N;for(unsigned i=0;i<N;i++)if((m->pending&(1U<<i))&&(best==N||severity[i]>severity[best]))best=i;if(best==N)return false;*out=(Report){best,m->count[best],(m->active&(1U<<best))!=0};m->pending&=~(1U<<best);m->count[best]=0;return true;}

int main(void)
{
unsigned checks=0;for(unsigned code=0;code<59049;code++){Manager m={0};bool a[N]={0};unsigned c[N]={0},x=code;for(unsigned step=0;step<5;step++){unsigned op=x%9;x/=9;if(op<8){unsigned id=op/2;bool on=(op%2)!=0;if(on&&!a[id])++c[id];a[id]=on;assert(update(&m,id,on));}else{unsigned best=N;for(int p=3;p>=1&&best==N;p--)for(unsigned j=0;j<N;j++)if(c[j]&&severity[j]==(unsigned)p){best=j;break;}Report r={99,99,false};assert(dispatch(&m,&r)==(best!=N));if(best!=N){assert(r.id==best&&r.occurrences==c[best]&&r.active==a[best]);c[best]=0;}else assert(r.id==99&&r.occurrences==99);}for(unsigned j=0;j<N;j++){assert(((m.active>>j)&1U)==(unsigned)a[j]);assert(((m.pending>>j)&1U)==(unsigned)(c[j]>0));assert(m.count[j]==c[j]);}++checks;}}Manager m={0};for(unsigned i=0;i<300;i++){assert(update(&m,1,true));assert(update(&m,1,false));}Report r;assert(dispatch(&m,&r)&&r.occurrences==255&&!r.active);assert(!update(&m,4,true));printf("59049 histories; %u diagnostic states; saturation: PASS\n",checks);
return 0;
}
