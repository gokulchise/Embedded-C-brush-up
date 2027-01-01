#include "module.h"
#include <string.h>

static bool fresh(const Node *n,uint32_t now)
{
    return n->valid && now-n->stamp<5U;
}
static bool drive(Node *n,bool on)
{
    if(n->known && n->on==on) return true;
    if(!n->io.write(n->io.ctx,on)) { n->known=false; return false; }
    n->known=true; n->on=on; return true;
}
static void fail(Node *n)
{
    if(n->mode!=FAULT && n->faults<UINT32_MAX) ++n->faults;
    n->mode=FAULT; (void)drive(n,false);
}
bool init(Node *n,Config cfg,Ports io,uint32_t now)
{
    if(!n || !io.read || !io.write || cfg.low>=cfg.high || cfg.high>4095) return false;
    /* Only call on an uninitialized or explicitly decommissioned node. */
    *n=(Node){.cfg=cfg,.io=io,.mode=STOPPED,.last=now};
    if(!drive(n,false)){ fail(n); return false; }
    return true;
}
bool start(Node *n,uint32_t now)
{
    if(!n || n->mode!=STOPPED || !n->known || n->on || !fresh(n,now)) return false;
    n->mode=RUNNING;
    if(n->raw<=n->cfg.low && !drive(n,true)){fail(n);return false;}
    return true;
}
void stop(Node *n)
{
    if(!n || n->mode==OFF) return;
    if(n->mode!=FAULT) n->mode=STOPPED;
    if(!drive(n,false)) fail(n);
}
bool reset(Node *n,uint32_t now,bool healthy)
{
    if(!n || n->mode!=FAULT || !healthy || !fresh(n,now)) return false;
    if(!drive(n,false)) return false;
    n->mode=STOPPED; return true;
}
void step(Node *n,uint32_t now,bool trip)
{
    if(!n || n->mode==OFF) return;
    if(trip){ n->valid=false; fail(n); return; }
    if(n->mode==RUNNING && !fresh(n,now)) fail(n);
    if(now-n->last<2U) return;
    n->last=now;
    uint16_t raw=0;
    if(!n->io.read(n->io.ctx,&raw) || raw>4095){n->valid=false;fail(n);return;}
    n->raw=raw;n->stamp=now;n->valid=true;
    if(n->mode==RUNNING){
        bool on=n->raw<=n->cfg.low || (n->raw<n->cfg.high && n->on);
        if(!drive(n,on)) fail(n);
    } else if(!drive(n,false)) fail(n);
}
bool telemetry(const Node *n,uint32_t now,uint8_t out[5])
{
    if(!n || !out || n->mode==OFF || !fresh(n,now)) return false;
    out[0]=(uint8_t)n->mode;out[1]=(uint8_t)(n->raw>>8);out[2]=(uint8_t)n->raw;
    out[3]=(uint8_t)(!n->known?2U:n->on?1U:0U);
    out[4]=(uint8_t)(out[0]^out[1]^out[2]^out[3]);return true;
}
