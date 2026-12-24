/* AUTO-GENERATED static C. See generate_late65.py and LATE65_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_late65_instructions;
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

static const unsigned pcs[]={0x15696,0x1569a,0x1569e,0x156a0,0x156a4,0x156a8,0x156ac,0x156b0,0x156b4,0x156b6,0x156b8,0x156ba,0x156be,0x156c0,0x156c4,0x156ca,0x156d0,0x156d4,0x156d6,0x156da,0x156e0,0x15b52,0x15b56,0x15b5a,0x15b5e,0x1ea66,0x1ea6c,0x1ea72,0x1ea74,0x1ea7a,0x1ea80,0x1ea86,0x1ea88,0x1ea8a,0x1ea8c,0x1ea90,0x1ea96,0x1ea98,0x1ea9c,0x1ea9e,0x1eaa2,0x1eaa8,0x1eaaa,0x1eab0,0x1eab2,0x1eab6,0x1eab8,0x1eabc,0x1eac2,0x1eac8,0x1eaca,0x1eace,0x1ead0,0x1ead2,0x1ead8,0x1eadc,0x1eae0,0x1eae2,0x1eae6,0x1eaec,0x1eaf2,0x1eaf6,0x1eafc,0x1eb02,0x1eb06,0x1eb0c,0x1eb12,0x27138,0x27140,0x27142,0x27146,0x2714a,0x27150,0x27152,0x27158,0x2715c,0x2715e,0x27162,0x27168,0x2716c,0x2716e,0x27174,0x27178,0x2717c,0x2717e,0x27184,0x2718a,0x2718e,0x27196,0x2719a,0x271a0,0x271aa,0x271b0,0x271ba,0x271bc,0x271c2,0x271c8,0x271ce,0x271d4,0x271d6,0x271dc,0x271de,0x271e0,0x271e6,0x271ea,0x271ec,0x271ee,0x271f0,0x271f6,0x271f8,0x271fa,0x271fc,0x27202,0x27208,0x2720e,0x27214,0x2721c,0x2721e,0x27226,0x27296,0x2729a,0x272a0,0x272a2,0x272a4,0x272aa,0x272ac,0x272b2,0x272b4,0x272ba,0x272bc,0x272c0,0x272c2,0x272c6,0x272ca,0x272cc,0x272d0,0x272d4,0x272d8,0x272da,0x272e0,0x272e2,0x272e6,0x272ea,0x272ee,0x272f0,0x272f4,0x272f8,0x272fc,0x27302,0x27304};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_late65_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x15696:return 2;case 0x156ac:return 2;case 0x156b0:return 2;case 0x156b8:return 3;case 0x15b52:return 2;case 0x15b5e:return 3;case 0x1ea66:return 2;case 0x1ea6c:return 2;case 0x1ea74:return 2;case 0x1eaaa:return 2;case 0x1eb0c:return 2;case 0x1eb12:return 3;case 0x2716c:return 3;case 0x27184:return 2;case 0x271ba:return 3;case 0x271c2:return 2;case 0x27226:return 3;case 0x2729a:return 2;case 0x272a4:return 2;case 0x272b4:return 2;case 0x272fc:return 2;case 0x27304:return 3;default:return 0;}}
int umk3_native_late65_step(unsigned pc){if(pc<0x15696||pc>0x27304)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x15696: { next=0x1569a;
if(memcmp(g_rom+pc,"\x61\x00\x32\xd4",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1569au);
next=target;
slot=0;break;}
case 0x1569a: { next=0x1569e;
if(memcmp(g_rom+pc,"\x0c\x43\x00\xa0",4))return 0;
uint32_t b=0xa0u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1;break;}
case 0x1569e: { next=0x156a0;
if(memcmp(g_rom+pc,"\x62\x18",2))return 0;
next=((g_cpu.SR&5)==0)?0x156b8u:next;
slot=2;break;}
case 0x156a0: { next=0x156a4;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=3;break;}
case 0x156a4: { next=0x156a8;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=4;break;}
case 0x156a8: { next=0x156ac;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=5;break;}
case 0x156ac: { next=0x156b0;
if(memcmp(g_rom+pc,"\x61\x00\x32\xa6",4))return 0;
uint32_t target=0x18954u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x156b0u);
next=target;
slot=6;break;}
case 0x156b0: { next=0x156b4;
if(memcmp(g_rom+pc,"\x61\x00\x0b\xd0",4))return 0;
uint32_t target=0x16282u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x156b4u);
next=target;
slot=7;break;}
case 0x156b4: { next=0x156b6;
if(memcmp(g_rom+pc,"\x65\x04",2))return 0;
next=((g_cpu.SR&1)!=0)?0x156bau:next;
slot=8;break;}
case 0x156b6: { next=0x156b8;
if(memcmp(g_rom+pc,"\x60\x18",2))return 0;
next=(1)?0x156d0u:next;
slot=9;break;}
case 0x156b8: { next=0x156ba;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=10;break;}
case 0x156ba: { next=0x156be;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x156cau;
slot=11;break;}
case 0x156be: { next=0x156c0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=12;break;}
case 0x156c0: { next=0x156c4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=13;break;}
case 0x156c4: { next=0x156ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xea\x66",6))return 0;
next=0x1ea66u;
slot=14;break;}
case 0x156ca: { next=0x156d0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=15;break;}
case 0x156d0: { next=0x156d4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x156e0u;
slot=16;break;}
case 0x156d4: { next=0x156d6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=17;break;}
case 0x156d6: { next=0x156da;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=18;break;}
case 0x156da: { next=0x156e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe9\xdc",6))return 0;
next=0x1e9dcu;
slot=19;break;}
case 0x156e0: { next=0x156e6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=20;break;}
case 0x15b52: { next=0x15b56;
if(memcmp(g_rom+pc,"\x61\x00\x2e\x18",4))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x15b56u);
next=target;
slot=21;break;}
case 0x15b56: { next=0x15b5a;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x70",4))return 0;
uint32_t b=0x70u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=22;break;}
case 0x15b5a: { next=0x15b5e;
if(memcmp(g_rom+pc,"\x65\x00\xff\xae",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15b0au:next;
slot=23;break;}
case 0x15b5e: { next=0x15b60;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=24;break;}
case 0x1ea66: { next=0x1ea6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ea6cu);
next=target;
slot=25;break;}
case 0x1ea6c: { next=0x1ea72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ea72u);
next=target;
slot=26;break;}
case 0x1ea72: { next=0x1ea74;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=27;break;}
case 0x1ea74: { next=0x1ea7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ea7au);
next=target;
slot=28;break;}
case 0x1ea7a: { next=0x1ea80;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x0c\x00\x6a",6))return 0;
uint32_t value=0xcu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=29;break;}
case 0x1ea80: { next=0x1ea86;
if(memcmp(g_rom+pc,"\x3b\x7c\x02\x01\x00\x3e",6))return 0;
uint32_t value=0x201u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=30;break;}
case 0x1ea86: { next=0x1ea88;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=31;break;}
case 0x1ea88: { next=0x1ea8a;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=32;break;}
case 0x1ea8a: { next=0x1ea8c;
if(memcmp(g_rom+pc,"\x74\x03",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[2],4);
slot=33;break;}
case 0x1ea8c: { next=0x1ea90;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x18",4))return 0;
uint32_t value=0x18u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=34;break;}
case 0x1ea90: { next=0x1ea96;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=35;break;}
case 0x1ea96: { next=0x1ea98;
if(memcmp(g_rom+pc,"\x78\x04",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[4],4);
slot=36;break;}
case 0x1ea98: { next=0x1ea9c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1eaa8u;
slot=37;break;}
case 0x1ea9c: { next=0x1ea9e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=38;break;}
case 0x1ea9e: { next=0x1eaa2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=39;break;}
case 0x1eaa2: { next=0x1eaa8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xec\x3a",6))return 0;
next=0x1ec3au;
slot=40;break;}
case 0x1eaa8: { next=0x1eaaa;
if(memcmp(g_rom+pc,"\x64\x42",2))return 0;
next=((g_cpu.SR&1)==0)?0x1eaecu:next;
slot=41;break;}
case 0x1eaaa: { next=0x1eab0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xea\xfc",6))return 0;
uint32_t target=0x1eafcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eab0u);
next=target;
slot=42;break;}
case 0x1eab0: { next=0x1eab2;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=43;break;}
case 0x1eab2: { next=0x1eab6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1eac2u;
slot=44;break;}
case 0x1eab6: { next=0x1eab8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=45;break;}
case 0x1eab8: { next=0x1eabc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=46;break;}
case 0x1eabc: { next=0x1eac2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xeb\x20",6))return 0;
next=0x1eb20u;
slot=47;break;}
case 0x1eac2: { next=0x1eac8;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x0c\x00\x3e",6))return 0;
uint32_t value=0x60cu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=48;break;}
case 0x1eac8: { next=0x1eaca;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=49;break;}
case 0x1eaca: { next=0x1eace;
if(memcmp(g_rom+pc,"\x2b\x41\x00\x52",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=50;break;}
case 0x1eace: { next=0x1ead0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=51;break;}
case 0x1ead0: { next=0x1ead2;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=52;break;}
case 0x1ead2: { next=0x1ead8;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\xc0\x00",6))return 0;
uint32_t value=0xc000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=53;break;}
case 0x1ead8: { next=0x1eadc;
if(memcmp(g_rom+pc,"\x21\x43\x00\x04",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=54;break;}
case 0x1eadc: { next=0x1eae0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1eaecu;
slot=55;break;}
case 0x1eae0: { next=0x1eae2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=56;break;}
case 0x1eae2: { next=0x1eae6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=57;break;}
case 0x1eae6: { next=0x1eaec;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x8e",6))return 0;
next=0x1ed8eu;
slot=58;break;}
case 0x1eaec: { next=0x1eaf2;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x0c",6))return 0;
uint32_t value=0x60cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=59;break;}
case 0x1eaf2: { next=0x1eaf6;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=60;break;}
case 0x1eaf6: { next=0x1eafc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf1\xee",6))return 0;
next=0x1f1eeu;
slot=61;break;}
case 0x1eafc: { next=0x1eb02;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=62;break;}
case 0x1eb02: { next=0x1eb06;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eb12u:next;
slot=63;break;}
case 0x1eb06: { next=0x1eb0c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\xeb\x14",6))return 0;
uint32_t value=0x1eb14u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=64;break;}
case 0x1eb0c: { next=0x1eb12;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb12u);
next=target;
slot=65;break;}
case 0x1eb12: { next=0x1eb14;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=66;break;}
case 0x27138: { next=0x27140;
if(memcmp(g_rom+pc,"\x0c\x79\x02\x40\x00\xff\x01\x36",8))return 0;
uint32_t b=0x240u & 0xffffu;
uint32_t a=m68k_read16(0xff0136u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=67;break;}
case 0x27140: { next=0x27142;
if(memcmp(g_rom+pc,"\x62\x2c",2))return 0;
next=((g_cpu.SR&5)==0)?0x2716eu:next;
slot=68;break;}
case 0x27142: { next=0x27146;
if(memcmp(g_rom+pc,"\x26\x68\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.A[3]=value;
slot=69;break;}
case 0x27146: { next=0x2714a;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=70;break;}
case 0x2714a: { next=0x27150;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x08\x00\x00",6))return 0;
uint32_t b=0x80000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=71;break;}
case 0x27150: { next=0x27152;
if(memcmp(g_rom+pc,"\x6e\x48",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x2719au:next;
slot=72;break;}
case 0x27152: { next=0x27158;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x0e\x00\x00",6))return 0;
uint32_t b=0xe0000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=73;break;}
case 0x27158: { next=0x2715c;
if(memcmp(g_rom+pc,"\x6d\x00\x00\x12",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2716cu:next;
slot=74;break;}
case 0x2715c: { next=0x2715e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=75;break;}
case 0x2715e: { next=0x27162;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=76;break;}
case 0x27162: { next=0x27168;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0e\x00\x00",6))return 0;
uint32_t value=0xe0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=77;break;}
case 0x27168: { next=0x2716c;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=78;break;}
case 0x2716c: { next=0x2716e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=79;break;}
case 0x2716e: { next=0x27174;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xa0\x35",6))return 0;
uint32_t value=m68k_read8(0xffa035u);
render_nz(value,1);
slot=80;break;}
case 0x27174: { next=0x27178;
if(memcmp(g_rom+pc,"\x66\x00\xff\xcc",4))return 0;
next=((g_cpu.SR&4)==0)?0x27142u:next;
slot=81;break;}
case 0x27178: { next=0x2717c;
if(memcmp(g_rom+pc,"\x48\xe7\xff\xfc",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[4]);
base-=4;
m68k_write32(base,g_cpu.A[3]);
base-=4;
m68k_write32(base,g_cpu.A[2]);
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
base-=4;
m68k_write32(base,g_cpu.D[7]);
base-=4;
m68k_write32(base,g_cpu.D[6]);
base-=4;
m68k_write32(base,g_cpu.D[5]);
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=82;break;}
case 0x2717c: { next=0x2717e;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=83;break;}
case 0x2717e: { next=0x27184;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x02\x72\x28",6))return 0;
g_cpu.A[1]=0x27228u;
slot=84;break;}
case 0x27184: { next=0x2718a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x72\x96",6))return 0;
uint32_t target=0x27296u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2718au);
next=target;
slot=85;break;}
case 0x2718a: { next=0x2718e;
if(memcmp(g_rom+pc,"\x4c\xdf\x3f\xff",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.D[4]=m68k_read32(base);
base+=4;
g_cpu.D[5]=m68k_read32(base);
base+=4;
g_cpu.D[6]=m68k_read32(base);
base+=4;
g_cpu.D[7]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[4]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=86;break;}
case 0x2718e: { next=0x27196;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x35",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa035u,(uint8_t)(value));
render_nz(value,1);
slot=87;break;}
case 0x27196: { next=0x2719a;
if(memcmp(g_rom+pc,"\x60\x00\xff\xaa",4))return 0;
next=(1)?0x27142u:next;
slot=88;break;}
case 0x2719a: { next=0x271a0;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xa0\x20",6))return 0;
m68k_write8(0xffa020u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=89;break;}
case 0x271a0: { next=0x271aa;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x0e\x00\x00\x00\xff\x01\x3e",10))return 0;
uint32_t value=0xe0000u & 0xffffffffu;
m68k_write32(0xff013eu,(uint32_t)(value));
render_nz(value,4);
slot=90;break;}
case 0x271aa: { next=0x271b0;
if(memcmp(g_rom+pc,"\x23\xc8\x00\xff\x9f\x28",6))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32(0xff9f28u,(uint32_t)(value));
render_nz(value,4);
slot=91;break;}
case 0x271b0: { next=0x271ba;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x71\xbc\x00\xff\x9f\x34",10))return 0;
uint32_t value=0x271bcu & 0xffffffffu;
m68k_write32(0xff9f34u,(uint32_t)(value));
render_nz(value,4);
slot=92;break;}
case 0x271ba: { next=0x271bc;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=93;break;}
case 0x271bc: { next=0x271c2;
if(memcmp(g_rom+pc,"\x20\x79\x00\xff\x9f\x28",6))return 0;
uint32_t value=m68k_read32(0xff9f28u);
g_cpu.A[0]=value;
slot=94;break;}
case 0x271c2: { next=0x271c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x18\xa0",6))return 0;
uint32_t target=0x118a0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x271c8u);
next=target;
slot=95;break;}
case 0x271c8: { next=0x271ce;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\x01\x32",6))return 0;
uint32_t value=m68k_read32(0xff0132u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=96;break;}
case 0x271ce: { next=0x271d4;
if(memcmp(g_rom+pc,"\xd0\xb9\x00\xff\x01\x3a",6))return 0;
uint32_t b=m68k_read32(0xff013au);
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=97;break;}
case 0x271d4: { next=0x271d6;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=98;break;}
case 0x271d6: { next=0x271dc;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xf6",6))return 0;
uint32_t value=m68k_read16(0xff01f6u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=99;break;}
case 0x271dc: { next=0x271de;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=100;break;}
case 0x271de: { next=0x271e0;
if(memcmp(g_rom+pc,"\x6f\x18",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x271f8u:next;
slot=101;break;}
case 0x271e0: { next=0x271e6;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xf8",6))return 0;
uint32_t value=m68k_read16(0xff01f8u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=102;break;}
case 0x271e6: { next=0x271ea;
if(memcmp(g_rom+pc,"\x04\x41\x00\xfa",4))return 0;
uint32_t b=0xfau & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=103;break;}
case 0x271ea: { next=0x271ec;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=104;break;}
case 0x271ec: { next=0x271ee;
if(memcmp(g_rom+pc,"\x6c\x0a",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x271f8u:next;
slot=105;break;}
case 0x271ee: { next=0x271f0;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=106;break;}
case 0x271f0: { next=0x271f6;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\x01\x32",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xff0132u,(uint32_t)(value));
render_nz(value,4);
slot=107;break;}
case 0x271f6: { next=0x271f8;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x27202u:next;
slot=108;break;}
case 0x271f8: { next=0x271fa;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=109;break;}
case 0x271fa: { next=0x271fc;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=110;break;}
case 0x271fc: { next=0x27202;
if(memcmp(g_rom+pc,"\x23\xc1\x00\xff\x01\x32",6))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32(0xff0132u,(uint32_t)(value));
render_nz(value,4);
slot=111;break;}
case 0x27202: { next=0x27208;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\x01\x36",6))return 0;
uint32_t value=m68k_read32(0xff0136u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=112;break;}
case 0x27208: { next=0x2720e;
if(memcmp(g_rom+pc,"\xd0\xb9\x00\xff\x01\x3e",6))return 0;
uint32_t b=m68k_read32(0xff013eu);
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=113;break;}
case 0x2720e: { next=0x27214;
if(memcmp(g_rom+pc,"\x23\xc0\x00\xff\x01\x36",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32(0xff0136u,(uint32_t)(value));
render_nz(value,4);
slot=114;break;}
case 0x27214: { next=0x2721c;
if(memcmp(g_rom+pc,"\x0c\x79\x03\x26\x00\xff\x01\x36",8))return 0;
uint32_t b=0x326u & 0xffffu;
uint32_t a=m68k_read16(0xff0136u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=115;break;}
case 0x2721c: { next=0x2721e;
if(memcmp(g_rom+pc,"\x6d\x08",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x27226u:next;
slot=116;break;}
case 0x2721e: { next=0x27226;
if(memcmp(g_rom+pc,"\x33\xfc\x03\x26\x00\xff\x01\x36",8))return 0;
uint32_t value=0x326u & 0xffffu;
m68k_write16(0xff0136u,(uint16_t)(value));
render_nz(value,2);
slot=117;break;}
case 0x27226: { next=0x27228;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=118;break;}
case 0x27296: { next=0x2729a;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=119;break;}
case 0x2729a: { next=0x272a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xee",6))return 0;
uint32_t target=0x4eceeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x272a0u);
next=target;
slot=120;break;}
case 0x272a0: { next=0x272a2;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=121;break;}
case 0x272a2: { next=0x272a4;
if(memcmp(g_rom+pc,"\x72\x09",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[1],4);
slot=122;break;}
case 0x272a4: { next=0x272aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x272aau);
next=target;
slot=123;break;}
case 0x272aa: { next=0x272ac;
if(memcmp(g_rom+pc,"\x22\x19",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
g_cpu.D[1]=value;
render_nz(value,4);
slot=124;break;}
case 0x272ac: { next=0x272b2;
if(memcmp(g_rom+pc,"\x0c\x81\xff\xff\xff\xff",6))return 0;
uint32_t b=0xffffffffu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=125;break;}
case 0x272b2: { next=0x272b4;
if(memcmp(g_rom+pc,"\x67\x50",2))return 0;
next=((g_cpu.SR&4)!=0)?0x27304u:next;
slot=126;break;}
case 0x272b4: { next=0x272ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x44\xca",6))return 0;
uint32_t target=0x344cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x272bau);
next=target;
slot=127;break;}
case 0x272ba: { next=0x272bc;
if(memcmp(g_rom+pc,"\x20\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[0]=value;
slot=128;break;}
case 0x272bc: { next=0x272c0;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=129;break;}
case 0x272c0: { next=0x272c2;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=130;break;}
case 0x272c2: { next=0x272c6;
if(memcmp(g_rom+pc,"\x30\x2b\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=131;break;}
case 0x272c6: { next=0x272ca;
if(memcmp(g_rom+pc,"\x08\x00\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=132;break;}
case 0x272ca: { next=0x272cc;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x272d0u:next;
slot=133;break;}
case 0x272cc: { next=0x272d0;
if(memcmp(g_rom+pc,"\x06\x41\x02\x90",4))return 0;
uint32_t b=0x290u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=134;break;}
case 0x272d0: { next=0x272d4;
if(memcmp(g_rom+pc,"\x31\x41\x00\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=135;break;}
case 0x272d4: { next=0x272d8;
if(memcmp(g_rom+pc,"\x31\x59\x00\x18",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=136;break;}
case 0x272d8: { next=0x272da;
if(memcmp(g_rom+pc,"\x30\x19",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=137;break;}
case 0x272da: { next=0x272e0;
if(memcmp(g_rom+pc,"\xb7\xf9\x00\xff\xf2\x18",6))return 0;
uint32_t raw=m68k_read32(0xfff218u);
uint32_t b=raw;
uint32_t a=g_cpu.A[3];
render_arith(a,b,a-b,4,0,1);
slot=138;break;}
case 0x272e0: { next=0x272e2;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x272e6u:next;
slot=139;break;}
case 0x272e2: { next=0x272e6;
if(memcmp(g_rom+pc,"\x30\x3c\x00\xa0",4))return 0;
uint32_t value=0xa0u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=140;break;}
case 0x272e6: { next=0x272ea;
if(memcmp(g_rom+pc,"\x31\x40\x00\x22",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=141;break;}
case 0x272ea: { next=0x272ee;
if(memcmp(g_rom+pc,"\x31\x59\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=142;break;}
case 0x272ee: { next=0x272f0;
if(memcmp(g_rom+pc,"\x30\x19",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=143;break;}
case 0x272f0: { next=0x272f4;
if(memcmp(g_rom+pc,"\x11\x40\x00\x48",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=144;break;}
case 0x272f4: { next=0x272f8;
if(memcmp(g_rom+pc,"\x21\x59\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (54)),(uint32_t)(value));
render_nz(value,4);
slot=145;break;}
case 0x272f8: { next=0x272fc;
if(memcmp(g_rom+pc,"\x21\x59\x00\x40",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=146;break;}
case 0x272fc: { next=0x27302;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27302u);
next=target;
slot=147;break;}
case 0x27302: { next=0x27304;
if(memcmp(g_rom+pc,"\x60\xa6",2))return 0;
next=(1)?0x272aau:next;
slot=148;break;}
case 0x27304: { next=0x27306;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=149;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_late65_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_late65_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("late65_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
