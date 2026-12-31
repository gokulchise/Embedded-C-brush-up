#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct{int time;char source;} Sample;
static bool merge(const Sample *a,size_t n,const Sample *b,size_t m,Sample *out,size_t cap){if(n>cap||m>cap-n)return false;size_t i=0,j=0,k=0;while(i<n&&j<m)out[k++]=a[i].time<=b[j].time?a[i++]:b[j++];while(i<n)out[k++]=a[i++];while(j<m)out[k++]=b[j++];return true;}
int main(void){const Sample a[]={{1,'A'},{3,'A'},{5,'A'}},b[]={{2,'B'},{3,'B'}};Sample out[5]={{99,'X'}};assert(!merge(a,3,b,2,out,4));assert(out[0].time==99);assert(merge(a,3,b,2,out,5));assert(out[2].source=='A'&&out[3].source=='B');for(size_t i=0;i<5;i++)printf("%d%c ",out[i].time,out[i].source);puts("\nStable merge: PASS");}
