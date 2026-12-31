#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define N 8U
typedef struct{uint32_t tree[N+1U];uint32_t total;} Fenwick;
static size_t lowbit(size_t i){return i&((size_t)0-i);}
static bool add(Fenwick *f,size_t i,uint32_t v){if(i==0||i>N||v>UINT32_MAX-f->total)return false;f->total+=v;for(;i<=N;i+=lowbit(i))f->tree[i]+=v;return true;}
static uint32_t prefix(const Fenwick *f,size_t i){assert(i<=N);uint32_t sum=0;for(;i;i-=lowbit(i))sum+=f->tree[i];return sum;}
int main(void){Fenwick f={0};for(size_t i=1;i<=N;i++)assert(add(&f,i,(uint32_t)i));for(size_t i=0;i<=N;i++)assert(prefix(&f,i)==i*(i+1U)/2U);assert(!add(&f,0,1)&&!add(&f,1,UINT32_MAX));printf("Prefix(5)=%u; range(3..5)=%u\n",(unsigned)prefix(&f,5),(unsigned)(prefix(&f,5)-prefix(&f,2)));puts("All checks: PASS");}
