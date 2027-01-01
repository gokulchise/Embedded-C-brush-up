#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    bool ok;
    unsigned calls;
    uint16_t value;
}
Mock;
static bool send_mock(void *ctx,uint16_t value)
{
    Mock *m=ctx;
    ++m->calls;
    m->value=value;
    return m->ok;
}
int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<390625;++h)
    {
        Pipeline p=
        {
            0
        };
        uint16_t in[4]=
        {
            0
        },out[4]=
        {
            0
        };
        unsigned ni=0,no=0,code=h;
        uint32_t rejected=0;
        Mock m=
        {
            0
        };
        for(unsigned j=0;j<8;++j)
        {
            unsigned op=code%5;
            code/=5;
            if(op<2)
            {
                uint16_t v=op==0?(uint16_t)(j*500U):4096U;
                bool ok=ni<4&&v<=4095;
                assert(acquire(&p,v)==ok);
                if(ok)in[ni++]=v;
                else ++rejected;
            }
            else if(op==2)
            {
                bool ok=ni&&no<4;
                assert(process(&p)==ok);
                if(ok)
                {
                    out[no++]=(uint16_t)(((uint64_t)in[0]*6600U+4095U)/8190U);
                    --ni;
                    memmove(in,in+1,ni*sizeof(*in));
                }
            }
            else
            {
                m.ok=op==3;
                m.calls=0;
                bool ok=no&&m.ok;
                assert(transmit(&p,send_mock,&m)==ok);
                assert(m.calls==(no?1U:0U));
                if(no)assert(m.value==out[0]);
                if(ok)
                {
                    --no;
                    memmove(out,out+1,no*sizeof(*out));
                }
            }
            assert(p.input.n==ni&&p.output.n==no&&p.rejected==rejected);
            for(unsigned i=0;i<ni;++i)assert(p.input.data[(p.input.head+i)%4]==in[i]);
            for(unsigned i=0;i<no;++i)assert(p.output.data[(p.output.head+i)%4]==out[i]);
            ++checks;
        }
    }
    Pipeline p=
    {
        0
    };
    Mock m=
    {
        .ok=true
    };
    for(unsigned i=0;i<4;++i)
    {
        assert(acquire(&p,(uint16_t)i));
        assert(process(&p));
    }
    for(unsigned i=0;i<4;++i)assert(acquire(&p,4095));
    assert(!process(&p)&&p.input.n==4);
    assert(!acquire(&p,1));
    assert(transmit(&p,send_mock,&m)&&process(&p)&&p.input.n==3);
    p.rejected=UINT32_MAX;
    assert(!acquire(&p,4096)&&p.rejected==UINT32_MAX);
    printf("390625 histories; %u pipeline state checks; backpressure: PASS\n",checks);
    return 0;
}
