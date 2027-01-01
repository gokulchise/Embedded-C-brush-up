#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {bool ready;uint32_t deadline;} Job;
static size_t pick(const Job *a,size_t n){size_t best=n;for(size_t i=0;i<n;++i)if(a[i].ready&&(best==n||a[i].deadline<a[best].deadline))best=i;return best;}
int main(void){Job a[]={{true,20},{false,5},{true,10},{true,10}};CHECK(pick(a,4)==2);a[2].ready=false;CHECK(pick(a,4)==3);a[0].ready=a[3].ready=false;CHECK(pick(a,4)==4);puts("EDF selection, deterministic tie, empty ready set: PASS");}
