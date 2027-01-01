#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

typedef struct {unsigned mode,calls,ch;} Mock;
static bool read_mock(void *ctx,unsigned ch,uint16_t *out){Mock*m=ctx;++m->calls;m->ch=ch;*out=(uint16_t)(m->mode==3?4096:100+ch);return m->mode!=2;}
int main(void){
    unsigned checks=0;
    for(unsigned h=0;h<4096;++h){
        Service s={.last=UINT32_MAX-20};uint32_t now=s.last,last=now;unsigned next=0,calls=0;Mock m={0};
        uint16_t val[3]={0};uint32_t stamp[3]={0};unsigned fail[3]={0};bool valid[3]={0};unsigned code=h;
        for(unsigned k=0;k<6;++k){unsigned op=code%4;code/=4;m.mode=op;now+=op?10U:5U;
            Status expected=IDLE;
            if(now-last>=10){last=now;++calls;unsigned i=next;next=(next+1)%3;
                if(op>=2){++fail[i];expected=ERROR;}else{val[i]=(uint16_t)(100+i);stamp[i]=now;valid[i]=true;fail[i]=0;expected=OK;}}
            assert(step(&s,now,read_mock,&m)==expected);assert(s.next==next&&m.calls==calls);
            for(unsigned i=0;i<3;++i){uint16_t v=999;bool fresh=valid[i]&&now-stamp[i]<=25;
                assert(latest(&s,i,now,25,&v)==fresh);assert(v==(fresh?val[i]:999));
                assert(s.ch[i].valid==valid[i]&&s.ch[i].failures==fail[i]&&s.ch[i].raw==val[i]);}
            ++checks;
        }
    }
    assert(checks==24576);puts("4096 histories; 24576 acquisition states: PASS");
}
