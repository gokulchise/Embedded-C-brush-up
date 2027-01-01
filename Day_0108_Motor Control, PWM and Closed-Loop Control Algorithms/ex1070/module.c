#include "module.h"

bool advance(unsigned *phase,bool forward,uint8_t *pattern){static const uint8_t a[]={5,6,10,9};if(!phase||!pattern||*phase>=4)return false;*phase=(*phase+(forward?1U:3U))%4;*pattern=a[*phase];return true;}
