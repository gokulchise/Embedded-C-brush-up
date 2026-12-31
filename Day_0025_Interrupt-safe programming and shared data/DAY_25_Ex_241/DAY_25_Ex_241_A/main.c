#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define DOMAIN 16U
typedef struct{unsigned dense[DOMAIN];size_t sparse[DOMAIN];size_t n;} Set;
static bool has(const Set *s,unsigned id){return id<DOMAIN&&s->sparse[id]<s->n&&s->dense[s->sparse[id]]==id;}
static bool add(Set *s,unsigned id){if(id>=DOMAIN||has(s,id))return false;s->sparse[id]=s->n;s->dense[s->n++]=id;return true;}
static bool remove_id(Set *s,unsigned id){if(!has(s,id))return false;size_t i=s->sparse[id];unsigned last=s->dense[--s->n];s->dense[i]=last;s->sparse[last]=i;return true;}
int main(void){Set s={0};for(unsigned i=0;i<DOMAIN;i++)assert(add(&s,i));assert(!add(&s,4)&&!add(&s,16));assert(remove_id(&s,3)&&!has(&s,3)&&has(&s,15));assert(!remove_id(&s,3));assert(add(&s,3));for(unsigned i=0;i<DOMAIN;i++)assert(has(&s,i));printf("Active IDs=%zu; swap-delete: PASS\n",s.n);}
