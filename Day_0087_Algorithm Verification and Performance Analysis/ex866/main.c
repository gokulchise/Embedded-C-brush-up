#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Verified bounded sensor lookup service */
typedef struct{unsigned id;int value;} Record;
typedef struct{Record a[4];size_t n;} Index;
static bool build(Index *out,const Record *a,size_t n){if(!out||(!a&&n)||n>4)return false;Index t={0};for(size_t i=0;i<n;i++){size_t j=t.n;while(j&&t.a[j-1].id>a[i].id){t.a[j]=t.a[j-1];--j;}if(j&&t.a[j-1].id==a[i].id)return false;t.a[j]=a[i];++t.n;}*out=t;return true;}
static bool lookup(const Index *t,unsigned id,int *out){if(!out)return false;size_t l=0,r=t->n;while(l<r){size_t m=l+(r-l)/2;if(t->a[m].id<id)l=m+1;else r=m;}if(l==t->n||t->a[l].id!=id)return false;*out=t->a[l].value;return true;}

int main(void)
{
unsigned good=0,bad=0,checks=0;for(unsigned m=0;m<256;m++){Record a[4];unsigned x=m,seen=0;bool unique=true;for(size_t i=0;i<4;i++){unsigned k=x%4;x/=4;if(seen&(1U<<k))unique=false;seen|=1U<<k;a[i]=(Record){k,(int)i+100};}Index t={.a={{99,7}},.n=1};assert(build(&t,a,4)==unique);if(!unique){assert(t.n==1&&t.a[0].id==99&&t.a[0].value==7);++bad;continue;}++good;for(unsigned k=0;k<6;k++){int v=-1,ref=-1;for(size_t i=0;i<4;i++)if(a[i].id==k)ref=a[i].value;assert(lookup(&t,k,&v)==(ref!=-1)&&v==ref);++checks;}}printf("%u valid permutations, %u duplicate rejections, %u lookup checks: PASS\n",good,bad,checks);
return 0;
}
