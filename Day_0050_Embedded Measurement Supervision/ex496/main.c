#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {uint32_t session,rev,stamp;int32_t value;unsigned failures;bool open,valid,run,fault,confirmed,known;} Supervisor;
static bool begin(Supervisor *s){if(s->open||s->session==UINT32_MAX||!s->known||s->confirmed)return false;++s->session;s->open=true;s->valid=false;s->run=false;s->failures=0;return true;}
static bool configure(Supervisor *s,uint32_t expected){if(!s->open||s->run||!s->known||s->confirmed||s->rev!=expected||expected==UINT32_MAX)return false;++s->rev;s->valid=false;return true;}
static bool fresh(const Supervisor *s,uint32_t now){return s->valid&&(uint32_t)(now-s->stamp)<100U;}
static bool sample(Supervisor *s,uint32_t session,uint32_t rev,uint32_t now,bool ok,int32_t value){if(!s->open||session!=s->session||rev!=s->rev)return false;if(ok){s->value=value;s->stamp=now;s->valid=true;s->failures=0;}else{if(s->failures<3)++s->failures;if(s->failures==3){s->fault=true;s->run=false;}}return true;}
static void poll(Supervisor *s,uint32_t now,bool safe){if(!safe||(s->run&&!fresh(s,now))){s->fault=true;s->run=false;}}
static bool start(Supervisor *s,uint32_t now,bool safe){if(!s->open||s->fault||!safe||!fresh(s,now)||!s->known||s->confirmed)return false;s->run=true;return true;}
static void feedback(Supervisor *s,bool known,bool actual){s->known=known;if(known)s->confirmed=actual;if(!known||actual!=s->run){s->fault=true;s->run=false;}}
static bool reset(Supervisor *s,uint32_t now,bool safe){if(!s->open||!safe||!fresh(s,now)||s->failures||!s->known||s->confirmed)return false;s->fault=false;s->run=false;return true;}
int main(void){Supervisor s={.known=true};CHECK(begin(&s));CHECK(configure(&s,0));CHECK(!sample(&s,0,1,0,true,365));CHECK(!sample(&s,1,0,0,true,365));CHECK(sample(&s,1,1,0,true,365));CHECK(start(&s,0,true));feedback(&s,true,true);CHECK(s.confirmed&&s.run);for(unsigned i=1;i<=3;++i)CHECK(sample(&s,1,1,i,false,0));CHECK(s.fault&&!s.run);CHECK(!reset(&s,3,true));feedback(&s,true,false);CHECK(sample(&s,1,1,4,true,400));CHECK(reset(&s,4,true)&&!s.run);CHECK(start(&s,4,true));poll(&s,104,true);CHECK(s.fault&&!s.run);feedback(&s,true,false);s.open=false;CHECK(begin(&s));CHECK(s.fault);CHECK(!sample(&s,1,1,105,true,500));CHECK(sample(&s,2,1,105,true,400));CHECK(!start(&s,105,true));CHECK(reset(&s,105,true));CHECK(start(&s,105,true));puts("Session/revision rejection, qualified fault, explicit restart, stale data: PASS");}
