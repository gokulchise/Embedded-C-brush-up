#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
typedef struct {const uint32_t *a;size_t n,next;uint64_t sum;bool done,failed;} Job;
static bool begin(Job *j,const uint32_t *a,size_t n)
{
    if(!j||(!a&&n)||n>UINT64_MAX/UINT32_MAX)return false;
    *j=(Job){a,n,0,0,n==0U,false};return true;
}
static void step(Job *j,size_t budget)
{
    if(!j||j->done||j->failed)return;
    while(budget&&j->next<j->n){
        if(j->sum>UINT64_MAX-j->a[j->next]){j->failed=true;return;}
        j->sum+=j->a[j->next++];--budget;
    }
    j->done=j->next==j->n;
}
static bool result(const Job *j,uint64_t *out)
{
    if(!j||!out||!j->done||j->failed)return false;
    *out=j->sum;return true;
}
int main(void)
{
    const uint32_t a[]={1,2,3,4,5,6,7};Job j={0};uint64_t v=99;
    CHECK(begin(&j,a,7));step(&j,0);CHECK(j.next==0);
    step(&j,3);CHECK(j.next==3&&!result(&j,&v)&&v==99);
    step(&j,3);CHECK(j.next==6&&!result(&j,&v));
    step(&j,3);CHECK(j.next==7&&result(&j,&v)&&v==28);
    step(&j,3);CHECK(j.sum==28);
    printf("Progress: 3, 6, 7; sum=%" PRIu64 "\n",v);
    CHECK(begin(&j,NULL,0)&&result(&j,&v)&&v==0);
    puts("Continuation and budget: PASS");return 0;
}
