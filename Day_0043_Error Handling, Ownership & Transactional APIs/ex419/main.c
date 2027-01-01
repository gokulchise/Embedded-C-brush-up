#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {DRIVER,SERVICE,APP} Layer;
typedef enum {SUCCESS,TIMEOUT,UNAVAILABLE} Code;
typedef struct {Code status,cause;int native;Layer trace[3];size_t n;} Error;
static Error driver(bool fail){return fail?(Error){TIMEOUT,TIMEOUT,110,{DRIVER},1}:(Error){0};}
static Error wrap(Error e,Layer l){if(e.status!=SUCCESS){e.status=UNAVAILABLE;if(e.n<3)e.trace[e.n++]=l;}return e;}
int main(void){Error e=wrap(wrap(driver(true),SERVICE),APP);CHECK(e.status==UNAVAILABLE&&e.cause==TIMEOUT&&e.native==110&&e.n==3&&e.trace[0]==DRIVER&&e.trace[1]==SERVICE&&e.trace[2]==APP);e=wrap(wrap(driver(false),SERVICE),APP);CHECK(e.status==SUCCESS&&e.n==0);puts("UNAVAILABLE <- TIMEOUT; driver/service/app context: PASS");}
