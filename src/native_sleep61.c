/* AUTO-GENERATED static C. See generate_sleep61.py and SLEEP61_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_sleep61_instructions;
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

static const unsigned pcs[]={0x15dd2,0x15dd6,0x15dd8,0x15ddc,0x1b4f2,0x1b4f4,0x1b4f6,0x1b4f8,0x1b4fe,0x1b500,0x1b506,0x1b508,0x1b55a,0x1b560,0x1b566,0x1b56c,0x1b572,0x1b578,0x1b57e,0x1b584};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_sleep61_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b560:return 2;case 0x1b566:return 2;case 0x1b56c:return 2;case 0x1b572:return 2;case 0x1b578:return 2;case 0x1b57e:return 2;default:return 0;}}
int umk3_native_sleep61_step(unsigned pc){if(pc<0x15dd2||pc>0x1b584)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x15dd2: { next=0x15dd6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x15de2u;
slot=0;break;}
case 0x15dd6: { next=0x15dd8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1;break;}
case 0x15dd8: { next=0x15ddc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2;break;}
case 0x15ddc: { next=0x15de2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xa9\xee",6))return 0;
next=0x1a9eeu;
slot=3;break;}
case 0x1b4f2: { next=0x1b4f4;
if(memcmp(g_rom+pc,"\x64\x18",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b50cu:next;
slot=4;break;}
case 0x1b4f4: { next=0x1b4f6;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=5;break;}
case 0x1b4f6: { next=0x1b4f8;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x1b4f8: { next=0x1b4fe;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x00",6))return 0;
uint32_t b=0x0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=7;break;}
case 0x1b4fe: { next=0x1b500;
if(memcmp(g_rom+pc,"\x67\x5a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1b55au:next;
slot=8;break;}
case 0x1b500: { next=0x1b506;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x01",6))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=9;break;}
case 0x1b506: { next=0x1b508;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b50cu:next;
slot=10;break;}
case 0x1b508: { next=0x1b50c;
if(memcmp(g_rom+pc,"\x60\x00\xfe\xf6",4))return 0;
next=(1)?0x1b400u:next;
slot=11;break;}
case 0x1b55a: { next=0x1b560;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=12;break;}
case 0x1b560: { next=0x1b566;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b566u);
next=target;
slot=13;break;}
case 0x1b566: { next=0x1b56c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b56cu);
next=target;
slot=14;break;}
case 0x1b56c: { next=0x1b572;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b572u);
next=target;
slot=15;break;}
case 0x1b572: { next=0x1b578;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b578u);
next=target;
slot=16;break;}
case 0x1b578: { next=0x1b57e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b57eu);
next=target;
slot=17;break;}
case 0x1b57e: { next=0x1b584;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b584u);
next=target;
slot=18;break;}
case 0x1b584: { next=0x1b588;
if(memcmp(g_rom+pc,"\x60\x00\xfc\xb8",4))return 0;
next=(1)?0x1b23eu:next;
slot=19;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_sleep61_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_sleep61_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("sleep61_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
