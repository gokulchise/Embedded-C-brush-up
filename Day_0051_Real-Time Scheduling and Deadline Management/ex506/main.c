#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define N 2U
typedef struct {unsigned period,cost,next,deadline,remaining,released,completed,missed;} Task;
static void run(Task tasks[N],unsigned horizon,unsigned *trace){for(unsigned t=0;t<=horizon;++t){for(unsigned i=0;i<N;++i){Task *a=&tasks[i];if(a->remaining&&a->deadline==t){++a->missed;a->remaining=0;}}if(t==horizon)break;for(unsigned i=0;i<N;++i){Task *a=&tasks[i];if(t==a->next){CHECK(!a->remaining);a->remaining=a->cost;a->deadline=t+a->period;a->next=a->deadline;++a->released;}}unsigned best=N;for(unsigned i=0;i<N;++i)if(tasks[i].remaining&&(best==N||tasks[i].deadline<tasks[best].deadline))best=i;trace[t]=best;if(best<N){if(--tasks[best].remaining==0)++tasks[best].completed;}}}
int main(void){unsigned trace[20];Task tasks[N]={{.period=4,.cost=1},{.period=5,.cost=2}};run(tasks,20,trace);CHECK(tasks[0].released==5&&tasks[0].completed==5&&tasks[0].missed==0);CHECK(tasks[1].released==4&&tasks[1].completed==4&&tasks[1].missed==0);unsigned idle=0;for(unsigned t=0;t<20;++t){if(trace[t]==N)++idle;printf("%c",trace[t]==N?'-':(trace[t]==0?'A':'B'));}puts("");CHECK(idle==7);Task overloaded[N]={{.period=4,.cost=3},{.period=5,.cost=2}};run(overloaded,20,trace);CHECK(overloaded[0].missed+overloaded[1].missed>0);for(unsigned i=0;i<N;++i)CHECK(overloaded[i].released==overloaded[i].completed+overloaded[i].missed);printf("Feasible: 9 jobs, 7 idle ticks; overloaded misses=%u: PASS\n",overloaded[0].missed+overloaded[1].missed);}
