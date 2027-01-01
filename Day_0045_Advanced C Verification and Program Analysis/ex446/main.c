#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef enum{GOOD,BAD,CLEAR,TICK} Event;
typedef struct{unsigned bad,good;bool active,latched;} Latch;
static void step(Latch *l,Event e){
 if(e==BAD){l->good=0;if(l->bad<3)++l->bad;if(l->bad==3)l->active=true;}
 else if(e==GOOD){l->bad=0;if(l->good<2)++l->good;if(l->good==2)l->active=false;}
 else if(e==CLEAR&&!l->active)l->latched=false;
 if(l->active)l->latched=true;
}
typedef struct{Event samples[6];size_t n;bool active,latched;} Model;
static void model_step(Model *m,Event e){
 if(e==GOOD||e==BAD){CHECK(m->n<6);m->samples[m->n++]=e;size_t n=m->n;
  if(n>=3&&m->samples[n-1]==BAD&&m->samples[n-2]==BAD&&m->samples[n-3]==BAD){m->active=true;m->latched=true;}
  if(n>=2&&m->samples[n-1]==GOOD&&m->samples[n-2]==GOOD)m->active=false;
 }else if(e==CLEAR&&!m->active)m->latched=false;
}
int main(void){unsigned checks=0;for(unsigned seq=0;seq<4096;++seq){Latch l={0};Model m={0};unsigned bits=seq;for(unsigned i=0;i<6;++i){Event e=(Event)(bits%4U);bits/=4U;step(&l,e);model_step(&m,e);CHECK(l.active==m.active&&l.latched==m.latched);CHECK(!l.active||l.latched);++checks;}}
 Latch l={0};for(unsigned i=0;i<3;++i)step(&l,BAD);CHECK(l.active&&l.latched);step(&l,CLEAR);CHECK(l.active&&l.latched);step(&l,GOOD);step(&l,GOOD);CHECK(!l.active&&l.latched);step(&l,CLEAR);CHECK(!l.active&&!l.latched);printf("4096 sequences; %u model comparisons; explicit clear PASS\n",checks);}
