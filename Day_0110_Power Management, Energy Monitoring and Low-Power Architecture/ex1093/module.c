#include "module.h"

bool allowed(unsigned required,unsigned idle,unsigned leases,bool pending,bool wake){return required!=0&&!(required&~15U)&&(idle&required)==required&&!leases&&!pending&&!wake;}
