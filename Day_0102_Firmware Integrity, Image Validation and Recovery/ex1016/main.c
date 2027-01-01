#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    unsigned cases=0;
    /* Each history: boot good/bad candidate, good/bad commit, confirm correct/stale, or stage. */
    for(unsigned h=0;h<46656;++h){Boot b={.version=1};unsigned code=h;Choice last={RECOVERY,0,0};
        for(unsigned j=0;j<6;++j){unsigned op=code%6U;code/=6U;unsigned old_slot=b.confirmed;uint32_t old_version=b.version;unsigned old_left=b.left;bool old_pending=b.pending;
            if(op==0){bool ok=stage(&b,1U-b.confirmed,b.version+1U,true,true);assert(ok==!old_pending);}
            else if(op<=3){bool candidate_ok=op!=2,commit_ok=op!=3;last=select_boot(&b,true,candidate_ok,commit_ok);
                if(old_pending&&old_left&&candidate_ok){assert(last.kind==(commit_ok?TRIAL:RECOVERY));assert(b.left==old_left-(commit_ok?1U:0U));}
                else assert(last.kind==((old_pending&&!commit_ok)?RECOVERY:CONFIRMED));
            }else{bool expected=b.pending&&b.running&&last.kind==TRIAL&&last.slot==b.candidate&&last.token==b.token&&op==4;assert(confirm(&b,last.slot,last.token,op==4,true)==expected);if(expected)assert(b.confirmed!=old_slot&&b.version==old_version+1U);else assert(b.confirmed==old_slot&&b.version==old_version);}
            assert(b.left<=ATTEMPTS && (!b.running||b.pending));if(op<=3)assert(b.confirmed==old_slot&&b.version==old_version);++cases;
        }
    }
    Boot b={.version=1};assert(stage(&b,1,2,true,true));for(unsigned j=0;j<3;++j)assert(select_boot(&b,true,true,true).kind==TRIAL);assert(select_boot(&b,true,true,true).kind==CONFIRMED);assert(b.confirmed==0);
    assert(stage(&b,1,2,true,true));Choice c=select_boot(&b,true,true,true);assert(!confirm(&b,c.slot,c.token,true,false));assert(confirm(&b,c.slot,c.token,true,true));assert(b.confirmed==1&&b.version==2);assert(select_boot(&b,false,true,true).kind==RECOVERY);
    printf("46656 histories; %u state checks; rollback and confirmation: PASS\n",cases);
    return 0;
}
