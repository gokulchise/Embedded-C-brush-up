#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{bool valid;uint32_t id,arg,total,response,executions;} Server;
typedef enum{OK,CONFLICT,UNCERTAIN} Status;
static Status handle(Server *s,uint32_t id,uint32_t arg,uint32_t *out){if(s->valid&&id<=s->id){if(id!=s->id||arg!=s->arg)return CONFLICT;*out=s->response;return OK;}if(arg>UINT32_MAX-s->total||s->executions==UINT32_MAX)return CONFLICT;s->total+=arg;++s->executions;s->valid=true;s->id=id;s->arg=arg;s->response=s->total;*out=s->response;return OK;}
static Status run(Server *s,uint32_t id,uint32_t arg,unsigned drop,uint32_t *out,unsigned *attempts){for(unsigned i=0;i<3;++i){uint32_t candidate=0;*attempts=i+1U;Status st=handle(s,id,arg,&candidate);if(st!=OK)return st;if(i>=drop){*out=candidate;return OK;}}return UNCERTAIN;}
int main(void){Server s={0};uint32_t v=0;unsigned tries=0;CHECK(run(&s,1,7,1,&v,&tries)==OK&&tries==2&&v==7&&s.executions==1);printf("Lost reply: attempts=%u executions=%u total=%u\n",tries,(unsigned)s.executions,(unsigned)s.total);CHECK(run(&s,1,8,0,&v,&tries)==CONFLICT&&v==7);CHECK(run(&s,2,5,3,&v,&tries)==UNCERTAIN&&tries==3&&v==7&&s.total==12&&s.executions==2);CHECK(run(&s,2,5,0,&v,&tries)==OK&&v==12&&s.executions==2);puts("Conflict, bounded retry and uncertain result reconciliation: PASS");}
