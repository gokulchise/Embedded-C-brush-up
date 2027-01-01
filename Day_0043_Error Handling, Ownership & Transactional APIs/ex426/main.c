#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {unsigned interval,gain;} Config;
typedef enum {OK,INVALID,IO_ERROR,UNKNOWN} Status;
typedef enum {NONE,FIRST,SECOND} Failure;
typedef struct {Config physical;Failure fail;bool rollback_fail,read_fail;unsigned writes;} Bus;
typedef struct {Config cached;bool known;} Service;
typedef struct {Status primary,cleanup;} Result;
static bool valid(Config c){return c.interval>=10&&c.interval<=1000&&c.gain>=1&&c.gain<=8;}
static Result apply(Service *s,Bus *b,Config next){
    if(!s->known)return (Result){UNKNOWN,OK};
    if(!valid(next))return (Result){INVALID,OK};
    Config old=s->cached;
    ++b->writes;
    /* Failure may occur after a physical write. */
    b->physical.interval=next.interval;
    bool fail=b->fail==FIRST;
    if(!fail){++b->writes;b->physical.gain=next.gain;fail=b->fail==SECOND;}
    if(!fail){s->cached=next;return (Result){OK,OK};}
    ++b->writes;
    if(b->rollback_fail){s->known=false;return (Result){IO_ERROR,IO_ERROR};}
    b->physical.interval=old.interval;
    ++b->writes;b->physical.gain=old.gain;
    return (Result){IO_ERROR,OK};
}
static Status reconcile(Service *s,const Bus *b){if(b->read_fail||!valid(b->physical)){s->known=false;return UNKNOWN;}s->cached=b->physical;s->known=true;return OK;}
int main(void){Service s={{100,1},true};Bus b={.physical={100,1}};Result r=apply(&s,&b,(Config){0,2});CHECK(r.primary==INVALID&&b.writes==0);r=apply(&s,&b,(Config){200,2});CHECK(r.primary==OK&&s.cached.interval==200&&b.physical.gain==2);for(Failure f=FIRST;f<=SECOND;f=(Failure)(f+1)){b.fail=f;r=apply(&s,&b,(Config){300,3});CHECK(r.primary==IO_ERROR&&r.cleanup==OK&&s.known&&s.cached.interval==200&&b.physical.interval==200&&b.physical.gain==2);}b.fail=SECOND;b.rollback_fail=true;r=apply(&s,&b,(Config){400,4});CHECK(r.primary==IO_ERROR&&r.cleanup==IO_ERROR&&!s.known&&s.cached.interval==200&&b.physical.interval==400);unsigned writes=b.writes;CHECK(apply(&s,&b,(Config){500,5}).primary==UNKNOWN&&b.writes==writes);b.read_fail=true;CHECK(reconcile(&s,&b)==UNKNOWN&&!s.known);b.read_fail=false;CHECK(reconcile(&s,&b)==OK&&s.known&&s.cached.interval==400&&s.cached.gain==4);b.fail=NONE;CHECK(apply(&s,&b,(Config){500,5}).primary==OK&&s.cached.interval==500&&b.physical.gain==5);printf("Final interval=%u gain=%u\n",s.cached.interval,s.cached.gain);puts("Validation, both write failures, compensation, unknown-state blocking and readback: PASS");}
