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
    FREE, DEVICE, CPU
}
State;
static bool start(State *s)
{
    if(*s!=FREE)return false;
    *s=DEVICE;
    return true;
}
static bool done(State *s, bool ok)
{
    if(*s!=DEVICE)return false;
    *s=ok?CPU:FREE;
    return true;
}
static bool release(State *s)
{
    if(*s!=CPU)return false;
    *s=FREE;
    return true;
}
int main(void)
{
    State s=FREE;
    CHECK(start(&s));
    CHECK(!start(&s)&&!release(&s));
    CHECK(done(&s, true)&&s==CPU);
    CHECK(!start(&s));
    CHECK(release(&s));
    CHECK(start(&s)&&done(&s, false)&&s==FREE);
    puts("Device/CPU ownership; failure and reuse: PASS");
}
