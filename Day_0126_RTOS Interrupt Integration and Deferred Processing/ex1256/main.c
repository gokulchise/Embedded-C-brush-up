#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    unsigned calls;
    uint32_t hash;
}
Mock;
static void capture(void *ctx,const uint8_t *v,unsigned n)
{
    Mock *m=ctx;
    ++m->calls;
    m->hash+=n;
    for(unsigned i=0;i<n;++i)m->hash=m->hash*33U+v[i];
}
int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<65536;++h)
    {
        Pipeline p=
        {
            0
        };
        Mock m=
        {
            0
        },expected=
        {
            0
        };
        uint8_t fifo[8]=
        {
            0
        },line[4]=
        {
            0
        };
        unsigned n=0,len=0,code=h;
        bool discard=false;
        for(unsigned j=0;j<8;++j)
        {
            unsigned op=code%4;
            code/=4;
            if(op<2)
            {
                uint8_t v=op==0?65U:10U;
                assert(isr_byte(&p,v));
                fifo[n++]=v;
            }
            else
            {
                unsigned budget=op==2?1U:3U;
                unsigned used=n<budget?n:budget;
                for(unsigned i=0;i<used;++i)
                {
                    uint8_t v=fifo[i];
                    if(v==10)
                    {
                        if(!discard&&len)capture(&expected,line,len);
                        len=0;
                        discard=false;
                    }
                    else if(!discard)
                    {
                        if(len==4)
                        {
                            discard=true;
                            len=0;
                        }
                        else line[len++]=v;
                    }
                }
                n-=used;
                memmove(fifo,fifo+used,n);
                assert(service(&p,budget,capture,&m)==used);
            }
            assert(p.n==n&&p.len==len&&!p.overflow&&p.discard==discard&&m.calls==expected.calls&&m.hash==expected.hash);
            for(unsigned i=0;i<n;++i)assert(p.fifo[(p.head+i)%8U]==fifo[i]);
            assert(!memcmp(p.line,line,len));
            ++checks;
        }
    }
    Pipeline p=
    {
        0
    };
    Mock m=
    {
        0
    };
    for(unsigned i=0;i<8;++i)assert(isr_byte(&p,65));
    assert(!isr_byte(&p,10));
    assert(!isr_byte(&p,66));
    assert(service(&p,8,capture,&m)==0&&p.discard);
    assert(isr_byte(&p,10));
    assert(isr_byte(&p,66));
    assert(isr_byte(&p,10));
    assert(service(&p,8,capture,&m)==3&&m.calls==1);
    assert(m.hash==99U);
    p=(Pipeline)
    {
        0
    };
    m=(Mock)
    {
        0
    };
    for(unsigned i=0;i<5;++i)assert(isr_byte(&p,65));
    assert(isr_byte(&p,10));
    assert(service(&p,8,capture,&m)==6&&m.calls==0);
    assert(isr_byte(&p,67));
    assert(isr_byte(&p,10));
    assert(service(&p,8,capture,&m)==2&&m.calls==1);
    printf("65536 histories; %u UART pipeline state checks; overflow recovery: PASS\n",checks);
    return 0;
}
