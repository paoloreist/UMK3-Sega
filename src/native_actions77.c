/* AUTO-GENERATED static C. See generate_actions77.py and ACTION77_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions77_instructions;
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

static const unsigned pcs[]={0x18414,0x1841a,0x18420,0x18424,0x185fe,0x18604,0x26058,0x2605a,0x26060,0x26066,0x2606c,0x26072,0x26078,0x2607e,0x26084,0x26086,0x2608c,0x26090,0x26092,0x26096,0x2609c};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions77_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x18414:return 2;case 0x18424:return 2;case 0x2605a:return 2;case 0x26060:return 2;case 0x2606c:return 2;default:return 0;}}
int umk3_native_actions77_step(unsigned pc){if(pc<0x18414||pc>0x2609c)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x18414: { next=0x1841a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1841au);
next=target;
slot=0;break;}
case 0x1841a: { next=0x18420;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x60",6))return 0;
uint32_t b=0x60u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1;break;}
case 0x18420: { next=0x18424;
if(memcmp(g_rom+pc,"\x62\x00\x03\x12",4))return 0;
next=((g_cpu.SR&5)==0)?0x18734u:next;
slot=2;break;}
case 0x18424: { next=0x18428;
if(memcmp(g_rom+pc,"\x4e\xba\x03\xe8",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18428u);
next=target;
slot=3;break;}
case 0x185fe: { next=0x18604;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x03",6))return 0;
uint32_t value=0x103u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=4;break;}
case 0x18604: { next=0x18606;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x1860cu:next;
slot=5;break;}
case 0x26058: { next=0x2605a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x2605a: { next=0x26060;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26060u);
next=target;
slot=7;break;}
case 0x26060: { next=0x26066;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xbc",6))return 0;
uint32_t target=0x280bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26066u);
next=target;
slot=8;break;}
case 0x26066: { next=0x2606c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x06",6))return 0;
uint32_t value=0x60006u & 0xffffffffu;
g_cpu.A[3]=value;
slot=9;break;}
case 0x2606c: { next=0x26072;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26072u);
next=target;
slot=10;break;}
case 0x26072: { next=0x26078;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=11;break;}
case 0x26078: { next=0x2607e;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfc\x00\x00",6))return 0;
uint32_t value=0xfffc0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=12;break;}
case 0x2607e: { next=0x26084;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=13;break;}
case 0x26084: { next=0x26086;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=14;break;}
case 0x26086: { next=0x2608c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=15;break;}
case 0x2608c: { next=0x26090;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2609cu;
slot=16;break;}
case 0x26090: { next=0x26092;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=17;break;}
case 0x26092: { next=0x26096;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=18;break;}
case 0x26096: { next=0x2609c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=19;break;}
case 0x2609c: { next=0x260a0;
if(memcmp(g_rom+pc,"\x60\x00\x0b\x6a",4))return 0;
next=(1)?0x26c08u:next;
slot=20;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions77_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions77_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions77_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
