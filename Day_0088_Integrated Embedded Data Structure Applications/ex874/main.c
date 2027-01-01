#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Dependency-aware foreground selection */
static int next_job(unsigned done,const unsigned deps[4]){if((done&15U)==15U)return -1;for(unsigned i=0;i<4;i++)if(!(done&(1U<<i))&&(deps[i]&done)==deps[i])return (int)i;return -2;}

int main(void)
{
unsigned d[]={0,1,1,6},done=0;for(unsigned i=0;i<4;i++){int j=next_job(done,d);assert(j==(int)i);done|=1U<<(unsigned)j;}assert(next_job(done,d)==-1);unsigned cyc[]={2,1,1,6};assert(next_job(0,cyc)==-2);puts("Four jobs ordered; completion and cycle blocked: PASS");
return 0;
}
