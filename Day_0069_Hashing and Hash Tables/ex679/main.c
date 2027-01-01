#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum
{
    CAP=4,NIL=CAP
};
typedef struct
{
    unsigned key,next;
    int value;
}
Node;
typedef struct
{
    Node a[CAP];
    unsigned head[2],n;
}
Map;
static void init(Map*m)
{
    *m=(Map)
    {
        .head=
        {
            NIL,NIL
        }
    };
}
static unsigned find(const Map*m,unsigned k)
{
    for(unsigned i=m->head[k%2];i!=NIL;i=m->a[i].next)if(m->a[i].key==k)return i;
    return NIL;
}
static bool put(Map*m,unsigned k,int v)
{
    unsigned i=find(m,k);
    if(i!=NIL)
    {
        m->a[i].value=v;
        return true;
    }
    if(m->n==CAP)return false;
    i=m->n++;
    m->a[i]=(Node)
    {
        k,m->head[k%2],v
    };
    m->head[k%2]=i;
    return true;
}
int main(void)
{
    Map m;
    init(&m);
    for(unsigned k=0;k<8;k+=2)assert(put(&m,k,(int)k));
    assert(!put(&m,8,1));
    assert(put(&m,4,99));
    assert(m.a[find(&m,4)].value==99&&find(&m,7)==NIL);
    puts("4 colliding keys; full rejection and update: PASS");
}
