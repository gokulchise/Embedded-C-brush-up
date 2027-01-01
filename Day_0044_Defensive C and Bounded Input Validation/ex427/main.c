#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool plan(size_t header,size_t count,size_t elem,size_t *out){
 if(!out || !elem || count>(SIZE_MAX-header)/elem) return false;
 *out=header+count*elem; return true;
}
int main(void){size_t n=0; CHECK(plan(8,100,4,&n)&&n==408); printf("Required bytes=%zu\n",n); CHECK(!plan(8,SIZE_MAX,4,&n)&&n==408); CHECK(!plan(SIZE_MAX,1,1,&n)); CHECK(!plan(0,2,0,&n)); CHECK(plan(SIZE_MAX,0,1,&n)&&n==SIZE_MAX); puts("Overflow and output preservation: PASS");}
