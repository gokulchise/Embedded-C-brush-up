#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{bool valid;uint32_t id,arg,response,count;} Server;
static bool request(Server *s,uint32_t id,uint32_t arg,uint32_t *out){if(!out)return false;if(s->valid&&id<=s->id){if(id!=s->id||arg!=s->arg)return false;*out=s->response;return true;}if(arg>1000||s->count==UINT32_MAX)return false;s->valid=true;s->id=id;s->arg=arg;s->response=arg*2U;++s->count;*out=s->response;return true;}
int main(void){Server s={0};uint32_t v=0;CHECK(request(&s,10,100,&v)&&v==200);CHECK(request(&s,10,100,&v)&&s.count==1);CHECK(!request(&s,10,101,&v)&&v==200);CHECK(!request(&s,9,100,&v));CHECK(request(&s,11,200,&v)&&s.count==2);puts("Duplicate replay, conflict and older ID rejection: PASS");}
