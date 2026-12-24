/* AUTO-GENERATED static C. See generate_task59.py and TASK59_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_task59_instructions;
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

static const unsigned pcs[]={0x18a3a,0x18a40,0x18a46,0x18a48,0x18a4c,0x18a4e,0x18a52,0x556c8,0x556ce,0x556d0,0x556d6,0x556d8,0x556de,0x556e4,0x556e6,0x556e8,0x556ee,0x556f0,0x556f6,0x556fc,0x556fe,0x55702,0x55704,0x5570a,0x5570e,0x55714,0x5571a,0x55722,0x55728,0x5572e,0x55734,0x55738,0x5573e,0x55742,0x55748,0x5574c,0x55750,0x55756,0x55758,0x5575e,0x55764,0x55766,0x5576c,0x5576e,0x55774,0x5577a,0x5577c,0x55782,0x55788,0x5578a,0x5578c,0x55792,0x5579a};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_task59_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x18a40:return 2;case 0x556de:return 2;case 0x556e8:return 2;case 0x556f0:return 2;case 0x556f6:return 2;case 0x5570e:return 2;case 0x55750:return 2;case 0x55758:return 2;case 0x55774:return 2;case 0x5577c:return 2;case 0x5578c:return 2;default:return 0;}}
int umk3_native_task59_step(unsigned pc){if(pc<0x18a3a||pc>0x5579a)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x18a3a: { next=0x18a40;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x25",6))return 0;
uint32_t value=0x25u & 0xffffffffu;
g_cpu.A[1]=value;
slot=0;break;}
case 0x18a40: { next=0x18a46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18a46u);
next=target;
slot=1;break;}
case 0x18a46: { next=0x18a48;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=2;break;}
case 0x18a48: { next=0x18a4c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18a58u;
slot=3;break;}
case 0x18a4c: { next=0x18a4e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=4;break;}
case 0x18a4e: { next=0x18a52;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=5;break;}
case 0x18a52: { next=0x18a58;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=6;break;}
case 0x556c8: { next=0x556ce;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\xf8",6))return 0;
uint32_t value=m68k_read8(0xff02f8u);
render_nz(value,1);
slot=7;break;}
case 0x556ce: { next=0x556d0;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x556d8u:next;
slot=8;break;}
case 0x556d0: { next=0x556d6;
if(memcmp(g_rom+pc,"\xb1\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=9;break;}
case 0x556d6: { next=0x556d8;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x556e4u:next;
slot=10;break;}
case 0x556d8: { next=0x556de;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x8c",6))return 0;
uint32_t value=0x8cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=11;break;}
case 0x556de: { next=0x556e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x556e4u);
next=target;
slot=12;break;}
case 0x556e4: { next=0x556e6;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=13;break;}
case 0x556e6: { next=0x556e8;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=14;break;}
case 0x556e8: { next=0x556ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x556eeu);
next=target;
slot=15;break;}
case 0x556ee: { next=0x556f0;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=16;break;}
case 0x556f0: { next=0x556f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x556f6u);
next=target;
slot=17;break;}
case 0x556f6: { next=0x556fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x556fcu);
next=target;
slot=18;break;}
case 0x556fc: { next=0x556fe;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=19;break;}
case 0x556fe: { next=0x55702;
if(memcmp(g_rom+pc,"\x3a\x28\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=20;break;}
case 0x55702: { next=0x55704;
if(memcmp(g_rom+pc,"\xe5\x85",2))return 0;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[5]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=21;break;}
case 0x55704: { next=0x5570a;
if(memcmp(g_rom+pc,"\x06\x85\x00\x05\x57\xa0",6))return 0;
uint32_t b=0x557a0u & 0xffffffffu;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[5]=value;
slot=22;break;}
case 0x5570a: { next=0x5570e;
if(memcmp(g_rom+pc,"\x2a\x36\x58\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=23;break;}
case 0x5570e: { next=0x55714;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55714u);
next=target;
slot=24;break;}
case 0x55714: { next=0x5571a;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x10\x00\x10",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=25;break;}
case 0x5571a: { next=0x55722;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=26;break;}
case 0x55722: { next=0x55728;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x20\x00\x48",6))return 0;
uint32_t value=0x20u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=27;break;}
case 0x55728: { next=0x5572e;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=28;break;}
case 0x5572e: { next=0x55734;
if(memcmp(g_rom+pc,"\x4d\xf9\x00\x05\x58\x08",6))return 0;
g_cpu.A[6]=0x55808u;
slot=29;break;}
case 0x55734: { next=0x55738;
if(memcmp(g_rom+pc,"\x3a\x2a\x00\x3e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (62)));
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=30;break;}
case 0x55738: { next=0x5573e;
if(memcmp(g_rom+pc,"\x11\x76\x50\x00\x00\x46",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + (int32_t)(int16_t)g_cpu.D[5] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=31;break;}
case 0x5573e: { next=0x55742;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=32;break;}
case 0x55742: { next=0x55748;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=33;break;}
case 0x55748: { next=0x5574c;
if(memcmp(g_rom+pc,"\x04\x40\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=34;break;}
case 0x5574c: { next=0x55750;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=35;break;}
case 0x55750: { next=0x55756;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55756u);
next=target;
slot=36;break;}
case 0x55756: { next=0x55758;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=37;break;}
case 0x55758: { next=0x5575e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5575eu);
next=target;
slot=38;break;}
case 0x5575e: { next=0x55764;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\xf8",6))return 0;
uint32_t value=m68k_read8(0xff02f8u);
render_nz(value,1);
slot=39;break;}
case 0x55764: { next=0x55766;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x5576eu:next;
slot=40;break;}
case 0x55766: { next=0x5576c;
if(memcmp(g_rom+pc,"\xb1\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=41;break;}
case 0x5576c: { next=0x5576e;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x5577au:next;
slot=42;break;}
case 0x5576e: { next=0x55774;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x8d",6))return 0;
uint32_t value=0x8du & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=43;break;}
case 0x55774: { next=0x5577a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5577au);
next=target;
slot=44;break;}
case 0x5577a: { next=0x5577c;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=45;break;}
case 0x5577c: { next=0x55782;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55782u);
next=target;
slot=46;break;}
case 0x55782: { next=0x55788;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\xf8",6))return 0;
uint32_t value=m68k_read8(0xff02f8u);
render_nz(value,1);
slot=47;break;}
case 0x55788: { next=0x5578a;
if(memcmp(g_rom+pc,"\x67\x10",2))return 0;
next=((g_cpu.SR&4)!=0)?0x5579au:next;
slot=48;break;}
case 0x5578a: { next=0x5578c;
if(memcmp(g_rom+pc,"\x70\x3c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3c;
render_nz(g_cpu.D[0],4);
slot=49;break;}
case 0x5578c: { next=0x55792;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55792u);
next=target;
slot=50;break;}
case 0x55792: { next=0x5579a;
if(memcmp(g_rom+pc,"\x33\xfc\xff\xff\x00\xff\xf4\xfe",8))return 0;
uint32_t value=0xffffu & 0xffffu;
m68k_write16(0xfff4feu,(uint16_t)(value));
render_nz(value,2);
slot=51;break;}
case 0x5579a: { next=0x557a0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=52;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_task59_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_task59_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("task59_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
