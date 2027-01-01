#include "check.h"
#include <stdbool.h>
#include <stddef.h>
static bool read_value(const int *const *table,size_t count,size_t index,int *out)
{
    if(!table || !out || index>=count || !table[index]) return false;
    *out=*table[index];return true;
}
int main(void)
{
    int temperature=365,voltage=3300;const int reference=1200;
    const int *const table[]={&temperature,&voltage,&reference,NULL};
    const int *reader=&temperature;int *const writer=&temperature;
    CHECK(*reader==365);*writer=400;CHECK(*reader==400);
    int v=0;CHECK(read_value(table,4,0,&v)&&v==400);
    printf("Temperature=%d\n",v);CHECK(read_value(table,4,2,&v)&&v==1200);
    CHECK(!read_value(table,4,3,&v)&&v==1200);
    CHECK(!read_value(table,4,4,&v));CHECK(!read_value(table,4,0,NULL));
    puts("Const access paths and bounds: PASS");return 0;
}
