#include "module.h"

bool rpm(uint32_t pulses,uint32_t ppr,uint32_t ms,uint32_t *out){if(!out||!ppr||!ms)return false;uint64_t num=(uint64_t)pulses*60000U,den=(uint64_t)ppr*ms;uint64_t q=num/den,r=num%den;if(r>=den-r)++q;if(q>UINT32_MAX)return false;*out=(uint32_t)q;return true;}
