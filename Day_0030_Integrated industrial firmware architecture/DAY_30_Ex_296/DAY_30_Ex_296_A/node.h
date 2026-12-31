#ifndef NODE_H
#define NODE_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
typedef struct {uint32_t period, freshness; int32_t limit;} Config;
static inline bool configure(Config *dst,Config c){ if(!dst || c.period<10U || c.period>1000U || c.freshness<c.period || c.freshness>5000U || c.limit<0 || c.limit>1250) return false; *dst=c;return true; }
/* Educational linear sensor: ADC 0..4095 maps to -40.0..125.0 C. */
static inline bool convert(uint16_t raw,int32_t *out){if(!out || raw>4095U)return false; *out=(int32_t)(((uint32_t)raw*1650U+2047U)/4095U)-400;return true;}
typedef uint32_t (*Clock)(void *);
typedef struct { bool valid; int32_t value; uint32_t stamp; } Cache;
static inline void cache_put(Cache *c,int32_t v,Clock clock,void *ctx){*c=(Cache){true,v,clock(ctx)};}
static inline bool cache_get(const Cache *c,Clock clock,void *ctx,uint32_t age,int32_t *out){if(!out || !c->valid || clock(ctx)-c->stamp>=age)return false;*out=c->value;return true;}
typedef enum {CMD_START,CMD_STOP,CMD_RESET,CMD_UNKNOWN} Command;
static inline Command decode(const char *p,size_t n){if(!p)return CMD_UNKNOWN; if(n==5U && memcmp(p,"START",5)==0)return CMD_START; if(n==4U && memcmp(p,"STOP",4)==0)return CMD_STOP; if(n==5U && memcmp(p,"RESET",5)==0)return CMD_RESET;return CMD_UNKNOWN;}
typedef struct {bool requested,latched;} Control;
static inline void command(Control *c,Command cmd,bool safe){switch(cmd){case CMD_STOP:c->requested=false;break;case CMD_START:if(safe && !c->latched)c->requested=true;break;case CMD_RESET:if(safe){c->latched=false;c->requested=false;}break;default:break;}}
static inline bool output(Control *c,bool safe){if(!safe){c->latched=true;c->requested=false;}return safe && !c->latched && c->requested;}
#define FRAME_SIZE 6U
static inline uint8_t integrity(const uint8_t *p,size_t n){uint8_t s=0;for(size_t i=0;i<n;i++)s=(uint8_t)(s+p[i]);return s;}
static inline bool encode(int32_t temp,bool alarm,uint8_t *p,size_t cap){if(!p || cap<FRAME_SIZE || temp<-400 || temp>1250)return false;uint16_t biased=(uint16_t)(temp+400);p[0]=0xAA;p[1]=1;p[2]=(uint8_t)(biased>>8);p[3]=(uint8_t)biased;p[4]=(uint8_t)alarm;p[5]=integrity(p,5);return true;}
static inline bool frame_valid(const uint8_t *p,size_t n){return p && n==FRAME_SIZE && p[0]==0xAA && p[1]==1 && p[4]<=1U && (((uint32_t)p[2]<<8)|p[3])<=1650U && p[5]==integrity(p,5);}
typedef struct {uint8_t data[FRAME_SIZE]; size_t sent;bool busy;} Mail;
typedef size_t (*Send)(void *,const uint8_t *,size_t);
static inline bool offer(Mail *m,const uint8_t *p){if(m->busy || !p)return false;memcpy(m->data,p,FRAME_SIZE);m->sent=0;m->busy=true;return true;}
static inline bool flush(Mail *m,Send send,void *ctx){if(!m->busy)return true;size_t n=FRAME_SIZE-m->sent;size_t accepted=send(ctx,m->data+m->sent,n);if(accepted>n)return false;m->sent+=accepted;if(m->sent==FRAME_SIZE)m->busy=false;return !m->busy;}
typedef struct {unsigned pending;} Events;
typedef void (*EventHandler)(void *);
/* Identical pending events; handler is called once for each occurrence. */
static inline unsigned run(Events *e, unsigned budget, EventHandler handler, void *ctx)
{
    unsigned done = 0;
    if (!handler) return 0;
    while (done < budget && e->pending) {
        --e->pending;
        handler(ctx);
        ++done;
    }
    return done;
}
#endif
