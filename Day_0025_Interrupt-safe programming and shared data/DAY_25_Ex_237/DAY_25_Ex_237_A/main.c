#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static size_t bound(const int *a,size_t n,int key,bool upper){
 size_t lo=0,hi=n;
 while(lo<hi){size_t mid=lo+(hi-lo)/2U;
  if(a[mid]<key || (upper && a[mid]==key)) lo=mid+1U; else hi=mid;
 } return lo;
}
int main(void){const int a[]={1,3,3,3,7,9};
 for(int k=0;k<=10;k++){size_t l=0,u=0;while(l<6U&&a[l]<k)++l;while(u<6U&&a[u]<=k)++u;assert(bound(a,6,k,false)==l&&bound(a,6,k,true)==u);}
 assert(bound(NULL,0,3,false)==0);printf("Key 3: range [%zu,%zu)\n",bound(a,6,3,false),bound(a,6,3,true));puts("All checks: PASS");}
