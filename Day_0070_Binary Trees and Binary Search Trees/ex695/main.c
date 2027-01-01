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
static Node*build(Node*a,const int*keys,size_t l,size_t r)
{
    if(l==r)return NULL;
    size_t m=l+(r-l)/2;
    a[m]=(Node)
    {
        keys[m],build(a,keys,l,m),build(a,keys,m+1,r)
    };
    return &a[m];
}
static unsigned height(const Node*n)
{
    if(!n)return 0;
    unsigned l=height(n->l),r=height(n->r);
    assert((l>r?l-r:r-l)<=1);
    return 1U+(l>r?l:r);
}
int main(void)
{
    int keys[32];
    Node a[32];
    for(int i=0;i<32;++i)keys[i]=i;
    for(size_t n=0;n<=32;++n)
    {
        Node*r=build(a,keys,0,n);
        unsigned h=height(r);
        assert(h<=6);
    }
    printf("33 lengths; height for 32 keys=%u: PASS\n",height(build(a,keys,0,32)));
}
