#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Resumable bounded linear search */
typedef struct { size_t i; bool done,found; } Search;
static size_t step(Search *s,const int *a,size_t n,int key,size_t budget){
    size_t work=0;
    while(!s->done&&s->i<n&&work<budget){++work;
        if(a[s->i]==key){s->found=true;s->done=true;}else ++s->i;}
    if(s->i==n)s->done=true;
    return work;
}

int main(void)
{
int a[]={1,3,5,7,9};
for(int key=0;key<=10;key++)for(size_t b=1;b<=5;b++){
    Search s={0};assert(step(&s,a,5,key,0)==0);
    while(!s.done)assert(step(&s,a,5,key,b)<=b);
    size_t i=0;while(i<5&&a[i]!=key)++i;assert(s.i==i&&s.found==(i<5));}
puts("55 search/budget combinations: PASS");
return 0;
}
