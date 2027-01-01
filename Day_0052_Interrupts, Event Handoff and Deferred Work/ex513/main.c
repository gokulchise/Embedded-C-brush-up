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
    FREE, FILLING, READY, READING
}
State;
static bool change(State *s, State from, State to)
{
    if(*s!=from)return false;
    *s=to;
    return true;
}
int main(void)
{
    State b[2]=
    {
        FREE, FREE
    };
    CHECK(change(&b[0], FREE, FILLING));
    CHECK(change(&b[0], FILLING, READY));
    CHECK(change(&b[1], FREE, FILLING));
    CHECK(change(&b[0], READY, READING));
    CHECK(!change(&b[0], FREE, FILLING));
    CHECK(change(&b[1], FILLING, READY));
    CHECK(change(&b[0], READING, FREE));
    CHECK(change(&b[0], FREE, FILLING));
    puts("Ping-pong ownership; no reuse while reading: PASS");
}
