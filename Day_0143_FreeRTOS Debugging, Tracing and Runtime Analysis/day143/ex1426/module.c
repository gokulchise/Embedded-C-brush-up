#include "module.h"
#include "demo.h"

typedef struct {bool active;uint32_t start,max,miss;} Job;
typedef struct {Job jobs[3];uint32_t invalid;} Trace;
static const uint32_t deadlines[3]={3,5,7};
static bool event(Trace *t,unsigned id,bool finish,uint32_t now){
 if(id>=3||t->jobs[id].active!=finish){if(t->invalid<UINT32_MAX)++t->invalid;return false;}
 Job *j=&t->jobs[id];if(!finish){j->start=now;j->active=true;return true;}
 uint32_t d=now-j->start;j->active=false;if(d>j->max)j->max=d;if(d>deadlines[id]&&j->miss<UINT32_MAX)++j->miss;return true;
}

void run_demo(void)
{
unsigned checks=0;for(unsigned h=0;h<46656;++h){Trace t={0};int start[3]={-1,-1,-1};unsigned max[3]={0},miss[3]={0},invalid=0,k=h;for(unsigned i=0;i<6;++i){unsigned op=k%6;k/=6;unsigned id=op%3;bool finish=op>=3;unsigned now=i*2;bool ok=finish?start[id]>=0:start[id]<0;CHECK(event(&t,id,finish,UINT32_MAX-3+now)==ok);if(!ok)++invalid;else if(!finish)start[id]=(int)now;else{unsigned d=now-(unsigned)start[id];if(d>max[id])max[id]=d;if(d>3+2*id)++miss[id];start[id]=-1;}for(unsigned j=0;j<3;++j)CHECK(t.jobs[j].active==(start[j]>=0)&&t.jobs[j].max==max[j]&&t.jobs[j].miss==miss[j]);CHECK(t.invalid==invalid);++checks;}}Trace t={0};CHECK(event(&t,0,false,0));CHECK(event(&t,0,true,3)&&t.jobs[0].miss==0);CHECK(event(&t,0,false,4));CHECK(event(&t,0,true,8)&&t.jobs[0].miss==1);printf("%u trace supervisor states; deadline boundaries: PASS\n",checks);
}
