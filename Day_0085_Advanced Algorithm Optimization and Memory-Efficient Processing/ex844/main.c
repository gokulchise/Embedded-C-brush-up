#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Streaming two-largest measurements */
typedef struct { int first,second; unsigned n; } Top;
static void feed(Top *t,int x){
    if(!t->n){t->first=x;t->n=1;return;}
    if(x>=t->first){t->second=t->first;t->first=x;}
    else if(t->n==1||x>t->second)t->second=x;
    t->n=2;
}

int main(void)
{
for(int a=-3;a<=3;a++)for(int b=-3;b<=3;b++)for(int c=-3;c<=3;c++){
    Top t={0};feed(&t,a);feed(&t,b);feed(&t,c);
    int v[3]={a,b,c};for(size_t i=0;i<3;i++)for(size_t j=i+1;j<3;j++)if(v[i]<v[j]){int x=v[i];v[i]=v[j];v[j]=x;}
    assert(t.n==2&&t.first==v[0]&&t.second==v[1]);}
puts("343 triples compared with sorted reference: PASS");
return 0;
}
