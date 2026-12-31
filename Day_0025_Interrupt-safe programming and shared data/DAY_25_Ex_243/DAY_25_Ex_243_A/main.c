#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CAP 8U
typedef enum{EMPTY,LIVE,DEAD} State;
typedef struct{unsigned key;int value;State state;} Slot;
typedef struct{Slot a[CAP];} Map;
static size_t find(const Map *m,unsigned k){for(size_t j=0;j<CAP;j++){size_t i=((size_t)(k%CAP)+j)%CAP;if(m->a[i].state==EMPTY)break;if(m->a[i].state==LIVE&&m->a[i].key==k)return i;}return CAP;}
static bool put(Map *m,unsigned k,int v){size_t i=find(m,k);if(i==CAP){for(size_t j=0;j<CAP;j++){size_t p=((size_t)(k%CAP)+j)%CAP;if(m->a[p].state!=LIVE){i=p;break;}}}if(i==CAP)return false;m->a[i]=(Slot){k,v,LIVE};return true;}
static bool erase(Map *m,unsigned k){size_t i=find(m,k);if(i==CAP)return false;m->a[i].state=DEAD;return true;}
static bool get(const Map *m,unsigned k,int *v){size_t i=find(m,k);if(i==CAP)return false;*v=m->a[i].value;return true;}
int main(void){Map m={0};int v=0;assert(put(&m,1,10)&&put(&m,9,90)&&put(&m,17,170));assert(erase(&m,1)&&get(&m,17,&v)&&v==170);assert(put(&m,25,250)&&put(&m,9,91));assert(get(&m,9,&v)&&v==91);for(unsigned k=2;k<=6;k++)assert(put(&m,k,(int)k));assert(!put(&m,99,0));assert(!get(&m,1,&v)&&v==91);puts("Collisions, tombstone reuse, updates, full: PASS");}
