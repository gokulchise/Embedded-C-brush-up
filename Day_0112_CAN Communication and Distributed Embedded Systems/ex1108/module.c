#include "module.h"
#include <string.h>
bool match(uint16_t id,uint16_t pattern,uint16_t mask)
{
    return id<=2047&&pattern<=2047&&mask<=2047&&(id&mask)==(pattern&mask);
}
