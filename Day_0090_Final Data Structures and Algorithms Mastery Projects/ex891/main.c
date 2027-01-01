#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Transactional calibration table */
typedef struct{unsigned raw,mv;} Point;
typedef struct{Point a[4];size_t n;} Table;
static bool build(Table *t,const Point *p,size_t n){if(!t||!p||n<2||n>4)return false;Table q={0};for(size_t i=0;i<n;i++){if(p[i].raw>4095||p[i].mv>5000)return false;size_t j=i;while(j&&q.a[j-1].raw>p[i].raw){q.a[j]=q.a[j-1];--j;}q.a[j]=p[i];}for(size_t i=1;i<n;i++)if(q.a[i-1].raw==q.a[i].raw||q.a[i-1].mv>q.a[i].mv)return false;q.n=n;*t=q;return true;}
static bool convert(const Table *t,unsigned x,unsigned *out){if(!out||t->n<2||x<t->a[0].raw||x>t->a[t->n-1].raw)return false;size_t l=0,r=t->n-1;while(r-l>1){size_t m=l+(r-l)/2;if(t->a[m].raw<=x)l=m;else r=m;}Point a=t->a[l],b=t->a[r];*out=a.mv+(unsigned)(((uint64_t)(x-a.raw)*(b.mv-a.mv))/(b.raw-a.raw));return true;}

int main(void)
{
Point a[]={{3000,3010},{0,10},{4000,4010},{1000,1010}};Table t={0};assert(build(&t,a,4));for(unsigned x=0;x<=4000;x++){unsigned v=99;assert(convert(&t,x,&v)&&v==x+10);}a[1].raw=3000;assert(!build(&t,a,4));unsigned v=99;assert(convert(&t,2000,&v)&&v==2010);assert(!convert(&t,4001,&v)&&v==2010);puts("4001 calibration queries; duplicate and range rollback: PASS");
return 0;
}
