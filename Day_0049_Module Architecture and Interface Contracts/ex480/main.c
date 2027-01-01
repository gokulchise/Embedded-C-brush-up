#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {char name[12];unsigned period;} Config;
static bool configure(Config *c,const char *name,size_t n,unsigned period){if(!c||!name||!n||n>=sizeof c->name||memchr(name,0,n)||period==0)return false;Config tmp={.period=period};memcpy(tmp.name,name,n);*c=tmp;return true;}
int main(void){char source[]="TEMP";Config c={0};CHECK(configure(&c,source,4,100));const char *borrow=c.name;Config snapshot=c;source[0]='X';CHECK(strcmp(c.name,"TEMP")==0);CHECK(configure(&c,"VOLT",4,200));CHECK(strcmp(borrow,"VOLT")==0&&strcmp(snapshot.name,"TEMP")==0);CHECK(!configure(&c,"A",1,0)&&c.period==200);puts("Owned snapshot and borrowed view: PASS");}
