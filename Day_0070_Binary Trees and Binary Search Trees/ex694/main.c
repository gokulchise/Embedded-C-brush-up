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
static Node*remove_key(Node**root,int k)
{
    Node**p=root;
    while(*p&&(*p)->key!=k)p=k<(*p)->key?&(*p)->l:&(*p)->r;
    if(!*p)return NULL;
    Node*n=*p;
    if(!n->l)*p=n->r;
    else if(!n->r)*p=n->l;
    else
    {
        Node**s=&n->r;
        while((*s)->l)s=&(*s)->l;
        Node*next=*s;
        *s=next->r;
        next->l=n->l;
        next->r=n->r;
        *p=next;
    }
    n->l=NULL;
    n->r=NULL;
    return n;
}
int main(void)
{
    Node a[5]=
    {
        {
            20,0,0
        },
        {
            10,0,0
        },
        {
            40,0,0
        },
        {
            30,0,0
        },
        {
            35,0,0
        }
    };
    Node*r=NULL;
    for(size_t i=0;i<5;++i)assert(insert(&r,&a[i]));
    assert(remove_key(&r,20)==&a[0]&&r==&a[3]&&r->r==&a[2]&&a[2].l==&a[4]);
    assert(remove_key(&r,10)==&a[1]&&remove_key(&r,40)==&a[2]&&r->r==&a[4]);
    assert(!remove_key(&r,99));
    puts("Two-child, leaf, one-child and missing deletion: PASS");
}
