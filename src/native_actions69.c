/* AUTO-GENERATED static C. See generate_actions69.py and ACTION69_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions69_instructions;
static void render_nz(uint32_t value,unsigned n){
 uint32_t mask=n==1?255u:n==2?65535u:0xffffffffu;value&=mask;
 g_cpu.SR&=(uint16_t)~15u;
 if(!value)g_cpu.SR|=4;
 if(value&(n==1?128u:n==2?32768u:0x80000000u))g_cpu.SR|=8;
}
static void render_arith(uint32_t a,uint32_t b,uint32_t value,unsigned n,int add,int cmp){
 uint32_t mask=n==1?255u:n==2?65535u:0xffffffffu,sign=n==1?128u:n==2?32768u:0x80000000u;
 uint32_t r=value&mask;uint16_t x=g_cpu.SR&16;
 int carry=add?((uint64_t)a+b>mask):(b>a);
 int overflow=add?((~(a^b)&(a^r)&sign)!=0):(((a^b)&(a^r)&sign)!=0);
 g_cpu.SR&=(uint16_t)~31u;
 if(!r)g_cpu.SR|=4;if(r&sign)g_cpu.SR|=8;if(overflow)g_cpu.SR|=2;
 if(carry)g_cpu.SR|=1;
 if(cmp)g_cpu.SR|=x;else if(carry)g_cpu.SR|=16;
}

static const unsigned pcs[]={0x1b940,0x1b94a,0x1b958,0x1b962,0x1b968,0x1b96a,0x1b974,0x22c60,0x22c64,0x22c66,0x22c6c,0x22c72,0x22c76,0x22c7a,0x22c80,0x22c84,0x22c8a,0x22c90,0x22c94,0x22c96,0x22c9a,0x22ca0,0x22ca6};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions69_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b962:return 2;case 0x22c64:return 3;case 0x22c6c:return 2;case 0x22c8a:return 2;case 0x22c94:return 3;default:return 0;}}
int umk3_native_actions69_step(unsigned pc){if(pc<0x1b940||pc>0x22ca6)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1b940: { next=0x1b94a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x01\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=0;break;}
case 0x1b94a: { next=0x1b94c;
if(memcmp(g_rom+pc,"\x60\x46",2))return 0;
next=(1)?0x1b992u:next;
slot=1;break;}
case 0x1b958: { next=0x1b962;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x8u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=2;break;}
case 0x1b962: { next=0x1b968;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x70",6))return 0;
uint32_t target=0x29170u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b968u);
next=target;
slot=3;break;}
case 0x1b968: { next=0x1b96a;
if(memcmp(g_rom+pc,"\x65\x28",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1b992u:next;
slot=4;break;}
case 0x1b96a: { next=0x1b974;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x04\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=5;break;}
case 0x1b974: { next=0x1b976;
if(memcmp(g_rom+pc,"\x60\x1c",2))return 0;
next=(1)?0x1b992u:next;
slot=6;break;}
case 0x22c60: { next=0x22c64;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=7;break;}
case 0x22c64: { next=0x22c66;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=8;break;}
case 0x22c66: { next=0x22c6c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x8b\x18",6))return 0;
uint32_t value=0x28b18u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=9;break;}
case 0x22c6c: { next=0x22c72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22c72u);
next=target;
slot=10;break;}
case 0x22c72: { next=0x22c76;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x22c90u:next;
slot=11;break;}
case 0x22c76: { next=0x22c7a;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=12;break;}
case 0x22c7a: { next=0x22c80;
if(memcmp(g_rom+pc,"\x0c\x36\x00\x03\x08\x72",6))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (114)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=13;break;}
case 0x22c80: { next=0x22c84;
if(memcmp(g_rom+pc,"\x65\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x22c90u:next;
slot=14;break;}
case 0x22c84: { next=0x22c8a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x8b\x18",6))return 0;
uint32_t value=0x28b18u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=15;break;}
case 0x22c8a: { next=0x22c90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22c90u);
next=target;
slot=16;break;}
case 0x22c90: { next=0x22c94;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=17;break;}
case 0x22c94: { next=0x22c96;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=18;break;}
case 0x22c96: { next=0x22c9a;
if(memcmp(g_rom+pc,"\x2b\x4d\x00\x52",4))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=19;break;}
case 0x22c9a: { next=0x22ca0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=20;break;}
case 0x22ca0: { next=0x22ca6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x02\x0d\x50",6))return 0;
uint32_t value=0x20d50u & 0xffffffffu;
g_cpu.A[3]=value;
slot=21;break;}
case 0x22ca6: { next=0x22cac;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xee\xfe",6))return 0;
next=0x1eefeu;
slot=22;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions69_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions69_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions69_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
