#include "module.h"
#include <string.h>

uint16_t median(uint16_t a,uint16_t b,uint16_t c){
    if(a>b){uint16_t t=a;a=b;b=t;}if(b>c){uint16_t t=b;b=c;c=t;}return a>b?a:b;
}
