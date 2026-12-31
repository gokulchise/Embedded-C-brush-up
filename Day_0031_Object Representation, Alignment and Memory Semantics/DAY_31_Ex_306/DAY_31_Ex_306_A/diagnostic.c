#include "diagnostic.h"
bool Diagnostic_Decode(const uint8_t *data,size_t length,Diagnostic *out) {
    if(!data||!out||length<9U||data[0]!=1U||length-9U!=data[8]) return false;
    uint32_t tick=((uint32_t)data[2]<<24U)|((uint32_t)data[3]<<16U)|((uint32_t)data[4]<<8U)|data[5];
    uint32_t u=((uint32_t)data[6]<<8U)|data[7];
    int32_t reading=u<=32767U?(int32_t)u:(int32_t)u-65536;
    Diagnostic temp={data[1],tick,reading,data+9,data[8]};
    *out=temp; return true;
}
