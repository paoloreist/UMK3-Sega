/* AUTO-GENERATED static C. See generate_actions79.py and ACTION79_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions79_instructions;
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

static const unsigned pcs[]={0x185c4,0x185ca,0x185ce,0x185d2,0x185d8,0x185dc,0x185e2,0x1aa68,0x1aa6c,0x1aa70,0x1aa72,0x1aa76,0x1aa7c,0x23a86,0x23a8c,0x23a90,0x23a92,0x23a96,0x23a9c,0x23aa2,0x23aa6,0x23aa8,0x23aac,0x23ab2,0x23ab6,0x23ab8,0x23abc,0x23ac2,0x23ac8,0x23ace,0x23ad2,0x23ad4,0x23ad8,0x23ade,0x23ae2,0x23ae4,0x23ae8,0x23aee,0x23af4,0x23afa,0x23afe,0x23b00,0x23b04,0x23b0a,0x23b0e,0x23b10,0x23b14,0x23b1a,0x23b20,0x23b26,0x23b2a,0x23b2c,0x23b30,0x23b36,0x23b3a,0x23b3c,0x23b40,0x23b46,0x23b4c,0x23b52,0x23b54,0x23b5a,0x23b60,0x23b62,0x23b68,0x23b6e,0x23b74,0x23b76,0x23b7c,0x23b82,0x23b88,0x23b8e,0x23b94,0x23b96,0x23b9c,0x23ba2,0x23ba4,0x23baa,0x23bb0,0x23bb2,0x23bb8,0x23bbe,0x2a8dc,0x2a8e2,0x2a8e6,0x2a8ea,0x2a8f2,0x2a97e,0x321fc,0x321fe,0x32204,0x32206,0x3220c,0x32212,0x32216,0x32218,0x3221c,0x32222,0x32224,0x3222a,0x3222e,0x32230,0x32234,0x3223a,0x32240,0x32246,0x32250,0x32256,0x3225c,0x32262,0x3226c,0x32272,0x4b322,0x4b326,0x4b328,0x4b32c,0x4b332,0x4b338,0x4b33c,0x4b33e,0x4b342,0x4b348,0x4b352,0x4b358,0x4b35e,0x4b364,0x4b366,0x4b36c,0x4b370,0x4b372,0x4b376,0x4b37c,0x4b37e,0x4b384,0x4b38a,0x55822,0x55826,0x55828,0x5582e,0x55830,0x55836,0x5583c,0x55842,0x55848,0x5584c,0x55850,0x55854,0x5585a,0x5585e,0x55862,0x55866,0x5586a,0x5586c,0x55870,0x55876,0x55880,0x55882};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions79_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x185c4:return 2;case 0x185d2:return 2;case 0x185dc:return 2;case 0x185e2:return 2;case 0x1aa68:return 2;case 0x23a86:return 2;case 0x23ac2:return 2;case 0x23aee:return 2;case 0x23b1a:return 2;case 0x23b46:return 2;case 0x23b4c:return 2;case 0x23b54:return 2;case 0x23b5a:return 2;case 0x23b62:return 2;case 0x23b68:return 2;case 0x23b76:return 2;case 0x23b82:return 2;case 0x23b88:return 2;case 0x23b8e:return 2;case 0x23b9c:return 2;case 0x23baa:return 2;case 0x23bb2:return 2;case 0x23bb8:return 2;case 0x2a8e2:return 2;case 0x321fe:return 2;case 0x32206:return 2;case 0x32212:return 2;case 0x3221c:return 2;case 0x32250:return 2;case 0x3226c:return 2;case 0x4b352:return 2;case 0x4b35e:return 2;case 0x4b37e:return 2;case 0x4b384:return 2;case 0x55822:return 2;case 0x55828:return 2;case 0x55830:return 2;case 0x5583c:return 2;default:return 0;}}
int umk3_native_actions79_step(unsigned pc){if(pc<0x185c4||pc>0x55882)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x185c4: { next=0x185ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x89\x6c",6))return 0;
uint32_t target=0x1896cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x185cau);
next=target;
slot=0;break;}
case 0x185ca: { next=0x185ce;
if(memcmp(g_rom+pc,"\x0c\x43\x00\xd0",4))return 0;
uint32_t b=0xd0u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1;break;}
case 0x185ce: { next=0x185d2;
if(memcmp(g_rom+pc,"\x62\x00\x01\x64",4))return 0;
next=((g_cpu.SR&5)==0)?0x18734u:next;
slot=2;break;}
case 0x185d2: { next=0x185d8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x2a",6))return 0;
uint32_t target=0x1632au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x185d8u);
next=target;
slot=3;break;}
case 0x185d8: { next=0x185dc;
if(memcmp(g_rom+pc,"\x65\x00\x00\x4e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x18628u:next;
slot=4;break;}
case 0x185dc: { next=0x185e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x89\x48",6))return 0;
uint32_t target=0x18948u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x185e2u);
next=target;
slot=5;break;}
case 0x185e2: { next=0x185e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x60\x50",6))return 0;
uint32_t target=0x16050u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x185e8u);
next=target;
slot=6;break;}
case 0x1aa68: { next=0x1aa6c;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x46",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1aa6cu);
next=target;
slot=7;break;}
case 0x1aa6c: { next=0x1aa70;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1aa7cu;
slot=8;break;}
case 0x1aa70: { next=0x1aa72;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=9;break;}
case 0x1aa72: { next=0x1aa76;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=10;break;}
case 0x1aa76: { next=0x1aa7c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xe6",6))return 0;
next=0x1e5e6u;
slot=11;break;}
case 0x1aa7c: { next=0x1aa80;
if(memcmp(g_rom+pc,"\x60\x00\x0c\x24",4))return 0;
next=(1)?0x1b6a2u:next;
slot=12;break;}
case 0x23a86: { next=0x23a8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xe6",6))return 0;
uint32_t target=0x289e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23a8cu);
next=target;
slot=13;break;}
case 0x23a8c: { next=0x23a90;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23a9cu;
slot=14;break;}
case 0x23a90: { next=0x23a92;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=15;break;}
case 0x23a92: { next=0x23a96;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=16;break;}
case 0x23a96: { next=0x23a9c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\x8a",6))return 0;
next=0x23c8au;
slot=17;break;}
case 0x23a9c: { next=0x23aa2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x8u & 0xffffffffu;
g_cpu.A[2]=value;
slot=18;break;}
case 0x23aa2: { next=0x23aa6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23ab2u;
slot=19;break;}
case 0x23aa6: { next=0x23aa8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=20;break;}
case 0x23aa8: { next=0x23aac;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=21;break;}
case 0x23aac: { next=0x23ab2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xbe",6))return 0;
next=0x23cbeu;
slot=22;break;}
case 0x23ab2: { next=0x23ab6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23ac2u;
slot=23;break;}
case 0x23ab6: { next=0x23ab8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=24;break;}
case 0x23ab8: { next=0x23abc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=25;break;}
case 0x23abc: { next=0x23ac2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xfc",6))return 0;
next=0x23cfcu;
slot=26;break;}
case 0x23ac2: { next=0x23ac8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3b\x74",6))return 0;
uint32_t target=0x23b74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23ac8u);
next=target;
slot=27;break;}
case 0x23ac8: { next=0x23ace;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x8u & 0xffffffffu;
g_cpu.A[2]=value;
slot=28;break;}
case 0x23ace: { next=0x23ad2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23adeu;
slot=29;break;}
case 0x23ad2: { next=0x23ad4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=30;break;}
case 0x23ad4: { next=0x23ad8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=31;break;}
case 0x23ad8: { next=0x23ade;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xbe",6))return 0;
next=0x23cbeu;
slot=32;break;}
case 0x23ade: { next=0x23ae2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23aeeu;
slot=33;break;}
case 0x23ae2: { next=0x23ae4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=34;break;}
case 0x23ae4: { next=0x23ae8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=35;break;}
case 0x23ae8: { next=0x23aee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xfc",6))return 0;
next=0x23cfcu;
slot=36;break;}
case 0x23aee: { next=0x23af4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3b\x74",6))return 0;
uint32_t target=0x23b74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23af4u);
next=target;
slot=37;break;}
case 0x23af4: { next=0x23afa;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x8u & 0xffffffffu;
g_cpu.A[2]=value;
slot=38;break;}
case 0x23afa: { next=0x23afe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23b0au;
slot=39;break;}
case 0x23afe: { next=0x23b00;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=40;break;}
case 0x23b00: { next=0x23b04;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=41;break;}
case 0x23b04: { next=0x23b0a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xbe",6))return 0;
next=0x23cbeu;
slot=42;break;}
case 0x23b0a: { next=0x23b0e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23b1au;
slot=43;break;}
case 0x23b0e: { next=0x23b10;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=44;break;}
case 0x23b10: { next=0x23b14;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=45;break;}
case 0x23b14: { next=0x23b1a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xfc",6))return 0;
next=0x23cfcu;
slot=46;break;}
case 0x23b1a: { next=0x23b20;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3b\x74",6))return 0;
uint32_t target=0x23b74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b20u);
next=target;
slot=47;break;}
case 0x23b20: { next=0x23b26;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x8u & 0xffffffffu;
g_cpu.A[2]=value;
slot=48;break;}
case 0x23b26: { next=0x23b2a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23b36u;
slot=49;break;}
case 0x23b2a: { next=0x23b2c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=50;break;}
case 0x23b2c: { next=0x23b30;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=51;break;}
case 0x23b30: { next=0x23b36;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xbe",6))return 0;
next=0x23cbeu;
slot=52;break;}
case 0x23b36: { next=0x23b3a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x23b46u;
slot=53;break;}
case 0x23b3a: { next=0x23b3c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=54;break;}
case 0x23b3c: { next=0x23b40;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=55;break;}
case 0x23b40: { next=0x23b46;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x3c\xfc",6))return 0;
next=0x23cfcu;
slot=56;break;}
case 0x23b46: { next=0x23b4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3b\x74",6))return 0;
uint32_t target=0x23b74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b4cu);
next=target;
slot=57;break;}
case 0x23b4c: { next=0x23b52;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b52u);
next=target;
slot=58;break;}
case 0x23b52: { next=0x23b54;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=59;break;}
case 0x23b54: { next=0x23b5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b5au);
next=target;
slot=60;break;}
case 0x23b5a: { next=0x23b60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xf6",6))return 0;
uint32_t target=0x28bf6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b60u);
next=target;
slot=61;break;}
case 0x23b60: { next=0x23b62;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=62;break;}
case 0x23b62: { next=0x23b68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b68u);
next=target;
slot=63;break;}
case 0x23b68: { next=0x23b6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b6eu);
next=target;
slot=64;break;}
case 0x23b6e: { next=0x23b74;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=65;break;}
case 0x23b74: { next=0x23b76;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=66;break;}
case 0x23b76: { next=0x23b7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b7cu);
next=target;
slot=67;break;}
case 0x23b7c: { next=0x23b82;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=68;break;}
case 0x23b82: { next=0x23b88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b88u);
next=target;
slot=69;break;}
case 0x23b88: { next=0x23b8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x02",6))return 0;
uint32_t target=0x1bd02u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b8eu);
next=target;
slot=70;break;}
case 0x23b8e: { next=0x23b94;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23b94u);
next=target;
slot=71;break;}
case 0x23b94: { next=0x23b96;
if(memcmp(g_rom+pc,"\x2f\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=72;break;}
case 0x23b96: { next=0x23b9c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x05",6))return 0;
uint32_t value=0x80005u & 0xffffffffu;
g_cpu.A[3]=value;
slot=73;break;}
case 0x23b9c: { next=0x23ba2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23ba2u);
next=target;
slot=74;break;}
case 0x23ba2: { next=0x23ba4;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=75;break;}
case 0x23ba4: { next=0x23baa;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x81",6))return 0;
uint32_t value=0x81u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=76;break;}
case 0x23baa: { next=0x23bb0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23bb0u);
next=target;
slot=77;break;}
case 0x23bb0: { next=0x23bb2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=78;break;}
case 0x23bb2: { next=0x23bb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23bb8u);
next=target;
slot=79;break;}
case 0x23bb8: { next=0x23bbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x3c\xa8",6))return 0;
uint32_t target=0x23ca8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23bbeu);
next=target;
slot=80;break;}
case 0x23bbe: { next=0x23bc0;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=81;break;}
case 0x2a8dc: { next=0x2a8e2;
if(memcmp(g_rom+pc,"\x24\x3c\xff\xfd\x80\x00",6))return 0;
uint32_t value=0xfffd8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=82;break;}
case 0x2a8e2: { next=0x2a8e6;
if(memcmp(g_rom+pc,"\x61\x00\x00\x8c",4))return 0;
uint32_t target=0x2a970u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a8e6u);
next=target;
slot=83;break;}
case 0x2a8e6: { next=0x2a8ea;
if(memcmp(g_rom+pc,"\x65\x00\x00\x2a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2a912u:next;
slot=84;break;}
case 0x2a8ea: { next=0x2a8f2;
if(memcmp(g_rom+pc,"\x06\xaa\xff\xfd\x80\x00\x00\x10",8))return 0;
uint32_t b=0xfffd8000u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[2] + (16)),(uint32_t)(value));
slot=85;break;}
case 0x2a8f2: { next=0x2a8f4;
if(memcmp(g_rom+pc,"\x60\x1e",2))return 0;
next=(1)?0x2a912u:next;
slot=86;break;}
case 0x2a97e: { next=0x2a980;
if(memcmp(g_rom+pc,"\x44\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=87;break;}
case 0x321fc: { next=0x321fe;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=88;break;}
case 0x321fe: { next=0x32204;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32204u);
next=target;
slot=89;break;}
case 0x32204: { next=0x32206;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=90;break;}
case 0x32206: { next=0x3220c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3220cu);
next=target;
slot=91;break;}
case 0x3220c: { next=0x32212;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0c\x00\x12",6))return 0;
uint32_t value=0xc0012u & 0xffffffffu;
g_cpu.A[3]=value;
slot=92;break;}
case 0x32212: { next=0x32216;
if(memcmp(g_rom+pc,"\x61\x00\x17\x74",4))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32216u);
next=target;
slot=93;break;}
case 0x32216: { next=0x32218;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=94;break;}
case 0x32218: { next=0x3221c;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=95;break;}
case 0x3221c: { next=0x32222;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32222u);
next=target;
slot=96;break;}
case 0x32222: { next=0x32224;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=97;break;}
case 0x32224: { next=0x3222a;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x23\x4a",6))return 0;
uint32_t value=0x3234au & 0xffffffffu;
g_cpu.A[3]=value;
slot=98;break;}
case 0x3222a: { next=0x3222e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3223au;
slot=99;break;}
case 0x3222e: { next=0x32230;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=100;break;}
case 0x32230: { next=0x32234;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=101;break;}
case 0x32234: { next=0x3223a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=102;break;}
case 0x3223a: { next=0x32240;
if(memcmp(g_rom+pc,"\x24\x7c\xff\xb0\x00\x00",6))return 0;
uint32_t value=0xffb00000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=103;break;}
case 0x32240: { next=0x32246;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=104;break;}
case 0x32246: { next=0x32250;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=105;break;}
case 0x32250: { next=0x32256;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32256u);
next=target;
slot=106;break;}
case 0x32256: { next=0x3225c;
if(memcmp(g_rom+pc,"\xd5\xfc\x00\x30\x00\x00",6))return 0;
uint32_t value=0x300000u & 0xffffffffu;
g_cpu.A[2]+=value;
slot=107;break;}
case 0x3225c: { next=0x32262;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=108;break;}
case 0x32262: { next=0x3226c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=109;break;}
case 0x3226c: { next=0x32272;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32272u);
next=target;
slot=110;break;}
case 0x32272: { next=0x32278;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=111;break;}
case 0x4b322: { next=0x4b326;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b332u;
slot=112;break;}
case 0x4b326: { next=0x4b328;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=113;break;}
case 0x4b328: { next=0x4b32c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=114;break;}
case 0x4b32c: { next=0x4b332;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=115;break;}
case 0x4b332: { next=0x4b338;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x00\x0c",6))return 0;
uint32_t value=0x2000cu & 0xffffffffu;
g_cpu.A[1]=value;
slot=116;break;}
case 0x4b338: { next=0x4b33c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b348u;
slot=117;break;}
case 0x4b33c: { next=0x4b33e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=118;break;}
case 0x4b33e: { next=0x4b342;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=119;break;}
case 0x4b342: { next=0x4b348;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=120;break;}
case 0x4b348: { next=0x4b352;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x3a\x86\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x23a86u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=121;break;}
case 0x4b352: { next=0x4b358;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b358u);
next=target;
slot=122;break;}
case 0x4b358: { next=0x4b35e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\xa0",6))return 0;
uint32_t value=0xa0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=123;break;}
case 0x4b35e: { next=0x4b364;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b364u);
next=target;
slot=124;break;}
case 0x4b364: { next=0x4b366;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=125;break;}
case 0x4b366: { next=0x4b36c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]=value;
slot=126;break;}
case 0x4b36c: { next=0x4b370;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4b37cu;
slot=127;break;}
case 0x4b370: { next=0x4b372;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=128;break;}
case 0x4b372: { next=0x4b376;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=129;break;}
case 0x4b376: { next=0x4b37c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x3a",6))return 0;
next=0x1c03au;
slot=130;break;}
case 0x4b37c: { next=0x4b37e;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=131;break;}
case 0x4b37e: { next=0x4b384;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b384u);
next=target;
slot=132;break;}
case 0x4b384: { next=0x4b38a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xec\xaa",6))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4b38au);
next=target;
slot=133;break;}
case 0x4b38a: { next=0x4b38e;
if(memcmp(g_rom+pc,"\x60\x00\x39\x72",4))return 0;
next=(1)?0x4ecfeu:next;
slot=134;break;}
case 0x55822: { next=0x55826;
if(memcmp(g_rom+pc,"\x61\x00\x0f\x18",4))return 0;
uint32_t target=0x5673cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55826u);
next=target;
slot=135;break;}
case 0x55826: { next=0x55828;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=136;break;}
case 0x55828: { next=0x5582e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5582eu);
next=target;
slot=137;break;}
case 0x5582e: { next=0x55830;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=138;break;}
case 0x55830: { next=0x55836;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55836u);
next=target;
slot=139;break;}
case 0x55836: { next=0x5583c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x58\x86",6))return 0;
uint32_t value=0x55886u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=140;break;}
case 0x5583c: { next=0x55842;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x28",6))return 0;
uint32_t target=0x29128u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55842u);
next=target;
slot=141;break;}
case 0x55842: { next=0x55848;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x05",6))return 0;
uint32_t value=0x105u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=142;break;}
case 0x55848: { next=0x5584c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x15",4))return 0;
uint32_t value=0x15u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=143;break;}
case 0x5584c: { next=0x55850;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=144;break;}
case 0x55850: { next=0x55854;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=145;break;}
case 0x55854: { next=0x5585a;
if(memcmp(g_rom+pc,"\x0c\x68\x00\x18\x00\x3e",6))return 0;
uint32_t b=0x18u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=146;break;}
case 0x5585a: { next=0x5585e;
if(memcmp(g_rom+pc,"\x66\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)==0)?0x55862u:next;
slot=147;break;}
case 0x5585e: { next=0x55862;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x21",4))return 0;
uint32_t value=0x21u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=148;break;}
case 0x55862: { next=0x55866;
if(memcmp(g_rom+pc,"\x3b\x4b\x00\x6a",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=149;break;}
case 0x55866: { next=0x5586a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x55876u;
slot=150;break;}
case 0x5586a: { next=0x5586c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=151;break;}
case 0x5586c: { next=0x55870;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=152;break;}
case 0x55870: { next=0x55876;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\x83\xfa",6))return 0;
next=0x483fau;
slot=153;break;}
case 0x55876: { next=0x55878;
if(memcmp(g_rom+pc,"\x64\x08",2))return 0;
next=((g_cpu.SR&1)==0)?0x55880u:next;
slot=154;break;}
case 0x55880: { next=0x55882;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=155;break;}
case 0x55882: { next=0x55886;
if(memcmp(g_rom+pc,"\x60\x00\x0e\x7c",4))return 0;
next=(1)?0x56700u:next;
slot=156;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions79_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions79_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions79_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
