#include "module.h"
#include <string.h>
#include <stdio.h>

Kind classify(const char *s)
{
    if (!s) return OTHER;
    if (!strcmp(s,"OK")) return OK;
    if (!strcmp(s,"ERROR")) return ERROR;
    if (!strncmp(s,"+CME ERROR:",11) || !strncmp(s,"+CMS ERROR:",11)) return EXT_ERROR;
    if (!strncmp(s,"+CEREG:",7)) return REG_LINE;
    return OTHER;
}
