#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
static bool reply(char *b,size_t cap,unsigned v){if(!b||!cap)return false;int n=snprintf(b,cap,"TEMP=%u",v);return n>=0&&(size_t)n<cap;}
int main(void){char full[9],tiny[5];volatile size_t short_cap=sizeof tiny;assert(reply(full,sizeof full,365));assert(strcmp(full,"TEMP=365")==0);assert(!reply(tiny,short_cap,365));assert(strcmp(tiny,"TEMP")==0);assert(!reply(tiny,0,365));printf("Full=%s truncated=%s; PASS\n",full,tiny);}
