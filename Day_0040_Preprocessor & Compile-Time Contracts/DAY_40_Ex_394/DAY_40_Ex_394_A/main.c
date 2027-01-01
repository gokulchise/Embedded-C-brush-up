#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#ifndef LOG_ENABLED
#define LOG_ENABLED 0
#endif
_Static_assert(LOG_ENABLED==0||LOG_ENABLED==1,"invalid logging flag");
#if LOG_ENABLED
#define LOG(...) ((void)printf(__VA_ARGS__))
#else
#define LOG(...) ((void)0)
#endif
int main(void){unsigned count=0;LOG("Log %u\n",++count);assert(count==(unsigned)LOG_ENABLED);printf("Logging=%d argument evaluations=%u; PASS\n",LOG_ENABLED,count);}
