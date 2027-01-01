#include "module.h"
#include <string.h>

bool stage(Boot *b,unsigned slot,uint32_t version,bool eligible,bool commit_ok)
{
    if(!b || slot>1 || slot==b->confirmed || b->pending || !eligible || version<=b->version || !commit_ok)return false;
    b->candidate=slot;b->candidate_version=version;b->left=ATTEMPTS;b->pending=true;b->running=false;return true;
}
Choice select_boot(Boot *b,bool confirmed_ok,bool candidate_ok,bool commit_ok)
{
    Choice recovery={RECOVERY,0,0};if(!b)return recovery;
    b->running=false;
    if(b->pending && b->left && candidate_ok && b->token!=UINT32_MAX){
        if(!commit_ok)return recovery;
        --b->left;++b->token;b->running=true;return (Choice){TRIAL,b->candidate,b->token};
    }
    if(b->pending){if(!commit_ok)return recovery;b->pending=false;b->left=0;}
    return confirmed_ok?(Choice){CONFIRMED,b->confirmed,0}:recovery;
}
bool confirm(Boot *b,unsigned slot,uint32_t token,bool healthy,bool commit_ok)
{
    if(!b || !b->pending || !b->running || slot!=b->candidate || token!=b->token || !healthy || !commit_ok)return false;
    b->confirmed=b->candidate;b->version=b->candidate_version;b->pending=false;b->running=false;b->left=0;return true;
}
