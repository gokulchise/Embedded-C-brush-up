#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Recent packet duplicate suppression */
typedef struct{unsigned a[4];size_t h,n;} Recent;
static bool accept(Recent *r,unsigned id){for(size_t i=0;i<r->n;i++)if(r->a[(r->h+i)%4]==id)return false;if(r->n==4){r->a[r->h]=id;r->h=(r->h+1)%4;}else{r->a[(r->h+r->n)%4]=id;++r->n;}return true;}

int main(void)
{
Recent r={0};unsigned a[]={1,2,1,3,4,2,5,1};bool e[]={true,true,false,true,true,false,true,true};for(size_t i=0;i<8;i++)assert(accept(&r,a[i])==e[i]);puts("8 packets; duplicate rejection and eviction: PASS");
return 0;
}
