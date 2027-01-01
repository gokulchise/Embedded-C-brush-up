#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum{ERASED,DIRTY,COMMITTED} Kind;
static Kind classify(const uint8_t p[4]){if(p[0]==255&&p[1]==255&&p[2]==255&&p[3]==255)return ERASED;if(p[0]==0xA5&&p[2]==(uint8_t)(p[0]^p[1])&&p[3]==0)return COMMITTED;return DIRTY;}
int main(void){uint8_t p[]={255,255,255,255};CHECK(classify(p)==ERASED);p[0]=0xA5;p[1]=42;p[2]=(uint8_t)(p[0]^p[1]);CHECK(classify(p)==DIRTY);p[3]=0;CHECK(classify(p)==COMMITTED);p[1]^=1U;CHECK(classify(p)==DIRTY);puts("Erased -> dirty -> committed; corruption rejected: PASS");}
