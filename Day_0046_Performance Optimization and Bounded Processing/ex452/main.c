#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
typedef struct{const uint16_t *a;size_t n,next;uint64_t sum;} Job;
static size_t step(Job *j,size_t budget){size_t work=0;while(work<budget&&j->next<j->n){j->sum+=j->a[j->next++];++work;}return work;}
int main(void){const uint16_t a[]={1,2,3,4,5,6,7};Job j={a,7,0,0};CHECK(step(&j,0)==0&&j.next==0);
    while(j.next<j.n){size_t w=step(&j,3);CHECK(w<=3);printf("Processed=%zu next=%zu\n",w,j.next);}
    CHECK(j.sum==28&&step(&j,3)==0);printf("Sum=%" PRIu64 "; budget PASS\n",j.sum);}
