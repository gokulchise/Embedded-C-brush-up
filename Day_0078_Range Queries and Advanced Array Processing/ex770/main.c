/* Exercise 770: Two-dimensional prefix sum */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=4};int main(void){int a[N][N],p[N+1][N+1]={0};for(size_t i=0;i<N;++i)for(size_t j=0;j<N;++j){a[i][j]=(int)(i*N+j)-7;p[i+1][j+1]=a[i][j]+p[i][j+1]+p[i+1][j]-p[i][j];}unsigned c=0;for(size_t t=0;t<=N;++t)for(size_t b=t;b<=N;++b)for(size_t l=0;l<=N;++l)for(size_t r=l;r<=N;++r){int sum=0;for(size_t i=t;i<b;++i)for(size_t j=l;j<r;++j)sum+=a[i][j];assert(sum==p[b][r]-p[t][r]-p[b][l]+p[t][l]);++c;}printf("%u rectangles: PASS\n",c);return 0;}
