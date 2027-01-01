#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Sweep-line peak occupancy */
typedef struct{unsigned s,e;} Interval;
typedef struct{unsigned t;int delta;} Edge;
static bool peak(const Interval *a,size_t n,unsigned *out){if(n>4||!out||(!a&&n))return false;Edge e[8];for(size_t i=0;i<n;i++){if(a[i].s>=a[i].e)return false;e[2*i]=(Edge){a[i].s,1};e[2*i+1]=(Edge){a[i].e,-1};}for(size_t i=1;i<2*n;i++){Edge x=e[i];size_t j=i;while(j&&(e[j-1].t>x.t||(e[j-1].t==x.t&&e[j-1].delta>x.delta))){e[j]=e[j-1];--j;}e[j]=x;}int active=0,p=0;for(size_t i=0;i<2*n;i++){active+=e[i].delta;if(active>p)p=active;}*out=(unsigned)p;return true;}

int main(void)
{
Interval opts[6]={{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};for(unsigned m=0;m<1296;m++){unsigned x=m;Interval a[4];for(size_t i=0;i<4;i++){a[i]=opts[x%6];x/=6;}unsigned ref=0,p;for(unsigned t=0;t<3;t++){unsigned n=0;for(size_t i=0;i<4;i++)if(a[i].s<=t&&t<a[i].e)++n;if(n>ref)ref=n;}assert(peak(a,4,&p)&&p==ref);}Interval b={2,2};unsigned p=99;assert(!peak(&b,1,&p)&&p==99);puts("1296 occupancy configurations; invalid rollback: PASS");
return 0;
}
