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
static bool rebuild(Map*m)
{
    Map tmp=
    {
        0
    };
    for(size_t i=0;i<CAP;++i)if(m->a[i].state==LIVE&&!put(&tmp,m->a[i].key,m->a[i].value))return false;
    *m=tmp;
    return true;
}
int main(void)
{
    Map m=
    {
        0
    };
    for(unsigned k=0;k<8;++k)assert(put(&m,k,(int)k));
    for(unsigned k=0;k<8;k+=2)assert(del(&m,k));
    assert(rebuild(&m));
    for(unsigned k=0;k<8;++k)
    {
        size_t i=find(&m,k);
        assert((i!=CAP)==(k%2U!=0));
        if(i!=CAP)assert(m.a[i].value==(int)k);
    }
    for(size_t i=0;i<CAP;++i)assert(m.a[i].state!=DEAD);
    puts("4 live keys preserved; tombstones removed: PASS");
}
