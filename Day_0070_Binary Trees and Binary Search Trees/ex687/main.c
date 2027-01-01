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
static unsigned count(const Node*n)
{
    return n?1U+count(n->l)+count(n->r):0U;
}
static unsigned leaves(const Node*n)
{
    if(!n)return 0;
    if(!n->l&&!n->r)return 1;
    return leaves(n->l)+leaves(n->r);
}
int main(void)
{
    Node a=
    {
        1,0,0
    },b=
    {
        3,0,0
    },c=
    {
        2,&a,&b
    };
    assert(count(NULL)==0&&leaves(NULL)==0&&count(&c)==3&&leaves(&c)==2);
    printf("Nodes=%u leaves=%u: PASS\n",count(&c),leaves(&c));
}
