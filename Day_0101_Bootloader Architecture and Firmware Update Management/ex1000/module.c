#include "module.h"
#include <string.h>

Decision admit(unsigned board, uint32_t version, uint32_t current, uint32_t floor)
{
    if (board!=7) return WRONG_BOARD;
    if (version<floor) return ROLLBACK;
    if (version<=current) return NOT_UPGRADE;
    return ADMIT;
}
