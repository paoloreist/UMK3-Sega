/* AUTO-GENERATED static C. See generate_callback63.py and CALLBACK63_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_callback63_instructions;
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

static const unsigned pcs[]={0x15b7c,0x15b82,0x15b86,0x15b88,0x15b8c,0x15b90,0x15b94,0x15b9a,0x187ec,0x187f2,0x187f8};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_callback63_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x15b7c:return 2;case 0x15b90:return 2;case 0x15b9a:return 3;case 0x187f2:return 2;case 0x187f8:return 3;default:return 0;}}
int umk3_native_callback63_step(unsigned pc){if(pc<0x15b7c||pc>0x187f8)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x15b7c: { next=0x15b82;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15b82u);
next=target;
slot=0;break;}
case 0x15b82: { next=0x15b86;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x90",4))return 0;
uint32_t b=0x90u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1;break;}
case 0x15b86: { next=0x15b88;
if(memcmp(g_rom+pc,"\x62\x12",2))return 0;
next=((g_cpu.SR&5)==0)?0x15b9au:next;
slot=2;break;}
case 0x15b88: { next=0x15b8c;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=3;break;}
case 0x15b8c: { next=0x15b90;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=4;break;}
case 0x15b90: { next=0x15b94;
if(memcmp(g_rom+pc,"\x61\x00\x2d\xc2",4))return 0;
uint32_t target=0x18954u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15b94u);
next=target;
slot=5;break;}
case 0x15b94: { next=0x15b9a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe9\x56",6))return 0;
next=0x1e956u;
slot=6;break;}
case 0x15b9a: { next=0x15b9c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=7;break;}
case 0x187ec: { next=0x187f2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x5c",6))return 0;
uint32_t value=0xfff55cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=8;break;}
case 0x187f2: { next=0x187f8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x187f8u);
next=target;
slot=9;break;}
case 0x187f8: { next=0x187fa;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=10;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_callback63_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_callback63_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("callback63_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
