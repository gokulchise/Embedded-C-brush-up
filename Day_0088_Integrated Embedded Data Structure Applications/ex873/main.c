#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Stable merge of timestamped logs */
typedef struct{unsigned tick,id;} Entry;
static bool merge(const Entry *a,size_t n,const Entry *b,size_t m,Entry *out,size_t cap){if(n>cap||m>cap-n)return false;size_t i=0,j=0,k=0;while(i<n&&j<m)out[k++]=a[i].tick<=b[j].tick?a[i++]:b[j++];while(i<n)out[k++]=a[i++];while(j<m)out[k++]=b[j++];return true;}

int main(void)
{
Entry a[]={{1,0},{3,1},{5,2}},b[]={{2,3},{3,4},{6,5}},out[6]={{99,99}};assert(!merge(a,3,b,3,out,5)&&out[0].id==99);assert(merge(a,3,b,3,out,6));unsigned ids[]={0,3,1,4,2,5};for(size_t i=0;i<6;i++)assert(out[i].id==ids[i]);puts("Stable six-entry merge; capacity rollback: PASS");
return 0;
}
