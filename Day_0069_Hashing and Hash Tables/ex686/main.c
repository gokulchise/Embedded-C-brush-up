#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum
{
    CAP=8
};
typedef enum
{
    EMPTY,LIVE,DEAD
}
State;
typedef struct
{
    unsigned key;
    int value;
    State state;
}
Slot;
typedef struct
{
    Slot a[CAP];
}
Map;
static size_t find(const Map*m,unsigned k)
{
    for(size_t p=0;p<CAP;++p)
    {
        size_t i=(k%CAP+p)%CAP;
        if(m->a[i].state==EMPTY)break;
        if(m->a[i].state==LIVE&&m->a[i].key==k)return i;
    }
    return CAP;
}
static bool put(Map*m,unsigned k,int v)
{
    size_t free_i=CAP;
    for(size_t p=0;p<CAP;++p)
    {
        size_t i=(k%CAP+p)%CAP;
        Slot*s=&m->a[i];
        if(s->state==LIVE&&s->key==k)
        {
            s->value=v;
            return true;
        }
        if(s->state!=LIVE&&free_i==CAP)free_i=i;
        if(s->state==EMPTY)break;
    }
    if(free_i==CAP)return false;
    m->a[free_i]=(Slot)
    {
        k,v,LIVE
    };
    return true;
}
static bool del(Map*m,unsigned k)
{
    size_t i=find(m,k);
    if(i==CAP)return false;
    m->a[i].state=DEAD;
    return true;
}
int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<46656;++h)
    {
        Map m=
        {
            0
        };
        bool live[3]=
        {
            0
        };
        int val[3]=
        {
            0
        };
        unsigned x=h;
        for(unsigned step=0;step<6;++step)
        {
            unsigned e=x%6;
            x/=6;
            unsigned k=e%3;
            unsigned key=k*8U+7U;
            if(e<3)
            {
                int v=(int)step;
                assert(put(&m,key,v));
                live[k]=true;
                val[k]=v;
            }else
            {
                assert(del(&m,key)==live[k]);
                live[k]=false;
            }
            for(unsigned j=0;j<3;++j)
            {
                size_t i=find(&m,j*8U+7U);
                assert((i!=CAP)==live[j]);
                if(live[j])assert(m.a[i].value==val[j]);
            }
            ++checks;
        }
    }
    Map m=
    {
        0
    };
    for(unsigned k=0;k<8;++k)assert(put(&m,k,(int)k));
    assert(!put(&m,9,9));
    assert(put(&m,7,77));
    printf("46656 histories; %u dictionary checks; full/update: PASS\n",checks);
}
