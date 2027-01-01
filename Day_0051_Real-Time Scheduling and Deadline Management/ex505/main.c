#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define N 4U
static unsigned pick(const bool ready[N],unsigned *next){for(unsigned i=0;i<N;++i){unsigned k=(*next+i)%N;if(ready[k]){*next=(k+1U)%N;return k;}}return N;}
int main(void){bool a[N]={true,false,true,true};unsigned next=0;for(unsigned i=0;i<12;++i){unsigned expected[]={0,2,3};CHECK(pick(a,&next)==expected[i%3]);}for(unsigned i=0;i<N;++i)a[i]=false;CHECK(pick(a,&next)==N);puts("0,2,3 round robin; 12 selections; empty scan: PASS");}
