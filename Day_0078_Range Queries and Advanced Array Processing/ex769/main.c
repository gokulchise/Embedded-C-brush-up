/* Exercise 769: Difference array for batched calibration updates */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};static bool update(int64_t *d,size_t l,size_t r,int32_t v){if(l>r||r>N)return false;d[l]+=v;d[r]-=v;return true;}
int main(void){int64_t d[N+1]={0},ref[N]={0};for(size_t l=0;l<=N;++l)for(size_t r=l;r<=N;++r){assert(update(d,l,r,2));for(size_t i=l;i<r;++i)ref[i]+=2;}assert(update(d,2,5,-7));for(size_t i=2;i<5;++i)ref[i]-=7;int64_t s=0;for(size_t i=0;i<N;++i){s+=d[i];assert(s==ref[i]);}assert(!update(d,3,2,1));puts("46 updates; materialization and invalid range: PASS");return 0;}
