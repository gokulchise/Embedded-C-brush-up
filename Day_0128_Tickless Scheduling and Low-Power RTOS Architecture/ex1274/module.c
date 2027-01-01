#include "module.h"
#include <string.h>
bool worthwhile(uint32_t light_uw,uint32_t deep_uw,uint32_t window_ms,uint32_t latency_ms,uint32_t overhead_uj)
{
    if(light_uw<=deep_uw||window_ms<=latency_ms)return false;
    return (uint64_t)(light_uw-deep_uw)*(window_ms-latency_ms)>(uint64_t)overhead_uj*1000U;
}
