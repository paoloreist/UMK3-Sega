/* CPU-visible YM2612 timers, in Genesis master clocks. The audio renderer
 * retains its own chip state; these flags are for synchronous bus reads.
 * YM2612 timers: A=(1024-value)*144 YM clocks, B=(256-value)*16*144.
 * Genesis YM clock=master/7. Load transitions 0->1 start a timer; repeated
 * mode writes that clear its flag must not restart its current interval.
 */
#ifndef UMK3_YM_CPU_TIMERS_H
#define UMK3_YM_CPU_TIMERS_H
#include "genesis_bus.h"
#define YM_TIMER_A_MASTER_TICK (144ull * 7ull)
#define YM_TIMER_B_MASTER_TICK (16ull * 144ull * 7ull)
/* The two timers count completed FM samples. Frame boundaries are
   generally not on a YM sample edge. Keep one timebase across frames. */
static uint64_t bo_ym_edge(uint64_t now) {
    const uint64_t period=YM_TIMER_A_MASTER_TICK;
    return (now+period-1u)/period*period;
}
static void ym_timer_update(GenesisBus *b,uint64_t now) {
    now=bo_ym_edge(now);
    if(b->ym_timer_a_running && b->ym_timer_a_period && now>=b->ym_timer_a_deadline) {
        if(b->ym_mode&4u)b->ym_status|=1u;
        uint64_t n=(now-b->ym_timer_a_deadline)/b->ym_timer_a_period+1u;
        b->ym_timer_a_deadline+=n*b->ym_timer_a_period;
    }
    if(b->ym_timer_b_running && b->ym_timer_b_period && now>=b->ym_timer_b_deadline) {
        if(b->ym_mode&8u)b->ym_status|=2u;
        uint64_t n=(now-b->ym_timer_b_deadline)/b->ym_timer_b_period+1u;
        b->ym_timer_b_deadline+=n*b->ym_timer_b_period;
    }
}
static void ym_write_side_effect(GenesisBus *b,uint8_t port,uint8_t val,uint64_t now) {
    now=bo_ym_edge(now);ym_timer_update(b,now);
    unsigned bank=(port>>1)&1u;
    if(!(port&1u)){b->ym_addr[bank]=val;return;}
    if(bank)return;
    uint8_t reg=b->ym_addr[0];
    if(reg==0x24u || reg==0x25u) {
        if(reg==0x24u)b->ym_timer_a=(uint16_t)((b->ym_timer_a&3u)|((uint16_t)val<<2));
        else b->ym_timer_a=(uint16_t)((b->ym_timer_a&0x3fcu)|(val&3u));
        b->ym_timer_a_period=(1024u-b->ym_timer_a)*YM_TIMER_A_MASTER_TICK;
    } else if(reg==0x26u) {
        b->ym_timer_b=val;b->ym_timer_b_period=(256u-val)*YM_TIMER_B_MASTER_TICK;
    } else if(reg==0x27u) {
        if(val&0x10u)b->ym_status&=(uint8_t)~1u;
        if(val&0x20u)b->ym_status&=(uint8_t)~2u;
        b->ym_mode=val;
        if(val&1u) {
            if(!b->ym_timer_a_running) {
                b->ym_timer_a_period=(1024u-b->ym_timer_a)*YM_TIMER_A_MASTER_TICK;
                b->ym_timer_a_deadline=now+b->ym_timer_a_period;
            }
            b->ym_timer_a_running=1;
        } else b->ym_timer_a_running=0;
        if(val&2u) {
            if(!b->ym_timer_b_running) {
                b->ym_timer_b_period=(256u-b->ym_timer_b)*YM_TIMER_B_MASTER_TICK;
                b->ym_timer_b_deadline=now+b->ym_timer_b_period;
            }
            b->ym_timer_b_running=1;
        } else b->ym_timer_b_running=0;
    }
}
#endif
