#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct
{
    int v[16];
    bool present[16];
}
Table;
static bool put(Table *t,unsigned id,int v)
{
    if(id>=16)return false;
    t->v[id]=v;
    t->present[id]=true;
    return true;
}
static bool get(const Table *t,unsigned id,int *out)
{
    if(id>=16||!t->present[id])return false;
    *out=t->v[id];
    return true;
}
int main(void)
{
    Table t=
    {
        0
    };
    int v=99;
    assert(!get(&t,0,&v)&&v==99);
    for(unsigned i=0;i<16;++i)assert(put(&t,i,(int)i*10));
    for(unsigned i=0;i<16;++i)assert(get(&t,i,&v)&&v==(int)i*10);
    assert(!put(&t,16,0)&&!get(&t,16,&v)&&v==150);
    puts("16 IDs; absent and out-of-range rejection: PASS");
}
