#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

enum{LIM=256};typedef struct{uint32_t p,a;uint64_t err,den;} Plan;
/* Absolute frequency error = err/den. Bounded clock and target keep cross products in uint64_t. */
static Plan candidate(uint32_t clk,uint32_t hz,uint32_t p,uint32_t a){uint64_t den=(uint64_t)p*a,x=(uint64_t)hz*den;return (Plan){p,a,x>clk?x-clk:clk-x,den};}
static bool better(Plan x,Plan y){uint64_t l=x.err*y.den,r=y.err*x.den;return l<r||(l==r&&(x.p<y.p||(x.p==y.p&&x.a<y.a)));}
static bool plan(uint32_t clk,uint32_t hz,Plan *out){if(!out||!clk||clk>1000000||!hz||hz>clk)return false;Plan best=candidate(clk,hz,1,1);for(uint32_t p=1;p<=LIM;p++){uint32_t a=clk/(hz*p);if(a<1)a=1;if(a>LIM)a=LIM;Plan x=candidate(clk,hz,p,a);if(better(x,best))best=x;if(a<LIM){x=candidate(clk,hz,p,a+1);if(better(x,best))best=x;}}*out=best;return true;}
int main(void){unsigned cases=0;for(uint32_t clk=1000;clk<=4000;clk+=1000)for(uint32_t hz=1;hz<=32;hz++){Plan p;assert(plan(clk,hz,&p));Plan ref=candidate(clk,hz,1,1);for(uint32_t i=1;i<=LIM;i++)for(uint32_t j=1;j<=LIM;j++){Plan x=candidate(clk,hz,i,j);if(better(x,ref))ref=x;}assert(p.p==ref.p&&p.a==ref.a);cases++;}Plan p;assert(plan(1000000,1000,&p));printf("1 MHz -> 1 kHz: PSC=%" PRIu32 " ARR=%" PRIu32 " achieved=%.3f Hz\n",p.p-1,p.a-1,1000000.0/(double)p.den);assert(p.err==0);assert(!plan(1,0,&p)&&p.err==0);printf("%u exhaustive divider comparisons; rollback: PASS\n",cases);}
