#include "module.h"

bool read_reg(const I2c *i,uint8_t addr,uint8_t reg,uint8_t *out){uint8_t v=0;if(!i||!i->transfer||!out||addr>0x7f||!i->transfer(i->ctx,addr,&reg,1,&v,1))return false;*out=v;return true;}
