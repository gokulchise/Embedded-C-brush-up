#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct
{
    const char*name;
    size_t len;
    int id;
}
Command;
static unsigned hash(const char*s,size_t n)
{
    unsigned h=0;
    for(size_t i=0;i<n;++i)h=(h+(unsigned)(unsigned char)s[i])%4U;
    return h;
}
static int lookup(const char*s,size_t n)
{
    const Command c[]=
    {
        {
            "ON",2,1
        },
        {
            "NO",2,2
        },
        {
            "OFF",3,3
        }
    };
    if(!s||n>3)return 0;
    unsigned h=hash(s,n);
    for(size_t i=0;i<3;++i)if(c[i].len==n&&hash(c[i].name,n)==h&&!memcmp(s,c[i].name,n))return c[i].id;
    return 0;
}
int main(void)
{
    assert(hash("ON",2)==hash("NO",2));
    assert(lookup("ON",2)==1&&lookup("NO",2)==2&&lookup("OFF",3)==3&&lookup("O",1)==0&&lookup("ONX",3)==0);
    puts("Colliding commands distinguished by exact bytes: PASS");
}
