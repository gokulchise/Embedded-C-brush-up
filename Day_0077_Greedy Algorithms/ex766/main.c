/* Exercise 766: Capstone: Maximum nonoverlapping diagnostic jobs */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum {N=4};typedef struct{unsigned s,e,id;} Job;
static bool schedule(const Job *a,size_t n,unsigned *out){if(n>N||(!a&&n)||!out)return false;Job b[N];for(size_t i=0;i<n;++i){if(a[i].s>=a[i].e)return false;b[i]=a[i];b[i].id=(unsigned)i;}for(size_t i=1;i<n;++i){Job x=b[i];size_t j=i;while(j&&b[j-1].e>x.e){b[j]=b[j-1];--j;}b[j]=x;}unsigned mask=0,end=0;for(size_t i=0;i<n;++i)if(b[i].s>=end){mask|=1U<<b[i].id;end=b[i].e;}*out=mask;return true;}
static unsigned count(unsigned m){unsigned n=0;while(m){n+=m&1U;m>>=1;}return n;}
static bool valid(const Job *a,unsigned m){for(unsigned i=0;i<N;++i)for(unsigned j=i+1;j<N;++j)if((m&(1U<<i))&&(m&(1U<<j))&&a[i].s<a[j].e&&a[j].s<a[i].e)return false;return true;}
int main(void){const Job pool[]={{0,1,0},{0,2,0},{1,2,0},{1,3,0},{2,3,0},{0,3,0}};for(unsigned h=0;h<1296;++h){Job a[N];unsigned x=h;for(size_t i=0;i<N;++i){a[i]=pool[x%6];x/=6;}unsigned m=0,best=0;assert(schedule(a,N,&m)&&valid(a,m));for(unsigned s=0;s<16;++s)if(valid(a,s)&&count(s)>best)best=count(s);assert(count(m)==best);}Job bad={2,2,0};unsigned m=99;assert(!schedule(&bad,1,&m)&&m==99);puts("1296 job sets; 20736 subset checks; rollback: PASS");return 0;}
