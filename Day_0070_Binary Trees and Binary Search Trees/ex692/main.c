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
static bool insert(Node**root,Node*n)
{
    Node**p=root;
    while(*p)
    {
        if((*p)->key==n->key)return false;
        p=n->key<(*p)->key?&(*p)->l:&(*p)->r;
    }
    n->l=NULL;
    n->r=NULL;
    *p=n;
    return true;
}
int main(void)
{
    Node a=
    {
        20,0,0
    },b=
    {
        10,0,0
    },c=
    {
        30,0,0
    },d=
    {
        20,0,0
    };
    Node*r=NULL;
    assert(insert(&r,&a)&&insert(&r,&b)&&insert(&r,&c));
    assert(!insert(&r,&d)&&r==&a&&r->l==&b&&r->r==&c);
    puts("3 nodes inserted; duplicate rejected: PASS");
}
