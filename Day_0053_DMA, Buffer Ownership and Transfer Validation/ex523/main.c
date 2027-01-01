#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum
{
    IDLE, ACTIVE, STOPPING
}
State;
static bool start(State *s)
{
    if(*s!=IDLE)return false;
    *s=ACTIVE;
    return true;
}
static bool cancel(State *s)
{
    if(*s!=ACTIVE)return false;
    *s=STOPPING;
    return true;
}
static bool stopped(State *s, bool quiescent)
{
    if(*s!=STOPPING||!quiescent)return false;
    *s=IDLE;
    return true;
}
int main(void)
{
    State s=IDLE;
    CHECK(start(&s)&&cancel(&s));
    CHECK(!start(&s)&&!stopped(&s, false));
    CHECK(stopped(&s, true)&&start(&s));
    puts("Cancellation blocks reuse until confirmed quiescent: PASS");
}
