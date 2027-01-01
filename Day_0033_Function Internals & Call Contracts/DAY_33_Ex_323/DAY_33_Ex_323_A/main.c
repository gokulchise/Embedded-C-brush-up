#include "check.h"
#include <stdbool.h>
#include <stddef.h>
static unsigned live;
static void *acquire(size_t bytes,unsigned stage,unsigned fail)
{
    if(stage==fail)return NULL;
    void *p=malloc(bytes);if(p)++live;return p;
}
static void release(void *p){if(p){free(p);--live;}}
static bool process(unsigned fail,int *out)
{
    int *a=NULL,*b=NULL;bool ok=false;
    if(!out)goto cleanup;
    a=acquire(sizeof *a,1,fail);if(!a)goto cleanup;
    b=acquire(sizeof *b,2,fail);if(!b)goto cleanup;
    *a=100;*b=200;*out=*a+*b;ok=true;
cleanup:
    release(b);release(a);return ok;
}
int main(void)
{
    int value=99;
    CHECK(!process(1,&value)&&value==99&&live==0);
    CHECK(!process(2,&value)&&value==99&&live==0);
    CHECK(!process(0,NULL)&&live==0);
    CHECK(process(0,&value)&&value==300&&live==0);
    printf("Result=%d; live allocations=%u\n",value,live);
    puts("All cleanup paths: PASS");return 0;
}
