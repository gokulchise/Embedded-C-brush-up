#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#ifdef BAD_DUP
#define STOP_ID 16
#else
#define STOP_ID 42
#endif
#define COMMANDS(X) X(START,16) X(STOP,STOP_ID) X(RESET,100)
#define ENUM(n,v) CMD_##n=v,
enum {COMMANDS(ENUM)};
#define CASE(n,v) case CMD_##n: return #n;
static const char *lookup(unsigned id){switch(id){COMMANDS(CASE) default:return NULL;}}
int main(void){assert(strcmp(lookup(16),"START")==0);assert(strcmp(lookup(42),"STOP")==0);assert(strcmp(lookup(100),"RESET")==0);assert(!lookup(17));puts("Sparse IDs 16,42,100; unknown rejected: PASS");}
