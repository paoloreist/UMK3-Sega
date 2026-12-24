/* AUTO-GENERATED static C. See generate_actions89.py and ACTION89_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions89_instructions;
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

static const unsigned pcs[]={0x2883e,0x28840,0x28846,0x3138a,0x3138e,0x31390,0x31394,0x31396,0x3139a,0x313a0,0x313a2,0x313a8,0x313ac,0x313ae,0x313b2,0x313b4,0x313b8,0x313be,0x313c8,0x313cc,0x313ce,0x313d4,0x313d6,0x313da,0x313dc,0x313e0,0x313e6,0x313e8,0x313ea,0x313f0,0x313f2,0x313f6,0x313f8,0x313fe,0x31402,0x31404,0x31408,0x3140a,0x3140e,0x31414,0x31416,0x3141c,0x3141e,0x31422,0x31424,0x31428,0x3142e,0x31438,0x3143c,0x3143e,0x31444,0x31446};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions89_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x28840:return 2;case 0x28846:return 2;case 0x3138a:return 2;case 0x313a2:return 2;case 0x313a8:return 2;case 0x313c8:return 2;case 0x313ce:return 2;case 0x313f8:return 2;case 0x313fe:return 2;case 0x31416:return 2;case 0x31438:return 2;case 0x3143e:return 2;default:return 0;}}
int umk3_native_actions89_step(unsigned pc){if(pc<0x2883e||pc>0x31446)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x2883e: { next=0x28840;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=0;break;}
case 0x28840: { next=0x28846;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28846u);
next=target;
slot=1;break;}
case 0x28846: { next=0x2884c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2884cu);
next=target;
slot=2;break;}
case 0x3138a: { next=0x3138e;
if(memcmp(g_rom+pc,"\x61\x00\x07\x6a",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3138eu);
next=target;
slot=3;break;}
case 0x3138e: { next=0x31390;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=4;break;}
case 0x31390: { next=0x31394;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x313a0u;
slot=5;break;}
case 0x31394: { next=0x31396;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=6;break;}
case 0x31396: { next=0x3139a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=7;break;}
case 0x3139a: { next=0x313a0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=8;break;}
case 0x313a0: { next=0x313a2;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=9;break;}
case 0x313a2: { next=0x313a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x313a8u);
next=target;
slot=10;break;}
case 0x313a8: { next=0x313ac;
if(memcmp(g_rom+pc,"\x61\x00\x08\x8c",4))return 0;
uint32_t target=0x31c36u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x313acu);
next=target;
slot=11;break;}
case 0x313ac: { next=0x313ae;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=12;break;}
case 0x313ae: { next=0x313b2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x313beu;
slot=13;break;}
case 0x313b2: { next=0x313b4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=14;break;}
case 0x313b4: { next=0x313b8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=15;break;}
case 0x313b8: { next=0x313be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=16;break;}
case 0x313be: { next=0x313c8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=17;break;}
case 0x313c8: { next=0x313cc;
if(memcmp(g_rom+pc,"\x61\x00\x06\xde",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x313ccu);
next=target;
slot=18;break;}
case 0x313cc: { next=0x313ce;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=19;break;}
case 0x313ce: { next=0x313d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x313d4u);
next=target;
slot=20;break;}
case 0x313d4: { next=0x313d6;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=21;break;}
case 0x313d6: { next=0x313da;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x313e6u;
slot=22;break;}
case 0x313da: { next=0x313dc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=23;break;}
case 0x313dc: { next=0x313e0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=24;break;}
case 0x313e0: { next=0x313e6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=25;break;}
case 0x313e6: { next=0x313e8;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=26;break;}
case 0x313e8: { next=0x313ea;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=27;break;}
case 0x313ea: { next=0x313f0;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=28;break;}
case 0x313f0: { next=0x313f2;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=29;break;}
case 0x313f2: { next=0x313f6;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=30;break;}
case 0x313f6: { next=0x313f8;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=31;break;}
case 0x313f8: { next=0x313fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x313feu);
next=target;
slot=32;break;}
case 0x313fe: { next=0x31402;
if(memcmp(g_rom+pc,"\x61\x00\x06\xf6",4))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31402u);
next=target;
slot=33;break;}
case 0x31402: { next=0x31404;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=34;break;}
case 0x31404: { next=0x31408;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x31414u;
slot=35;break;}
case 0x31408: { next=0x3140a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=36;break;}
case 0x3140a: { next=0x3140e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=37;break;}
case 0x3140e: { next=0x31414;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x1a\xb8",6))return 0;
next=0x31ab8u;
slot=38;break;}
case 0x31414: { next=0x31416;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=39;break;}
case 0x31416: { next=0x3141c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3141cu);
next=target;
slot=40;break;}
case 0x3141c: { next=0x3141e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=41;break;}
case 0x3141e: { next=0x31422;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3142eu;
slot=42;break;}
case 0x31422: { next=0x31424;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=43;break;}
case 0x31424: { next=0x31428;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=44;break;}
case 0x31428: { next=0x3142e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc2\xa4",6))return 0;
next=0x1c2a4u;
slot=45;break;}
case 0x3142e: { next=0x31438;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\x42\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x31742u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=46;break;}
case 0x31438: { next=0x3143c;
if(memcmp(g_rom+pc,"\x61\x00\x06\x6e",4))return 0;
uint32_t target=0x31aa8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3143cu);
next=target;
slot=47;break;}
case 0x3143c: { next=0x3143e;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=48;break;}
case 0x3143e: { next=0x31444;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x31444u);
next=target;
slot=49;break;}
case 0x31444: { next=0x31446;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=50;break;}
case 0x31446: { next=0x3144c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=51;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions89_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions89_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions89_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
