/* AUTO-GENERATED static C. See generate_actions81.py and ACTION81_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions81_instructions;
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

static const unsigned pcs[]={0x332ca,0x332cc,0x332d2,0x332d4,0x332da,0x332e0,0x332e4,0x332e6,0x332ea,0x332f0,0x3334a,0x33350,0x33356,0x3335c,0x3335e,0x33362,0x33364,0x33368,0x3336e,0x33370,0x33376,0x3337c,0x33380,0x33386,0x3338a,0x33390,0x33392,0x33394,0x33396,0x3339c,0x3339e,0x333a2,0x333a4,0x333a8,0x333ae,0x333b0,0x333b4,0x333b6,0x333b8,0x333be,0x333c0};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions81_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x3334a:return 2;case 0x33350:return 2;case 0x33370:return 2;case 0x33380:return 2;case 0x3338a:return 2;default:return 0;}}
int umk3_native_actions81_step(unsigned pc){if(pc<0x332ca||pc>0x333c0)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x332ca: { next=0x332cc;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=0;break;}
case 0x332cc: { next=0x332d2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x34\x8e",6))return 0;
uint32_t value=0x3348eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=1;break;}
case 0x332d2: { next=0x332d4;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=2;break;}
case 0x332d4: { next=0x332da;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=3;break;}
case 0x332da: { next=0x332e0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=4;break;}
case 0x332e0: { next=0x332e4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x332f0u;
slot=5;break;}
case 0x332e4: { next=0x332e6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=6;break;}
case 0x332e6: { next=0x332ea;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=7;break;}
case 0x332ea: { next=0x332f0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x33\x7c",6))return 0;
next=0x3337cu;
slot=8;break;}
case 0x332f0: { next=0x332f2;
if(memcmp(g_rom+pc,"\x60\x58",2))return 0;
next=(1)?0x3334au:next;
slot=9;break;}
case 0x3334a: { next=0x33350;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33350u);
next=target;
slot=10;break;}
case 0x33350: { next=0x33356;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xc6",6))return 0;
uint32_t target=0x280c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33356u);
next=target;
slot=11;break;}
case 0x33356: { next=0x3335c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x34\xce",6))return 0;
uint32_t value=0x334ceu & 0xffffffffu;
g_cpu.A[1]=value;
slot=12;break;}
case 0x3335c: { next=0x3335e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=13;break;}
case 0x3335e: { next=0x33362;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3336eu;
slot=14;break;}
case 0x33362: { next=0x33364;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=15;break;}
case 0x33364: { next=0x33368;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=16;break;}
case 0x33368: { next=0x3336e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=17;break;}
case 0x3336e: { next=0x33370;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=18;break;}
case 0x33370: { next=0x33376;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33376u);
next=target;
slot=19;break;}
case 0x33376: { next=0x3337c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=20;break;}
case 0x3337c: { next=0x33380;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=21;break;}
case 0x33380: { next=0x33386;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xc6",6))return 0;
uint32_t target=0x280c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33386u);
next=target;
slot=22;break;}
case 0x33386: { next=0x3338a;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=23;break;}
case 0x3338a: { next=0x33390;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33390u);
next=target;
slot=24;break;}
case 0x33390: { next=0x33392;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=25;break;}
case 0x33392: { next=0x33394;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=26;break;}
case 0x33394: { next=0x33396;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=27;break;}
case 0x33396: { next=0x3339c;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x70\x00",6))return 0;
uint32_t value=0x7000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=28;break;}
case 0x3339c: { next=0x3339e;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=29;break;}
case 0x3339e: { next=0x333a2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x333aeu;
slot=30;break;}
case 0x333a2: { next=0x333a4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=31;break;}
case 0x333a4: { next=0x333a8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=32;break;}
case 0x333a8: { next=0x333ae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x34\x0c",6))return 0;
next=0x3340cu;
slot=33;break;}
case 0x333ae: { next=0x333b0;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=34;break;}
case 0x333b0: { next=0x333b4;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=35;break;}
case 0x333b4: { next=0x333b6;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=36;break;}
case 0x333b6: { next=0x333b8;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=37;break;}
case 0x333b8: { next=0x333be;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=38;break;}
case 0x333be: { next=0x333c0;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=39;break;}
case 0x333c0: { next=0x333c4;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=40;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions81_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions81_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions81_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
