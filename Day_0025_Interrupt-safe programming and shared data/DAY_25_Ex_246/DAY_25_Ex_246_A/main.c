#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CAP 8U
typedef struct{unsigned id,priority;uint64_t seq;} Event;
typedef struct{Event a[CAP];size_t n;uint64_t next;} Queue;
static bool before(Event a,Event b){return a.priority<b.priority||(a.priority==b.priority&&a.seq<b.seq);}
static bool push(Queue *q,unsigned id,unsigned priority){if(q->n==CAP||q->next==UINT64_MAX)return false;Event e={id,priority,q->next++};size_t i=q->n++;while(i){size_t p=(i-1U)/2U;if(!before(e,q->a[p]))break;q->a[i]=q->a[p];i=p;}q->a[i]=e;return true;}
static bool pop(Queue *q,Event *out){if(!q->n)return false;*out=q->a[0];Event e=q->a[--q->n];size_t i=0;while(2U*i+1U<q->n){size_t c=2U*i+1U;if(c+1U<q->n&&before(q->a[c+1U],q->a[c]))++c;if(!before(q->a[c],e))break;q->a[i]=q->a[c];i=c;}q->a[i]=e;return true;}
int main(void){Queue q={0};const unsigned priorities[]={3,1,2,1,3,0,2,1};const unsigned expected[]={5,1,3,7,2,6,0,4};for(unsigned i=0;i<CAP;i++)assert(push(&q,i,priorities[i]));assert(!push(&q,9,0));Event e;for(size_t i=0;i<CAP;i++){assert(pop(&q,&e)&&e.id==expected[i]);printf("Dispatch %u priority %u\n",e.id,e.priority);}assert(!pop(&q,&e));q.next=UINT64_MAX;assert(!push(&q,1,1));puts("Stable priorities, full/empty, sequence overflow: PASS");}
