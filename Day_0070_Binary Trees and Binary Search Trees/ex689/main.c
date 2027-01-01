#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct Node
{
    int key;
    struct Node *l,*r;
}
Node;
static bool bfs(const Node*r,int*out,size_t cap)
{
    const Node*q[8];
    size_t h=0,t=0;
    if(!r)return true;
    if(!cap)return false;
    q[t++]=r;
    while(h<t)
    {
        const Node*n=q[h];
        if(h>=cap)return false;
        out[h++]=n->key;
        if(n->l)
        {
            if(t==8)return false;
            q[t++]=n->l;
        }
        if(n->r)
        {
            if(t==8)return false;
            q[t++]=n->r;
        }
    }
    return true;
}
int main(void)
{
    Node d=
    {
        4,0,0
    },a=
    {
        2,&d,0
    },b=
    {
        3,0,0
    },c=
    {
        1,&a,&b
    };
    int out[4];
    assert(bfs(&c,out,4));
    for(int i=0;i<4;++i)assert(out[i]==i+1);
    assert(!bfs(&c,out,3));
    puts("Breadth-first 1 2 3 4; insufficient output rejected: PASS");
}
