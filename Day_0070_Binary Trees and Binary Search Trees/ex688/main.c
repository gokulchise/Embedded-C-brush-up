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
static void walk(const Node*n,unsigned mode,int*out,size_t*i)
{
    if(!n)return;
    if(mode==0)out[(*i)++]=n->key;
    walk(n->l,mode,out,i);
    if(mode==1)out[(*i)++]=n->key;
    walk(n->r,mode,out,i);
    if(mode==2)out[(*i)++]=n->key;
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
    const int ref[3][3]=
    {
        {
            2,1,3
        },
        {
            1,2,3
        },
        {
            1,3,2
        }
    };
    for(unsigned m=0;m<3;++m)
    {
        int out[3];
        size_t i=0;
        walk(&c,m,out,&i);
        assert(i==3);
        for(size_t j=0;j<i;++j)assert(out[j]==ref[m][j]);
    }
    puts("Preorder 2 1 3; inorder 1 2 3; postorder 1 3 2: PASS");
}
