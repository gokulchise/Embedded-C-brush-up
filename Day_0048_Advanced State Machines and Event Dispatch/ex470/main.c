#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {bool run;char log[16];size_t n;} Machine;
static void record(Machine *m,char c){CHECK(m->n+1<sizeof m->log);m->log[m->n++]=c;m->log[m->n]=0;}
static void start(Machine *m){if(!m->run){record(m,'X');record(m,'A');m->run=true;record(m,'E');}}
static void sample(Machine *m){if(m->run)record(m,'I');}
int main(void){Machine m={0};start(&m);sample(&m);start(&m);CHECK(strcmp(m.log,"XAEI")==0);printf("Action trace=%s; PASS\n",m.log);}
