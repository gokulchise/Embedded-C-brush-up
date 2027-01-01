#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {OK,ACQUIRE_ERROR,IO_ERROR,CLEANUP_ERROR} Status;
typedef struct {Status primary,cleanup;unsigned releases;} Result;
static Result run(bool acquire,bool work,bool release){Result r={OK,OK,0};if(!acquire){r.primary=ACQUIRE_ERROR;return r;}if(!work)r.primary=IO_ERROR;++r.releases;if(!release)r.cleanup=CLEANUP_ERROR;return r;}
int main(void){Result r=run(true,false,false);CHECK(r.primary==IO_ERROR&&r.cleanup==CLEANUP_ERROR&&r.releases==1);r=run(false,false,false);CHECK(r.primary==ACQUIRE_ERROR&&r.cleanup==OK&&r.releases==0);r=run(true,true,false);CHECK(r.primary==OK&&r.cleanup==CLEANUP_ERROR);r=run(true,true,true);CHECK(r.primary==OK&&r.cleanup==OK);puts("Primary and cleanup errors independently retained: PASS");}
