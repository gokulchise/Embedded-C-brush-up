#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Amortized buffer growth analysis */
typedef struct{size_t n,cap,moves;} Model;
static bool append(Model *m){if(m->n==m->cap){if(m->cap>SIZE_MAX/2)return false;m->moves+=m->n;m->cap=m->cap?2*m->cap:1;}++m->n;return true;}

int main(void)
{
Model m={0};for(size_t i=1;i<=1024;i++){assert(append(&m));assert(m.n==i&&m.cap>=i&&m.moves<2*i);}printf("1024 appends; capacity=%zu, copied=%zu: PASS\n",m.cap,m.moves);
return 0;
}
