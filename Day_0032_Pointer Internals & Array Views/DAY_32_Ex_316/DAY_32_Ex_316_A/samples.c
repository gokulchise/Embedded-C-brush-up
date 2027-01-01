#include "samples.h"
#include <stdint.h>
bool Sample_Average(SampleView v,size_t channel,uint16_t *out)
{
    if(!out || !v.data || !v.channels || !v.frames || channel>=v.channels ||
       v.frames>v.capacity/v.channels || v.frames>UINT64_MAX/UINT16_MAX) return false;
    uint64_t sum=0;
    for(size_t f=0;f<v.frames;++f) sum+=v.data[f*v.channels+channel];
    uint64_t count=(uint64_t)v.frames;
    uint64_t q=sum/count,r=sum%count;
    if(r>=count-r) ++q;
    *out=(uint16_t)q;return true;
}
