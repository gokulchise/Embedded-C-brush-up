#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef enum{ZERO,SUBNORMAL,NORMAL,INFINITY_WORD,NAN_WORD} Kind;
static Kind classify(uint32_t u){uint32_t e=(u>>23)&255U,f=u&0x7FFFFFU;if(e==0U)return f==0U?ZERO:SUBNORMAL;if(e==255U)return f==0U?INFINITY_WORD:NAN_WORD;return NORMAL;}
int main(void){uint32_t u[]={0,0x80000000U,1,0x007FFFFFU,0x3F800000U,0x7F7FFFFFU,0x7F800000U,0xFF800000U,0x7FC00000U,0x7F800001U};Kind expected[]={ZERO,ZERO,SUBNORMAL,SUBNORMAL,NORMAL,NORMAL,INFINITY_WORD,INFINITY_WORD,NAN_WORD,NAN_WORD};const char *names[]={"ZERO","SUBNORMAL","NORMAL","INFINITY","NAN"};for(size_t i=0;i<sizeof u/sizeof u[0];++i){Kind k=classify(u[i]);CHECK(k==expected[i]);printf("%08" PRIX32 " %s\n",u[i],names[k]);}puts("Raw classification PASS");}
