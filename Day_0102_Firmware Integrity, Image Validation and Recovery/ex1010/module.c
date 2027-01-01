#include "module.h"
#include <string.h>

bool compatible(ImageInfo i,unsigned family,unsigned rev,unsigned boot)
{
    return i.min_rev<=i.max_rev && i.family==family && rev>=i.min_rev && rev<=i.max_rev && boot>=i.min_boot;
}
