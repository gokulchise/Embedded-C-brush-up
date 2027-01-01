#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef enum{OK,AGAIN,IO} Status;
typedef struct{Status status;size_t accepted;} Result;
static bool advance(size_t total,size_t *sent,Result r){if(!sent||*sent>total||r.accepted>total-*sent)return false;if(r.status!=OK&&r.status!=AGAIN&&r.status!=IO)return false;*sent+=r.accepted;return true;}
int main(void){size_t sent=0;CHECK(advance(5,&sent,(Result){IO,2})&&sent==2);CHECK(!advance(5,&sent,(Result){OK,4})&&sent==2);CHECK(!advance(5,&sent,(Result){(Status)99,1}));CHECK(advance(5,&sent,(Result){AGAIN,0}));CHECK(advance(5,&sent,(Result){OK,3})&&sent==5);puts("Sent=5; impossible progress rejected: PASS");}
