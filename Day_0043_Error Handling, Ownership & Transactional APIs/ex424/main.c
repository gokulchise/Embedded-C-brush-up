#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {OK,NOT_SENT,UNCERTAIN,PERMANENT} Status;
static bool retry(Status s,bool idempotent,unsigned remaining){return remaining>0&&(s==NOT_SENT||(s==UNCERTAIN&&idempotent));}
static unsigned run(const Status *seq,size_t n,bool idem,unsigned budget){unsigned attempts=0;while(attempts<budget&&attempts<n){Status s=seq[attempts++];if(!retry(s,idem,budget-attempts))break;}return attempts;}
int main(void){Status a[]={NOT_SENT,UNCERTAIN,OK};CHECK(run(a,3,true,3)==3);CHECK(run(a,3,false,3)==2);CHECK(run(a,3,true,1)==1);CHECK(run(a,3,true,0)==0);CHECK(!retry(PERMANENT,true,2)&&!retry(OK,true,2));puts("Bounded retries and uncertain side effects: PASS");}
