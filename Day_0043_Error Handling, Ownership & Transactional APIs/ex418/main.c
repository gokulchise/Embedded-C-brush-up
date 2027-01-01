#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include <errno.h>
typedef struct {bool ok;int native;} Result;
static int io(bool fail){if(fail){errno=EIO;return -1;}return 7;}
static void diagnostic(void){errno=EINVAL;}
static Result read_device(bool fail){int rc=io(fail);int saved=rc<0?errno:0;diagnostic();return (Result){rc>=0,saved};}
int main(void){Result r=read_device(true);CHECK(!r.ok&&r.native==EIO&&errno==EINVAL);errno=EIO;r=read_device(false);CHECK(r.ok&&r.native==0);puts("EIO captured before diagnostic; stale errno ignored: PASS");}
