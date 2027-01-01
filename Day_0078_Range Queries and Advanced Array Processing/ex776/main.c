/* Exercise 776: Capstone: Dynamic telemetry interval statistics */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};typedef struct{uint32_t sum;uint16_t min,max;} Stats;typedef struct{Stats t[2*N];} Monitor;
static Stats join(Stats a,Stats b){return (Stats){a.sum+b.sum,a.min<b.min?a.min:b.min,a.max>b.max?a.max:b.max};}
static void init(Monitor *m){memset(m,0,sizeof *m);}
static bool update(Monitor *m,size_t i,uint16_t v){if(!m||i>=N||v>4095)return false;i+=N;m->t[i]=(Stats){v,v,v};for(i/=2;i;i/=2)m->t[i]=join(m->t[2*i],m->t[2*i+1]);return true;}
static bool query(const Monitor *m,size_t l,size_t r,Stats *out){if(!m||!out||l>=r||r>N)return false;Stats s={0,UINT16_MAX,0};for(l+=N,r+=N;l<r;l/=2,r/=2){if(l%2)s=join(s,m->t[l++]);if(r%2)s=join(s,m->t[--r]);}*out=s;return true;}
int main(void){Monitor m;init(&m);uint16_t a[N]={0};unsigned c=0;for(unsigned k=0;k<256;++k){size_t i=k%N;uint16_t v=(uint16_t)((k*173U)%4096U);assert(update(&m,i,v));a[i]=v;for(size_t l=0;l<N;++l)for(size_t r=l+1;r<=N;++r){Stats ref={0,UINT16_MAX,0},s;for(size_t j=l;j<r;++j){ref.sum+=a[j];if(a[j]<ref.min)ref.min=a[j];if(a[j]>ref.max)ref.max=a[j];}assert(query(&m,l,r,&s)&&s.sum==ref.sum&&s.min==ref.min&&s.max==ref.max);++c;}}Monitor old=m;assert(!update(&m,N,1)&&!update(&m,0,4096));assert(memcmp(&old,&m,sizeof m)==0);Stats s={99,99,99};assert(!query(&m,2,2,&s)&&s.sum==99&&s.min==99&&s.max==99);init(&m);assert(update(&m,0,100)&&update(&m,1,250)&&update(&m,2,50));assert(query(&m,0,3,&s));printf("Example sum=%u min=%u max=%u\n",(unsigned)s.sum,(unsigned)s.min,(unsigned)s.max);printf("%u dynamic range statistics; rollback: PASS\n",c);return 0;}
