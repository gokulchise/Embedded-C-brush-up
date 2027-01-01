#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static int correct(const int *a,size_t n){CHECK(n);int m=a[0];for(size_t i=1;i<n;++i)if(a[i]>m)m=a[i];return m;}
static int buggy(const int *a,size_t n){int m=0;for(size_t i=0;i<n;++i)if(a[i]>m)m=a[i];return m;}
static bool fails(const int *a,size_t n){return n&&buggy(a,n)!=correct(a,n);}
int main(void){int a[]={-7,-3,-12,-8,-5};size_t n=sizeof a/sizeof *a;CHECK(fails(a,n));printf("Original length=%zu\n",n);bool changed=true;while(changed){changed=false;for(size_t i=0;i<n;++i){int b[5];size_t k=0;for(size_t j=0;j<n;++j)if(j!=i)b[k++]=a[j];if(fails(b,k)){memcpy(a,b,k*sizeof *a);n=k;changed=true;break;}}}CHECK(n==1&&fails(a,n));CHECK(correct(a,n)==a[0]);printf("Regression fixture={%d}; buggy=%d correct=%d; PASS\n",a[0],buggy(a,n),correct(a,n));}
