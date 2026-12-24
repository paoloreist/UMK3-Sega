/* Static C translation of four instruction sites in the two frame mailbox
 * waits. Never collapse the loop: every guest access, IRQ and yield remains
 * at the original instruction boundary. No decoder or exec_one on this path.
 * These are blocks inside functions, not four newly recovered functions. */
#include "genesis_runtime.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
static const uint32_t sites[]={0xfaa2,0xfaa8,0x619ac,0x619b2};
static unsigned costs[4];
static int initialized,disabled;
uint64_t umk3_wait_instructions,umk3_wait_sites[4];
int umk3_native_wait_step(uint32_t pc)
{
    unsigned index;
    switch(pc) {
        case 0xfaa2:index=0;break;
        case 0xfaa8:index=1;break;
        case 0x619ac:index=2;break;
        case 0x619b2:index=3;break;
        default:return 0;
    }
    if(!initialized) {
        disabled=getenv("UMK3_NATIVE_OFF")!=NULL || getenv("GENESIS_FORCE_INTERP")!=NULL;
        if(!disabled)for(unsigned i=0;i<4;i++)costs[i]=umk3_baseline_instruction_cycles(sites[i]);
        initialized=1;
    }
    if(disabled)return 0;
    static const unsigned char test[]={0x4a,0x39,0,0xff,0xa0,0x18};
    static const unsigned char branch[]={0x66,0xf8};
    if(memcmp(g_rom+pc,(index&1)?branch:test,(index&1)?2:6))return 0;
    uint32_t next;
    if(!(index&1)) {
        unsigned value=m68k_read8(0xffa018);
        g_cpu.SR&=(uint16_t)~15u;
        if(!value)g_cpu.SR|=4;
        if(value&0x80)g_cpu.SR|=8;
        next=pc+6;
    } else {
        next=(g_cpu.SR&4)?pc+2:pc-6;
    }
    g_cpu.PC=next;
    umk3_trace_pc(pc);
    umk3_wait_instructions++;umk3_wait_sites[index]++;g_native_insn_count++;
    g_cycle_accumulator+=costs[index];g_audio_cycle_counter+=costs[index];
    if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();
    GEN_COSIM_TICK(costs[index]);
    return 1;
}
void umk3_native_wait_summary(void)
{
    fprintf(stderr,"PORT_NATIVE_WAIT instructions=%llu FAA2=%llu FAA8=%llu 619AC=%llu 619B2=%llu\n",
        (unsigned long long)umk3_wait_instructions,
        (unsigned long long)umk3_wait_sites[0],(unsigned long long)umk3_wait_sites[1],
        (unsigned long long)umk3_wait_sites[2],(unsigned long long)umk3_wait_sites[3]);
}
