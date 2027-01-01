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
static const Node*find(const Node*n,int key)
{
    while(n&&n->key!=key)n=key<n->key?n->l:n->r;
    return n;
}
int main(void)
{
    Node a=
    {
        10,0,0
    },b=
    {
        30,0,0
    },c=
    {
        20,&a,&b
    };
    assert(find(&c,10)==&a&&find(&c,20)==&c&&find(&c,30)==&b&&!find(&c,25)&&!find(NULL,0));
    puts("3 present keys and 2 missing searches: PASS");
}
