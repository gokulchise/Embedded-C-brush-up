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
    Map m=
    {
        0
    };
    assert(put(&m,0,10)&&put(&m,8,20)&&del(&m,0));
    assert(put(&m,8,99)&&find(&m,8)==1&&m.a[1].value==99);
    assert(put(&m,16,30)&&find(&m,16)==0);
    unsigned n=0;
    for(size_t i=0;i<CAP;++i)if(m.a[i].state==LIVE&&m.a[i].key==8)++n;
    assert(n==1);
    puts("Tombstone reused only after duplicate check: PASS");
}
