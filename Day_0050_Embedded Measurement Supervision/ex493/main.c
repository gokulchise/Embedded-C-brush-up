#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {bool intent,confirmed,known,fault;} Actuator;
static void feedback(Actuator *a,bool read_ok,bool actual){a->known=read_ok;if(read_ok)a->confirmed=actual;if(!read_ok||actual!=a->intent){a->fault=true;a->intent=false;}}
int main(void){Actuator a={.intent=true};feedback(&a,true,true);CHECK(a.confirmed&&a.known&&!a.fault);feedback(&a,true,false);CHECK(!a.intent&&!a.confirmed&&a.fault);feedback(&a,false,false);CHECK(!a.known&&a.fault);puts("Intent, feedback mismatch and unknown output: PASS");}
