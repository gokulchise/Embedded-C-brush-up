/* Exercise 761: Earliest-deadline-first offline job ordering */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct{int duration,deadline;} Job;
static int lateness(const Job *a,size_t n){int t=0,m=INT_MIN;for(size_t i=0;i<n;++i){t+=a[i].duration;int l=t-a[i].deadline;if(l>m)m=l;}return m;}
static void order(Job *a,size_t n){for(size_t i=1;i<n;++i){Job x=a[i];size_t j=i;while(j&&a[j-1].deadline>x.deadline){a[j]=a[j-1];--j;}a[j]=x;}}
int main(void){Job a[]={{3,7},{2,2},{4,6}};Job s[3];memcpy(s,a,sizeof a);order(s,3);int best=lateness(s,3);unsigned cases=0;for(size_t i=0;i<3;++i)for(size_t j=0;j<3;++j)if(i!=j){Job p[]={a[i],a[j],a[3-i-j]};assert(best<=lateness(p,3));++cases;}printf("Maximum lateness=%d; %u permutations: PASS\n",best,cases);return 0;}
