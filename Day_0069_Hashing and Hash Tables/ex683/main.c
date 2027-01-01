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
static bool admit(Map*m,unsigned k,int v)
{
    if(find(m,k)!=CAP)return put(m,k,v);
    size_t n=0;
    for(size_t i=0;i<CAP;++i)n+=m->a[i].state==LIVE?1U:0U;
    return n<6&&put(m,k,v);
}
int main(void)
{
    Map m=
    {
        0
    };
    for(unsigned k=0;k<6;++k)assert(admit(&m,k,k==0?0:1));
    assert(!admit(&m,6,1));
    assert(admit(&m,0,2)&&m.a[find(&m,0)].value==2);
    assert(del(&m,1)&&admit(&m,6,3));
    puts("75% load limit; updates and deletion: PASS");
}
