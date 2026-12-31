#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CAP 16U
static bool maxima(const int *a,size_t n,size_t w,int *out,size_t cap){if(w==0||w>n||n>CAP||cap<n-w+1U)return false;size_t q[CAP],head=0,tail=0;for(size_t i=0;i<n;i++){if(head<tail&&i>=w&&q[head]<=i-w)++head;while(head<tail&&a[q[tail-1U]]<=a[i])--tail;q[tail++]=i;if(i+1U>=w)out[i+1U-w]=a[q[head]];}return true;}
int main(void){int a[]={1,3,-1,-3,5,3,6,7},out[6]={0};assert(!maxima(a,8,0,out,6));assert(!maxima(a,8,3,out,5));assert(maxima(a,8,3,out,6));for(size_t i=0;i<6;i++){int v=a[i];for(size_t j=i;j<i+3;j++)if(a[j]>v)v=a[j];assert(out[i]==v);printf("%d ",v);}puts("\nDeque/reference agreement: PASS");}
