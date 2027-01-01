#include "module.h"
#include <string.h>
bool allowed(unsigned irq,unsigned threshold)
{
    return irq<16&&threshold>0&&threshold<16&&irq>=threshold;
}
