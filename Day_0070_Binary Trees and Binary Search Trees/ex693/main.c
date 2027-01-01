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
static bool valid(const Node*n,const Node*lo,const Node*hi)
{
    if(!n)return true;
    if((lo&&n->key<=lo->key)||(hi&&n->key>=hi->key))return false;
    return valid(n->l,lo,n)&&valid(n->r,n,hi);
}
int main(void)
{
    Node a=
    {
        INT_MIN,0,0
    },b=
    {
        INT_MAX,0,0
    },c=
    {
        0,&a,&b
    };
    assert(valid(&c,NULL,NULL));
    Node d=
    {
        1,0,0
    };
    a.r=&d;
    assert(!valid(&c,NULL,NULL));
    a.r=NULL;
    assert(valid(&c,NULL,NULL));
    puts("Integer extremes accepted; ancestor violation rejected: PASS");
}
