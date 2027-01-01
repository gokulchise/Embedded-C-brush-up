#include "module.h"

bool post(Loop *l,unsigned ch,uint16_t value)
{
    if(ch>=CHANNELS) return false;
    Queue *q=&l->q[ch];
    if(q->n==CAP) { if(l->rejected<UINT32_MAX) ++l->rejected; return false; }
    q->a[(q->head+q->n)%CAP]=value; ++q->n; return true;
}
static unsigned choose(Loop *l)
{
    bool ordinary=l->q[1].n || l->q[2].n;
    if(l->q[0].n && (!ordinary || l->streak<3)) {
        l->streak=ordinary?l->streak+1U:0U; return 0;
    }
    l->streak=0;
    if(!ordinary) return CHANNELS;
    unsigned ch=1U+l->next;
    if(!l->q[ch].n) ch=3U-ch;
    l->next=2U-ch; return ch;
}
size_t run(Loop *l,size_t budget,Handle f,void *ctx)
{
    if(!f) return 0;
    size_t work=0;
    while(work<budget) {
        unsigned ch=choose(l); if(ch==CHANNELS) break;
        Queue *q=&l->q[ch]; uint16_t v=q->a[q->head];
        q->head=(q->head+1)%CAP; --q->n; ++work; f(ctx,ch,v);
    }
    return work;
}
