#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct Node
{
    unsigned mv,code;
    struct Node*l,*r;
}
Node;
static Node*build(Node*a,const unsigned*keys,size_t l,size_t r)
{
    if(l==r)return NULL;
    size_t m=l+(r-l)/2;
    a[m]=(Node)
    {
        keys[m],(unsigned)m,build(a,keys,l,m),build(a,keys,m+1,r)
    };
    return &a[m];
}
static bool lookup(const Node*n,unsigned mv,unsigned*out,unsigned*probes)
{
    const Node*best=NULL;
    *probes=0;
    while(n)
    {
        ++*probes;
        if(mv<n->mv)n=n->l;
        else
        {
            best=n;
            n=n->r;
        }
    }
    if(!best)return false;
    *out=best->code;
    return true;
}
int main(void)
{
    const unsigned keys[]=
    {
        100,500,900,1500,2000,2800,3300,4500
    };
    Node nodes[8];
    Node*r=build(nodes,keys,0,8);
    unsigned max=0;
    for(unsigned v=0;v<=5000;++v)
    {
        unsigned ref=99,out=99,p=0;
        for(unsigned i=0;i<8;++i)if(keys[i]<=v)ref=i;
        assert(lookup(r,v,&out,&p)==(ref!=99));
        assert(out==ref&&p<=4);
        if(p>max)max=p;
    }
    unsigned out=99,p=0;
    assert(lookup(r,3100,&out,&p)&&out==5);
    printf("3100 mV -> threshold %u mV, code %u\n",keys[out],out);
    printf("5001 queries; maximum %u probes: PASS\n",max);
}
