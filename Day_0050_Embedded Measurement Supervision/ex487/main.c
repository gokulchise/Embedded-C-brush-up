#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { OFF, READY, RUN } State;
typedef enum { INIT, START, STOP, SHUTDOWN } Cmd;
static bool command(State *s, Cmd c, bool safe) {
    if (!s) return false;
    if (*s==OFF && c==INIT) *s=READY;
    else if (*s==READY && c==START && safe) *s=RUN;
    else if (*s==RUN && c==STOP) *s=READY;
    else if (*s==READY && c==SHUTDOWN) *s=OFF;
    else return false;
    return true;
}
int main(void) { State s=OFF; CHECK(!command(&s,START,true)&&s==OFF); CHECK(command(&s,INIT,true)); CHECK(!command(&s,START,false)&&s==READY); CHECK(command(&s,START,true)); CHECK(!command(&s,SHUTDOWN,true)&&s==RUN); CHECK(command(&s,STOP,true)); CHECK(command(&s,SHUTDOWN,true)&&s==OFF); puts("Lifecycle and command guards: PASS"); }
