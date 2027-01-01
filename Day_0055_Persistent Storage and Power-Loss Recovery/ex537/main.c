#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool plan(size_t off,size_t n,size_t *first,size_t *last){if(!first||!last||first==last||!n||off>=256||n>256-off||off%4||n%4)return false;*first=off/64;*last=(off+n-1)/64;return true;}
int main(void){size_t a=0,b=0;CHECK(plan(60,12,&a,&b)&&a==0&&b==1);printf("Pages %zu..%zu\n",a,b);CHECK(!plan(62,4,&a,&b));CHECK(!plan(252,8,&a,&b));CHECK(!plan(0,SIZE_MAX,&a,&b));puts("Geometry and range checks: PASS");}
