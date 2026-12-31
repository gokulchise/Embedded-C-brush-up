#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
typedef struct{Record current,saved;bool dirty;uint32_t changed;} Settings;
static void change(Settings *s,uint16_t interval,uint32_t now)
{
    if(s->current.interval==interval)return;
    s->current.interval=interval;s->changed=now;s->dirty=s->current.interval!=s->saved.interval;
}
static bool poll(Settings *s,Flash *f,uint32_t now,size_t budget)
{
    if(!s->dirty||now-s->changed<100U)return false;
    if(!save(f,s->current,budget))return false;
    s->saved=s->current;s->dirty=false;return true;
}
int main(void)
{
    Flash f;flash_init(&f);Settings s={{0,100,1},{0,100,1},false,0};assert(save(&f,s.saved,REC_SIZE));
    change(&s,200,UINT32_MAX-49U);change(&s,300,UINT32_MAX-39U);
    assert(!poll(&s,&f,59U,REC_SIZE));assert(!poll(&s,&f,60U,3U)&&s.dirty);
    assert(poll(&s,&f,61U,REC_SIZE)&&!s.dirty);Record r;assert(select_latest(&f,&r)>=0&&r.interval==300U);
    unsigned erases=f.erases[0]+f.erases[1];assert(!poll(&s,&f,500U,REC_SIZE));assert(erases==f.erases[0]+f.erases[1]);
    puts("Debounce, rollover, retry and no redundant write: PASS");
}
