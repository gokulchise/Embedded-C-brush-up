#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Weighted interval selection */
typedef struct{unsigned start,end,value;} Job;
static unsigned best(const Job *a,size_t n){unsigned d[7]={0};for(size_t i=0;i<n;i++){size_t j=i;while(j&&a[j-1].end>a[i].start)--j;unsigned v=d[j]+a[i].value;d[i+1]=v>d[i]?v:d[i];}return d[n];}

int main(void)
{
Job a[6]={{0,2,1},{1,3,1},{2,4,1},{0,5,1},{4,6,1},{5,7,1}};unsigned cases=0;for(unsigned m=0;m<729;m++){unsigned x=m;for(size_t i=0;i<6;i++){a[i].value=x%3+1;x/=3;}unsigned ref=0;for(unsigned s=0;s<64;s++){unsigned v=0,end=0;bool ok=true;for(size_t i=0;i<6;i++)if(s&(1U<<i)){if(a[i].start<end)ok=false;end=a[i].end;v+=a[i].value;}if(ok&&v>ref)ref=v;}assert(best(a,6)==ref);++cases;}printf("%u weighted schedules; 46656 reference subsets: PASS\n",cases);
return 0;
}
