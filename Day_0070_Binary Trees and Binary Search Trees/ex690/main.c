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
static unsigned height(const Node*n,bool*ok)
{
    if(!n)return 0;
    unsigned a=height(n->l,ok),b=height(n->r,ok);
    if((a>b?a-b:b-a)>1)*ok=false;
    return 1U+(a>b?a:b);
}
int main(void)
{
    Node a=
    {
        1,0,0
    },b=
    {
        2,&a,0
    },c=
    {
        3,&b,0
    };
    bool ok=true;
    assert(height(&b,&ok)==2&&ok);
    assert(height(&c,&ok)==3&&!ok);
    puts("Height=3; unbalanced chain detected: PASS");
}
