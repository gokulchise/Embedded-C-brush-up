#include "module.h"

bool soc(uint32_t capacity,uint32_t used,unsigned *out){if(!out||!capacity)return false;*out=used>=capacity?0U:(unsigned)(((uint64_t)(capacity-used)*100U+capacity/2U)/capacity);return true;}
