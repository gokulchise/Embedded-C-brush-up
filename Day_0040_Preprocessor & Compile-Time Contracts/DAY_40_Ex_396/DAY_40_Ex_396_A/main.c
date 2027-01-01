#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
typedef struct{unsigned rpm;bool running;} Motor;
static bool config(Motor *m,const uint8_t *p){unsigned rpm=(unsigned)p[0]*256U+p[1];if(m->running||rpm==0U||rpm>3000U)return false;m->rpm=rpm;return true;}
static bool start(Motor *m,const uint8_t *p){(void)p;if(!m->rpm)return false;m->running=true;return true;}
static bool stop(Motor *m,const uint8_t *p){(void)p;m->running=false;return true;}
#ifdef BAD_DUP
#define STOP_ID 16
#else
#define STOP_ID 42
#endif
#define LIST(X) X(CONFIG,16,2,config) X(START,32,0,start) X(STOP,STOP_ID,0,stop)
#define ENUM(n,id,l,f) CMD_##n=id,
enum{LIST(ENUM)};
#define VALID(n,id,l,f) _Static_assert((id)>=0&&(id)<=255&&(l)>=0&&(l)<=8,"invalid registry field");
LIST(VALID)
typedef bool(*Handler)(Motor *,const uint8_t *);
typedef struct{const char *name;size_t len;Handler fn;} Entry;
#define CASE(n,id,l,f) case CMD_##n: *out=(Entry){#n,l,f};return true;
static bool entry(unsigned id,Entry *out){switch(id){LIST(CASE) default:return false;}}
static bool dispatch(Motor *m,unsigned id,const uint8_t *p,size_t len){Entry e;if(!m||!entry(id,&e)||len!=e.len||(len&&!p))return false;Motor candidate=*m;if(!e.fn(&candidate,p))return false;*m=candidate;return true;}
int main(void){Motor m={0};uint8_t speed[]={4,176},bad[]={0,0};assert(!dispatch(&m,CMD_START,NULL,0));assert(!dispatch(&m,CMD_CONFIG,speed,1));assert(!dispatch(&m,CMD_CONFIG,bad,2));assert(dispatch(&m,CMD_CONFIG,speed,2));assert(dispatch(&m,CMD_START,NULL,0));assert(!dispatch(&m,CMD_CONFIG,speed,2)&&m.running&&m.rpm==1200);assert(!dispatch(&m,255,NULL,0));printf("RUNNING at %u RPM\n",m.rpm);assert(dispatch(&m,CMD_STOP,NULL,0)&&!m.running);puts("Generated registry and transactional dispatch: PASS");}
