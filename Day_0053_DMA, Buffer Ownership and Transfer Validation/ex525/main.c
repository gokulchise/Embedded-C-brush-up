#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct
{
    unsigned next;
    size_t bytes;
}
Desc;
#define END 255U
static bool chain(const Desc *d, size_t n, unsigned i, size_t *out)
{
    if(!d||!out||n>END)return false;
    size_t total=0, steps=0;
    while(i!=END)
    {
        if(i>=n||steps++>=n||!d[i].bytes||d[i].bytes>1024-total)return false;
        total+=d[i].bytes;
        i=d[i].next;
    }
    if(!steps)return false;
    *out=total;
    return true;
}
int main(void)
{
    Desc d[]=
    {
        {
            1, 100
        },
        {
            2, 200
        },
        {
            END, 300
        }
    };
    size_t n=0;
    CHECK(chain(d, 3, 0, &n)&&n==600);
    d[2].next=0;
    CHECK(!chain(d, 3, 0, &n)&&n==600);
    d[2].next=4;
    CHECK(!chain(d, 3, 0, &n));
    d[2]=(Desc)
    {
        END, 900
    };
    CHECK(!chain(d, 3, 0, &n));
    puts("600-byte chain; cycle, index and budget rejection: PASS");
}
