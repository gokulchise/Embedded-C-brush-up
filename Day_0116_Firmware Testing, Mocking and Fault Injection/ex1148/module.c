#include "module.h"
#include <string.h>

int8_t sat_add(int8_t a,int8_t b)
{
    int sum=(int)a+b;
    return (int8_t)(sum>127?127:sum<-128?-128:sum);
}
