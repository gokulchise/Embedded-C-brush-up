/* Exercise 758: Minimum communication channels */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct {int t,delta;} Edge;
static unsigned channels(Edge *a,size_t n){for(size_t i=1;i<n;++i){Edge x=a[i];size_t j=i;while(j&&(a[j-1].t>x.t||(a[j-1].t==x.t&&a[j-1].delta>x.delta))){a[j]=a[j-1];--j;}a[j]=x;}unsigned peak=0;int active=0;for(size_t i=0;i<n;++i){active+=a[i].delta;assert(active>=0);if((unsigned)active>peak)peak=(unsigned)active;}return peak;}
int main(void){Edge a[]={{0,1},{3,-1},{1,1},{4,-1},{3,1},{5,-1}};assert(channels(a,6)==2);puts("Minimum channels=2; coincident endpoints: PASS");return 0;}
