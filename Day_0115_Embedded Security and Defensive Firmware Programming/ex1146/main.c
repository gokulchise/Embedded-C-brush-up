#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { bool auth,store; Config durable; unsigned writes; } Mock;
static bool verify(void *ctx,const uint8_t *a,size_t n,const uint8_t *tag,size_t m)
{
    assert(a && n==7 && tag && m==16); return ((Mock *)ctx)->auth;
}
static bool commit(void *ctx,Config next)
{
    Mock *m=ctx; ++m->writes;
    if(!m->store) return false;
    m->durable=next; return true;
}
int main(void)
{
    uint8_t a[7]={1,2,0,0,0,0,0},tag[16]={0};
    for(unsigned seq=0;seq<32;++seq) for(unsigned v=0;v<128;++v)
        for(unsigned flags=0;flags<4;++flags) {
            Config s={10,42}; Mock m={.auth=(flags&1U)!=0,.store=(flags&2U)!=0,.durable=s};
            a[5]=(uint8_t)seq; a[6]=(uint8_t)v;
            Result exp=v>100?INVALID:!m.auth?AUTH_FAIL:seq<=10?REPLAY:!m.store?STORE_FAIL:APPLIED;
            assert(apply(&s,a,7,tag,16,verify,commit,&m)==exp);
            assert(s.seq==(exp==APPLIED?seq:10) && s.value==(exp==APPLIED?v:42));
            assert(m.durable.seq==s.seq && m.durable.value==s.value);
            assert(m.writes==(unsigned)(v<=100 && m.auth && seq>10));
        }
    puts("16384 authenticated configuration decisions; durable rollback: PASS");
    return 0;
}
