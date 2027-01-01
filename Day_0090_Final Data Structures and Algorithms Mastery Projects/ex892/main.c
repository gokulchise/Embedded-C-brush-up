#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Dependency and priority job dispatcher */
typedef struct{unsigned deps,priority;} Job;
static int choose(const Job a[4],unsigned done){if((done&15U)==15U)return -1;int best=-2;for(unsigned i=0;i<4;i++)if(!(done&(1U<<i))&&(a[i].deps&done)==a[i].deps&&(best<0||a[i].priority>a[(unsigned)best].priority))best=(int)i;return best;}

int main(void)
{
Job a[]={{0,1},{1,3},{1,2},{6,4}};unsigned order[]={0,1,2,3},done=0;for(unsigned i=0;i<4;i++){int k=choose(a,done);assert(k==(int)order[i]);done|=1U<<(unsigned)k;}assert(choose(a,done)==-1);for(unsigned d=0;d<16;d++){int ref=-2;if(d==15)ref=-1;else for(int p=4;p>=0&&ref==-2;p--)for(unsigned i=0;i<4;i++)if(!(d&(1U<<i))&&(a[i].deps&d)==a[i].deps&&a[i].priority==(unsigned)p){ref=(int)i;break;}assert(choose(a,d)==ref);}a[0].deps=8;assert(choose(a,0)==-2);puts("16 ready states; ordered dispatch and cycle block: PASS");
return 0;
}
