#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum{ERASED,DIRTY,VALID} Kind;
typedef struct{Kind kind;unsigned gen,value;} Slot;
static bool scan(const Slot *s,size_t n,unsigned *out){bool found=false;unsigned best=0,v=0;for(size_t i=0;i<n;++i)if(s[i].kind==VALID&&(!found||s[i].gen>best)){found=true;best=s[i].gen;v=s[i].value;}if(found)*out=v;return found;}
int main(void){Slot s[]={{VALID,1,100},{DIRTY,9,0},{ERASED,0,0},{VALID,2,200},{DIRTY,10,0}};unsigned v=0;CHECK(scan(s,5,&v)&&v==200);printf("Recovered=%u\n",v);CHECK(!scan(s+1,2,&v)&&v==200);puts("Dirty/erased gaps and empty scan: PASS");}
