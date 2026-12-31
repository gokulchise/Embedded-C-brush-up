#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint8_t wire[8]; size_t used, limit; bool fail; } Uart;
typedef enum { PENDING,DONE,IO_ERROR } Result;
static Result poll(Uart *u,const uint8_t *data,size_t len,size_t *sent)
{
    if(!u || !sent || (!data && len) || *sent>len) return IO_ERROR;
    if(*sent==len) return DONE;
    if(u->fail) return IO_ERROR;
    size_t n=len-*sent; if(n>u->limit) n=u->limit;
    if(n>sizeof u->wire-u->used) n=sizeof u->wire-u->used;
    if(n) { memcpy(u->wire+u->used,data+*sent,n); u->used+=n; *sent+=n; }
    return *sent==len?DONE:PENDING;
}
int main(void)
{
    const uint8_t msg[]={1,2,3,4,5}; Uart u={.limit=2}; size_t sent=0;
    CHECK(poll(&u,msg,5,&sent)==PENDING && sent==2);
    u.limit=0; CHECK(poll(&u,msg,5,&sent)==PENDING && sent==2);
    u.fail=true; CHECK(poll(&u,msg,5,&sent)==IO_ERROR && sent==2);
    u.fail=false; u.limit=2; CHECK(poll(&u,msg,5,&sent)==PENDING && sent==4);
    CHECK(poll(&u,msg,5,&sent)==DONE && sent==5); CHECK(memcmp(u.wire,msg,5)==0);
    printf("Sent=%zu; partial/zero progress and failure: PASS\n",sent);
}
