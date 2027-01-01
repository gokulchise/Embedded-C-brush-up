#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

#define CAP 4U
typedef struct { unsigned data[CAP]; size_t head,tail,n; } Queue;
static bool push(Queue *q,unsigned v){if(q->n==CAP)return false;q->data[q->head]=v;q->head=(q->head+1)%CAP;++q->n;return true;}
static bool pop(Queue *q,unsigned *v){if(!q->n)return false;*v=q->data[q->tail];q->tail=(q->tail+1)%CAP;--q->n;return true;}
static uint32_t rnd(uint32_t *s){*s=*s*UINT32_C(1664525)+UINT32_C(1013904223);return *s;}
int main(void){
 Queue q={0};unsigned model[CAP]={0};size_t n=0;uint32_t seed=17;unsigned full=0,empty=0;
 for(unsigned i=0;i<10000;++i){
  if(rnd(&seed)>>31){bool ok=push(&q,i);CHECK(ok==(n<CAP));if(ok)model[n++]=i;else ++full;}
  else{unsigned v=UINT_MAX;bool ok=pop(&q,&v);CHECK(ok==(n!=0));if(ok){CHECK(v==model[0]);--n;memmove(model,model+1,n*sizeof *model);}else{CHECK(v==UINT_MAX);++empty;}}
  CHECK(q.n==n&&q.head<CAP&&q.tail<CAP&&q.head==(q.tail+n)%CAP);
  for(size_t j=0;j<n;++j)CHECK(q.data[(q.tail+j)%CAP]==model[j]);
 }
 CHECK(full&&empty);printf("10000 operations; full=%u empty=%u; invariants PASS\n",full,empty);
}
