#include "module.h"
#include <string.h>

bool accept(Gate *g,uint16_t raw,uint16_t max_delta){
    if(!g||raw>4095||max_delta>4095)return false;
    unsigned d=raw>=g->raw?(unsigned)raw-g->raw:(unsigned)g->raw-raw;
    if(g->valid&&d>max_delta)return false;
    *g=(Gate){raw,true};return true;
}
