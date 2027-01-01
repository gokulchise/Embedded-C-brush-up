#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include <pthread.h>
static _Thread_local unsigned count;
static void *worker(void *arg){unsigned *result=arg; assert(count==0U); for(unsigned i=0;i<*result;++i) ++count; *result=count; return NULL;}
int main(void){pthread_t a,b; unsigned x=3,y=5; count=9; assert(pthread_create(&a,NULL,worker,&x)==0); assert(pthread_create(&b,NULL,worker,&y)==0); assert(pthread_join(a,NULL)==0); assert(pthread_join(b,NULL)==0); assert(x==3U && y==5U && count==9U); printf("TLS: worker A=%u B=%u main=%u; PASS\n",x,y,count);}

