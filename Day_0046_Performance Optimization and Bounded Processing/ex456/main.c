#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#define WINDOW 4U
typedef struct {uint64_t sq[WINDOW],sum;size_t next,count;} Monitor;
static void push(Monitor *m,uint16_t v){uint64_t s=(uint64_t)v*v;
    if(m->count==WINDOW)m->sum-=m->sq[m->next];else ++m->count;
    m->sq[m->next]=s;m->sum+=s;m->next=(m->next+1U)%WINDOW;}
static bool alarm(const Monitor *m,uint32_t threshold){return m->count==WINDOW&&m->sum>(uint64_t)threshold*WINDOW;}
static size_t process(Monitor *m,const uint16_t *a,size_t n,size_t *cursor,size_t budget){size_t w=0;
    while(w<budget&&*cursor<n){push(m,a[*cursor]);++*cursor;++w;}return w;}
int main(void){const uint16_t a[]={10,20,30,40,50,60,0,0};Monitor m={0};size_t pos=0;
    CHECK(process(&m,a,8,&pos,0)==0&&pos==0);
    const uint64_t expected[]={500,3000,8600,6100};const bool alarms[]={false,false,true,true};
    for(size_t i=0;i<4;++i){CHECK(process(&m,a,8,&pos,2)==2);CHECK(m.sum==expected[i]);CHECK(alarm(&m,1000)==alarms[i]);printf("Processed=%zu energy=%" PRIu64 " alarm=%s\n",pos,m.sum,alarm(&m,1000)?"ON":"OFF");}
    CHECK(process(&m,a,8,&pos,2)==0);
    for(unsigned i=0;i<4;++i)push(&m,UINT16_MAX);
    CHECK(m.sum==UINT64_C(17179344900));puts("Budget, rolling energy and maximum samples: PASS");}
