#include "module.h"

bool reason(unsigned mask,Reason *out){if(!out||(mask&~15U))return false;*out=(mask&8U)?HARDWARE:(mask&4U)?TEMP:(mask&2U)?OVER:(mask&1U)?UNDER:CLEAR;return true;}
