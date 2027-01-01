#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {unsigned q[4];size_t n;bool busy;unsigned trace[4];size_t used;} Bus;
static bool post(Bus *b,unsigned e){if(b->n==4)return false;b->q[b->n++]=e;return true;}
static size_t run(Bus *b,size_t budget){if(b->busy)return 0;b->busy=true;size_t done=0;while(b->n&&done<budget){unsigned e=b->q[0];memmove(b->q,b->q+1,(--b->n)*sizeof b->q[0]);CHECK(b->used<4);b->trace[b->used++]=e;if(e==1){CHECK(post(b,3));CHECK(run(b,1)==0);}++done;}b->busy=false;return done;}
int main(void){Bus b={0};CHECK(post(&b,1)&&post(&b,2));CHECK(run(&b,2)==2&&b.n==1);CHECK(run(&b,2)==1);CHECK(b.used==3&&b.trace[0]==1&&b.trace[1]==2&&b.trace[2]==3);puts("Trace 1,2,3; recursive dispatch rejected: PASS");}
