#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CAP 8U
typedef struct{int a[CAP];size_t n;} Heap;
static bool push(Heap *h,int v){if(h->n==CAP)return false;size_t i=h->n++;while(i){size_t p=(i-1U)/2U;if(h->a[p]<=v)break;h->a[i]=h->a[p];i=p;}h->a[i]=v;return true;}
static bool pop(Heap *h,int *v){if(!h->n)return false;*v=h->a[0];int x=h->a[--h->n];size_t i=0;while(2U*i+1U<h->n){size_t c=2U*i+1U;if(c+1U<h->n&&h->a[c+1U]<h->a[c])++c;if(x<=h->a[c])break;h->a[i]=h->a[c];i=c;}h->a[i]=x;return true;}
int main(void){Heap h={0};const int a[]={5,-3,8,2,2,7,0,1};for(size_t i=0;i<CAP;i++)assert(push(&h,a[i]));assert(!push(&h,9));int prev=-100,x;while(pop(&h,&x)){assert(x>=prev);prev=x;printf("%d ",x);}assert(!pop(&h,&x)&&x==8);puts("\nHeap full/empty/order: PASS");}
