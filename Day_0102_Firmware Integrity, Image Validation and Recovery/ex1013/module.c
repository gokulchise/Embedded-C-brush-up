#include "module.h"
#include <string.h>

bool reserve(Trial *t,bool commit_ok){if(!t || !t->left || !commit_ok)return false;--t->left;return true;}
