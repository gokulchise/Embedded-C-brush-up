#include "module.h"
#include <string.h>
#include <stdio.h>

bool topic(const uint8_t *a,size_t n)
{
    if(!a||!n||n>32)return false;
    for(size_t i=0;i<n;++i){unsigned c=a[i];if(!((c>=65&&c<=90)||(c>=97&&c<=122)||(c>=48&&c<=57)||c==47||c==95||c==45))return false;}
    return true;
}
