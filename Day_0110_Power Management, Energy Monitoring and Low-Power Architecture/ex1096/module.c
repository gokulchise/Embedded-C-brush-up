#include "module.h"

bool sample(Monitor *m,uint32_t now,bool valid,uint32_t uw){if(!m)return false;if(!valid||uw>1000000U){m->valid=false;return false;}if(m->valid){uint32_t dt=now-m->stamp;if(dt>1000U){m->valid=false;return false;}uint64_t p=(uint64_t)m->uw*dt+m->rem;uint64_t q=p/1000U;if(q>UINT64_MAX-m->uj){m->valid=false;return false;}m->uj+=q;m->rem=(uint32_t)(p%1000U);}m->stamp=now;m->uw=uw;m->valid=true;return true;}
bool may_sleep(const Monitor *m,uint32_t now,bool pending,unsigned leases){return m&&m->valid&&!pending&&!leases&&now-m->stamp<8U;}
