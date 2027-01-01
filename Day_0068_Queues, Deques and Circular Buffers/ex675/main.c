/* Exercise 675: Fair service of multiple bounded FIFOs */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{N=4};static unsigned pick(unsigned mask,unsigned*next){for(unsigned i=0;i<N;++i){unsigned k=(*next+i)%N;if(mask&(1U<<k)){*next=(k+1)%N;return k;}}return N;}
int main(void){for(unsigned m=0;m<16;++m)for(unsigned start=0;start<N;++start){unsigned next=start;unsigned k=pick(m,&next);if(!m){assert(k==N&&next==start);}else{assert(k<N&&(m&(1U<<k)));for(unsigned i=0;i<(k+N-start)%N;++i)assert(!(m&(1U<<((start+i)%N))));assert(next==(k+1)%N);}}unsigned next=0,count[N]={0};for(unsigned i=0;i<40;++i)++count[pick(15,&next)];for(unsigned i=0;i<N;++i)assert(count[i]==10);puts("64 ready-mask/start cases; 40 fair selections: PASS");}
