/* Explicit C translation of two stock leaf bodies; no opcode execution loop.
 * The final RTS stays with the calling engine's return ABI. See disassembly.
 * Timing retains the existing runtime's PRM estimates, not hardware-exact cost.
 */
#include "genesis_runtime.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

extern void umk3_trace_pc(uint32_t pc);
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
uint64_t umk3_leaf_calls[2], umk3_leaf_instructions;
int umk3_profile_enabled;
uint64_t umk3_interpreted_buckets[0x4000]; /* 256-byte ROM ranges, opt-in. */
static const unsigned pcs[]={0xe794,0xe798,0xe79e,0xe7a2,
 0xf47c,0xf47e,0xf480,0xf482,0xf488,0xf48c,0xf48e,0xf490,0xf492,0xf496,0xf498,0xf49a,0xf49e};
static unsigned costs[sizeof pcs/sizeof pcs[0]];
static int initialized,disabled;
static void nz(uint32_t value,unsigned sign) {
    g_cpu.SR&=(uint16_t)~15u;
    if(!value)g_cpu.SR|=4;
    if(value&sign)g_cpu.SR|=8;
}
static void zbit(uint32_t value,uint32_t mask) {
    g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
}
static void tick(unsigned slot,uint32_t next) {
    g_cpu.PC=next;
    umk3_trace_pc(pcs[slot]);
    umk3_leaf_instructions++;g_native_insn_count++;
    g_cycle_accumulator+=costs[slot];g_audio_cycle_counter+=costs[slot];
    if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();
    GEN_COSIM_TICK(costs[slot]);
}
static void rng_body(void) {
    g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|0x8705;nz(0x8705,0x8000);tick(0,0xe798);
    g_cpu.D[0]=(uint32_t)(uint16_t)g_cpu.D[0]*m68k_read16(0xff0014);nz(g_cpu.D[0],0x80000000u);tick(1,0xe79e);
    uint32_t a=(uint16_t)g_cpu.D[0],b=0x3619,sum=a+b,r=(uint16_t)sum;
    g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|r;
    g_cpu.SR&=(uint16_t)~31u;
    if(sum>65535)g_cpu.SR|=17;
    if(!r)g_cpu.SR|=4;
    if(r&0x8000)g_cpu.SR|=8;
    if((~(a^b)&(a^r))&0x8000)g_cpu.SR|=2;
    tick(2,0xe7a2);
    m68k_write16(0xff0014,(uint16_t)g_cpu.D[0]);nz((uint16_t)g_cpu.D[0],0x8000);tick(3,0xe7a8);
}
static void remap_body(void) {
    g_cpu.D[3]=0;nz(0,0x80000000u);tick(4,0xf47e);
    g_cpu.D[4]=0;nz(0,0x80000000u);tick(5,0xf480);
    g_cpu.D[5]=0;nz(0,0x80000000u);tick(6,0xf482);
    g_cpu.A[1]=0xf4d0;tick(7,0xf488);
    g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|5;nz(5,0x8000);tick(8,0xf48c);
    for(;;) {
        unsigned v=m68k_read8(g_cpu.A[1]);g_cpu.A[1]++;
        g_cpu.D[3]=(g_cpu.D[3]&0xffffff00u)|v;nz(v,0x80);tick(9,0xf48e);
        v=m68k_read8(g_cpu.A[0]);g_cpu.A[0]++;
        g_cpu.D[4]=(g_cpu.D[4]&0xffffff00u)|v;nz(v,0x80);tick(10,0xf490);
        uint32_t mask=1u<<(g_cpu.D[4]&31);
        zbit(g_cpu.D[0],mask);tick(11,0xf492);
        int skip=(g_cpu.SR&4)!=0;tick(12,skip?0xf49a:0xf496);
        if(!skip) {
            mask=1u<<(g_cpu.D[4]&31);zbit(g_cpu.D[0],mask);g_cpu.D[0]&=~mask;tick(13,0xf498);
            mask=1u<<(g_cpu.D[3]&31);zbit(g_cpu.D[5],mask);g_cpu.D[5]|=mask;tick(14,0xf49a);
        }
        unsigned count=(uint16_t)(g_cpu.D[2]-1);
        g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|count;
        tick(15,count!=65535?0xf48c:0xf49e);
        if(count==65535)break;
    }
    g_cpu.D[0]|=g_cpu.D[5];nz(g_cpu.D[0],0x80000000u);tick(16,0xf4a0);
}
int umk3_native_block_try(uint32_t pc) {
    if(pc!=0xe794 && pc!=0xf47c)return 0;
    if(!initialized) {
        disabled=getenv("UMK3_NATIVE_OFF")!=NULL || getenv("GENESIS_FORCE_INTERP")!=NULL;
        if(!disabled)for(unsigned i=0;i<sizeof pcs/sizeof pcs[0];i++)costs[i]=umk3_baseline_instruction_cycles(pcs[i]);
        initialized=1;
    }
    if(disabled)return 0;
    static const unsigned char rng[]={0x30,0x3c,0x87,0x05,0xc0,0xf9,0,0xff,0,0x14,0x06,0x40,0x36,0x19,0x33,0xc0,0,0xff,0,0x14,0x4e,0x75};
    static const unsigned char remap[]={0x76,0,0x78,0,0x7a,0,0x43,0xf9,0,0,0xf4,0xd0,0x34,0x3c,0,5,0x16,0x19,0x18,0x18,0x09,0,0x67,0,0,6,0x09,0x80,0x07,0xc5,0x51,0xca,0xff,0xf0,0x80,0x85,0x4e,0x75};
    if(pc==0xe794) {
        if(memcmp(g_rom+pc,rng,sizeof rng))return 0;
        umk3_leaf_calls[0]++;rng_body();
    } else {
        if(memcmp(g_rom+pc,remap,sizeof remap))return 0;
        umk3_leaf_calls[1]++;remap_body();
    }
    return 1;
}
/* An explicit stop inside a leaf must keep instruction-granular behavior. */
int umk3_native_block_try_until(uint32_t pc,uint32_t stop) {
    if((pc==0xe794 && stop>pc && stop<0xe7a8) ||
       (pc==0xf47c && stop>pc && stop<0xf4a0))return 0;
    return umk3_native_block_try(pc);
}
extern void umk3_profile_exact_summary(void);
void umk3_native_summary(void) {
    if(umk3_profile_enabled)umk3_profile_exact_summary();
    fprintf(stderr,"PORT_NATIVE_LEAF rng_calls=%llu remap_calls=%llu instructions=%llu\n",(unsigned long long)umk3_leaf_calls[0],(unsigned long long)umk3_leaf_calls[1],(unsigned long long)umk3_leaf_instructions);
    if(umk3_profile_enabled) {
        FILE *f=fopen("interpreter_hotspots.csv","wb");
        if(f){fputs("rom_start,rom_end,interpreted_instructions\n",f);
            for(unsigned i=0;i<0x4000;i++)if(umk3_interpreted_buckets[i])fprintf(f,"%06X,%06X,%llu\n",i<<8,(i<<8)+255,(unsigned long long)umk3_interpreted_buckets[i]);
            fclose(f);}
    }
}
