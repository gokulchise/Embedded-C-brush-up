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

int main(void){fenv_t saved;CHECK(fegetenv(&saved)==0);int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const char *names[]={"nearest","down","up","toward zero"};double pos[]={2,2,3,2},neg[]={-2,-3,-2,-2};volatile double a=2.5,b=-2.5;for(size_t i=0;i<4;++i){CHECK(fesetround(modes[i])==0);double x=nearbyint(a),y=nearbyint(b);CHECK(x==pos[i]&&y==neg[i]);printf("%s: %.0f %.0f\n",names[i],x,y);}CHECK(fesetenv(&saved)==0);puts("Rounding modes and environment restore PASS");}
