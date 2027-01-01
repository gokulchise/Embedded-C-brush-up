#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Bounded LRU measurement cache */
typedef struct{unsigned key;int value;} Entry;
typedef struct{Entry a[4];size_t n;} Cache;
static size_t find(const Cache *c,unsigned k){size_t i=0;while(i<c->n&&c->a[i].key!=k)++i;return i;}
static void promote(Cache *c,size_t i,Entry e){while(i){c->a[i]=c->a[i-1];--i;}c->a[0]=e;}
static void put(Cache *c,unsigned k,int v){size_t i=find(c,k);if(i==c->n){if(c->n<4)++c->n;else --i;}promote(c,i,(Entry){k,v});}
static bool get(Cache *c,unsigned k,int *out){size_t i=find(c,k);if(i==c->n)return false;Entry e=c->a[i];promote(c,i,e);*out=e.value;return true;}

int main(void)
{
Cache c={0};for(unsigned i=0;i<4;i++)put(&c,i,(int)i+10);int v;assert(get(&c,0,&v)&&v==10);put(&c,4,14);assert(!get(&c,1,&v)&&v==10);put(&c,2,99);assert(get(&c,2,&v)&&v==99);unsigned ref[]={2,4,0,3};for(size_t i=0;i<4;i++)assert(c.a[i].key==ref[i]);puts("LRU hit, update, miss and eviction: PASS");
return 0;
}
