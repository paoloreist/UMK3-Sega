/* AUTO-GENERATED static C. See generate_actions71.py and ACTION71_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions71_instructions;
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

static const unsigned pcs[]={0x24594,0x24598,0x2459c,0x2459e,0x245a4,0x245aa,0x245ac,0x245b0,0x245b2,0x245b6,0x245bc,0x245c2,0x245c6,0x245c8,0x245cc,0x245d2,0x245d4,0x245d6,0x245da,0x245e0,0x245e4,0x245e6,0x245e8,0x245ee,0x245f0,0x245f6,0x245fa,0x245fc,0x24600,0x24606,0x4fc3a,0x4fc3e,0x4fc40,0x4fc46,0x4fc48,0x4fc4a,0x4fc4c,0x4fc4e,0x4fc50,0x4fc52,0x4fc54,0x4fc5a,0x4fc60,0x4fc66,0x4fc6a,0x4fc6c,0x4fc6e,0x4fc74,0x4fc76,0x4fc7c,0x4fc7e,0x4fc80,0x4fc86,0x4fc88,0x4fc8e,0x4fc90,0x4fc92,0x4fc96,0x4fc9a,0x4fc9c,0x4fc9e,0x4fca0,0x4fca4,0x4fcaa,0x4fcac,0x4fcb0,0x4fcb4,0x4fcb8,0x4fcba,0x4fcbc,0x4fcbe,0x4fcc0,0x4fcc6,0x4fcca,0x4fcd0,0x4fcd6,0x4fcd8,0x4fcda,0x4fcdc,0x4fcde,0x4fce0,0x4fce2,0x4fce4,0x4fce6,0x4fce8,0x4fcea,0x4fcec,0x4fcee,0x4fcf0,0x4fcf2,0x4fcf4,0x4fcf6,0x4fcf8,0x4fcfc,0x4fd02,0x4fd06,0x4fd08,0x4fd0c,0x4fd10,0x4fd14,0x4fd18,0x4fd20,0x4fd24,0x4fd26,0x4fd2c,0x4fd2e,0x4fd34,0x4fd3a,0x4fd40,0x4fd42,0x4fd46,0x4fd48,0x4fd4a,0x4fd4c,0x4fd4e,0x4fd50,0x4fd52,0x4fd54,0x4fd56,0x4fd58,0x4fd5a,0x4fd5c,0x4fd60,0x4fd64,0x4fd6a};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions71_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x2459e:return 2;case 0x245b6:return 2;case 0x245da:return 2;case 0x4fc40:return 2;case 0x4fc48:return 2;case 0x4fc54:return 2;case 0x4fc60:return 2;case 0x4fc6a:return 2;case 0x4fc6e:return 2;case 0x4fc76:return 2;case 0x4fc7c:return 2;case 0x4fc80:return 2;case 0x4fc88:return 2;case 0x4fd24:return 3;case 0x4fd6a:return 3;default:return 0;}}
int umk3_native_actions71_step(unsigned pc){if(pc<0x24594||pc>0x4fd6a)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x24594: { next=0x24598;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=0;break;}
case 0x24598: { next=0x2459c;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x28",4))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1;break;}
case 0x2459c: { next=0x2459e;
if(memcmp(g_rom+pc,"\x62\x0e",2))return 0;
next=((g_cpu.SR&5)==0)?0x245acu:next;
slot=2;break;}
case 0x2459e: { next=0x245a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x245a4u);
next=target;
slot=3;break;}
case 0x245a4: { next=0x245aa;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x46",6))return 0;
uint32_t b=0x46u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=4;break;}
case 0x245aa: { next=0x245ac;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x245b6u:next;
slot=5;break;}
case 0x245ac: { next=0x245b0;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=6;break;}
case 0x245b0: { next=0x245b2;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=7;break;}
case 0x245b2: { next=0x245b6;
if(memcmp(g_rom+pc,"\x66\x00\xff\xc2",4))return 0;
next=((g_cpu.SR&4)==0)?0x24576u:next;
slot=8;break;}
case 0x245b6: { next=0x245bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x245bcu);
next=target;
slot=9;break;}
case 0x245bc: { next=0x245c2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[2]=value;
slot=10;break;}
case 0x245c2: { next=0x245c6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x245d2u;
slot=11;break;}
case 0x245c6: { next=0x245c8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=12;break;}
case 0x245c8: { next=0x245cc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=13;break;}
case 0x245cc: { next=0x245d2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x46\x0a",6))return 0;
next=0x2460au;
slot=14;break;}
case 0x245d2: { next=0x245d4;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=15;break;}
case 0x245d4: { next=0x245d6;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=16;break;}
case 0x245d6: { next=0x245da;
if(memcmp(g_rom+pc,"\x66\x00\xff\xea",4))return 0;
next=((g_cpu.SR&4)==0)?0x245c2u:next;
slot=17;break;}
case 0x245da: { next=0x245e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x245e0u);
next=target;
slot=18;break;}
case 0x245e0: { next=0x245e4;
if(memcmp(g_rom+pc,"\x64\x00\x28\x4a",4))return 0;
next=((g_cpu.SR&1)==0)?0x26e2cu:next;
slot=19;break;}
case 0x245e4: { next=0x245e6;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=20;break;}
case 0x245e6: { next=0x245e8;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=21;break;}
case 0x245e8: { next=0x245ee;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=22;break;}
case 0x245ee: { next=0x245f0;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=23;break;}
case 0x245f0: { next=0x245f6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=24;break;}
case 0x245f6: { next=0x245fa;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24606u;
slot=25;break;}
case 0x245fa: { next=0x245fc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=26;break;}
case 0x245fc: { next=0x24600;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=27;break;}
case 0x24600: { next=0x24606;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=28;break;}
case 0x24606: { next=0x2460a;
if(memcmp(g_rom+pc,"\x60\x00\x25\xd4",4))return 0;
next=(1)?0x26bdcu:next;
slot=29;break;}
case 0x4fc3a: { next=0x4fc3e;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=30;break;}
case 0x4fc3e: { next=0x4fc40;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=31;break;}
case 0x4fc40: { next=0x4fc46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc46u);
next=target;
slot=32;break;}
case 0x4fc46: { next=0x4fc48;
if(memcmp(g_rom+pc,"\x2f\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=33;break;}
case 0x4fc48: { next=0x4fc4a;
if(memcmp(g_rom+pc,"\x61\x50",2))return 0;
uint32_t target=0x4fc9au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc4au);
next=target;
slot=34;break;}
case 0x4fc4a: { next=0x4fc4c;
if(memcmp(g_rom+pc,"\x26\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[3]=value;
slot=35;break;}
case 0x4fc4c: { next=0x4fc4e;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=36;break;}
case 0x4fc4e: { next=0x4fc50;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=37;break;}
case 0x4fc50: { next=0x4fc52;
if(memcmp(g_rom+pc,"\x66\xec",2))return 0;
next=((g_cpu.SR&4)==0)?0x4fc3eu:next;
slot=38;break;}
case 0x4fc52: { next=0x4fc54;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=39;break;}
case 0x4fc54: { next=0x4fc5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc5au);
next=target;
slot=40;break;}
case 0x4fc5a: { next=0x4fc60;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x00\x28",6))return 0;
uint32_t b=0x28u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=41;break;}
case 0x4fc60: { next=0x4fc66;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc66u);
next=target;
slot=42;break;}
case 0x4fc66: { next=0x4fc6a;
if(memcmp(g_rom+pc,"\x30\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[0]=(uint32_t)(int32_t)(int16_t)value;
slot=43;break;}
case 0x4fc6a: { next=0x4fc6c;
if(memcmp(g_rom+pc,"\x61\x32",2))return 0;
uint32_t target=0x4fc9eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc6cu);
next=target;
slot=44;break;}
case 0x4fc6c: { next=0x4fc6e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=45;break;}
case 0x4fc6e: { next=0x4fc74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc74u);
next=target;
slot=46;break;}
case 0x4fc74: { next=0x4fc76;
if(memcmp(g_rom+pc,"\x56\x80",2))return 0;
uint32_t b=0x3u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=47;break;}
case 0x4fc76: { next=0x4fc7c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc7cu);
next=target;
slot=48;break;}
case 0x4fc7c: { next=0x4fc7e;
if(memcmp(g_rom+pc,"\x61\x1c",2))return 0;
uint32_t target=0x4fc9au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc7eu);
next=target;
slot=49;break;}
case 0x4fc7e: { next=0x4fc80;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=50;break;}
case 0x4fc80: { next=0x4fc86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc86u);
next=target;
slot=51;break;}
case 0x4fc86: { next=0x4fc88;
if(memcmp(g_rom+pc,"\x56\x80",2))return 0;
uint32_t b=0x3u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=52;break;}
case 0x4fc88: { next=0x4fc8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc8eu);
next=target;
slot=53;break;}
case 0x4fc8e: { next=0x4fc90;
if(memcmp(g_rom+pc,"\x53\x48",2))return 0;
g_cpu.A[0]-=1;
slot=54;break;}
case 0x4fc90: { next=0x4fc92;
if(memcmp(g_rom+pc,"\x3e\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=55;break;}
case 0x4fc92: { next=0x4fc96;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd6",4))return 0;
next=((g_cpu.SR&4)==0)?0x4fc6au:next;
slot=56;break;}
case 0x4fc96: { next=0x4fc9a;
if(memcmp(g_rom+pc,"\x60\x00\xff\xba",4))return 0;
next=(1)?0x4fc52u:next;
slot=57;break;}
case 0x4fc9a: { next=0x4fc9c;
if(memcmp(g_rom+pc,"\x7e\x00",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[7],4);
slot=58;break;}
case 0x4fc9c: { next=0x4fc9e;
if(memcmp(g_rom+pc,"\x60\x02",2))return 0;
next=(1)?0x4fca0u:next;
slot=59;break;}
case 0x4fc9e: { next=0x4fca0;
if(memcmp(g_rom+pc,"\x7e\x01",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[7],4);
slot=60;break;}
case 0x4fca0: { next=0x4fca4;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x0c",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[4]);
g_cpu.A[7]=base;
slot=61;break;}
case 0x4fca4: { next=0x4fcaa;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x03\x64",6))return 0;
g_cpu.A[1]=0xff0364u;
slot=62;break;}
case 0x4fcaa: { next=0x4fcac;
if(memcmp(g_rom+pc,"\x24\x51",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[2]=value;
slot=63;break;}
case 0x4fcac: { next=0x4fcb0;
if(memcmp(g_rom+pc,"\x22\x2a\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (12)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=64;break;}
case 0x4fcb0: { next=0x4fcb4;
if(memcmp(g_rom+pc,"\x26\x69\x00\x10",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (16)));
g_cpu.A[3]=value;
slot=65;break;}
case 0x4fcb4: { next=0x4fcb8;
if(memcmp(g_rom+pc,"\xd6\xfc\x0e\x00",4))return 0;
uint32_t value=0xe00u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=66;break;}
case 0x4fcb8: { next=0x4fcba;
if(memcmp(g_rom+pc,"\x20\x07",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=67;break;}
case 0x4fcba: { next=0x4fcbc;
if(memcmp(g_rom+pc,"\xe1\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>8)&1;
uint32_t value=(a<<8)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=68;break;}
case 0x4fcbc: { next=0x4fcbe;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=69;break;}
case 0x4fcbe: { next=0x4fcc0;
if(memcmp(g_rom+pc,"\xd6\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=70;break;}
case 0x4fcc0: { next=0x4fcc6;
if(memcmp(g_rom+pc,"\x49\xf9\x00\xff\x83\xc8",6))return 0;
g_cpu.A[4]=0xff83c8u;
slot=71;break;}
case 0x4fcc6: { next=0x4fcca;
if(memcmp(g_rom+pc,"\x36\x29\x00\x24",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (36)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=72;break;}
case 0x4fcca: { next=0x4fcd0;
if(memcmp(g_rom+pc,"\x28\x3c\x45\x4e\x00\x03",6))return 0;
uint32_t value=0x454e0003u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=73;break;}
case 0x4fcd0: { next=0x4fcd6;
if(memcmp(g_rom+pc,"\x45\xf9\x00\xff\x09\xe2",6))return 0;
g_cpu.A[2]=0xff09e2u;
slot=74;break;}
case 0x4fcd6: { next=0x4fcd8;
if(memcmp(g_rom+pc,"\x7a\x09",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[5],4);
slot=75;break;}
case 0x4fcd8: { next=0x4fcda;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=76;break;}
case 0x4fcda: { next=0x4fcdc;
if(memcmp(g_rom+pc,"\x74\x00",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[2],4);
slot=77;break;}
case 0x4fcdc: { next=0x4fcde;
if(memcmp(g_rom+pc,"\x28\xc4",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
g_cpu.A[4]+=4;
render_nz(value,4);
slot=78;break;}
case 0x4fcde: { next=0x4fce0;
if(memcmp(g_rom+pc,"\x28\xca",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
g_cpu.A[4]+=4;
render_nz(value,4);
slot=79;break;}
case 0x4fce0: { next=0x4fce2;
if(memcmp(g_rom+pc,"\x7e\x08",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[7],4);
slot=80;break;}
case 0x4fce2: { next=0x4fce4;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=81;break;}
case 0x4fce4: { next=0x4fce6;
if(memcmp(g_rom+pc,"\xe7\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>13)&1;
uint32_t value=(a<<3)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=82;break;}
case 0x4fce6: { next=0x4fce8;
if(memcmp(g_rom+pc,"\x2a\x41",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.A[5]=value;
slot=83;break;}
case 0x4fce8: { next=0x4fcea;
if(memcmp(g_rom+pc,"\xda\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[5]+=(uint32_t)(int32_t)(int16_t)value;
slot=84;break;}
case 0x4fcea: { next=0x4fcec;
if(memcmp(g_rom+pc,"\xda\xc2",2))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
g_cpu.A[5]+=(uint32_t)(int32_t)(int16_t)value;
slot=85;break;}
case 0x4fcec: { next=0x4fcee;
if(memcmp(g_rom+pc,"\x30\x1d",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (0)));
g_cpu.A[5]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=86;break;}
case 0x4fcee: { next=0x4fcf0;
if(memcmp(g_rom+pc,"\xd0\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=87;break;}
case 0x4fcf0: { next=0x4fcf2;
if(memcmp(g_rom+pc,"\x34\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
g_cpu.A[2]+=2;
render_nz(value,2);
slot=88;break;}
case 0x4fcf2: { next=0x4fcf4;
if(memcmp(g_rom+pc,"\x30\x1d",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (0)));
g_cpu.A[5]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=89;break;}
case 0x4fcf4: { next=0x4fcf6;
if(memcmp(g_rom+pc,"\xd0\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=90;break;}
case 0x4fcf6: { next=0x4fcf8;
if(memcmp(g_rom+pc,"\x34\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
g_cpu.A[2]+=2;
render_nz(value,2);
slot=91;break;}
case 0x4fcf8: { next=0x4fcfc;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xe8",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fce2u;
slot=92;break;}
case 0x4fcfc: { next=0x4fd02;
if(memcmp(g_rom+pc,"\x06\x84\x00\x80\x00\x00",6))return 0;
uint32_t b=0x800000u & 0xffffffffu;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[4]=value;
slot=93;break;}
case 0x4fd02: { next=0x4fd06;
if(memcmp(g_rom+pc,"\xd4\xfc\x00\x5c",4))return 0;
uint32_t value=0x5cu & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=94;break;}
case 0x4fd06: { next=0x4fd08;
if(memcmp(g_rom+pc,"\x74\x04",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[2],4);
slot=95;break;}
case 0x4fd08: { next=0x4fd0c;
if(memcmp(g_rom+pc,"\x96\xfc\x00\x12",4))return 0;
uint32_t value=0x12u & 0xffffu;
g_cpu.A[3]-=(uint32_t)(int32_t)(int16_t)value;
slot=96;break;}
case 0x4fd0c: { next=0x4fd10;
if(memcmp(g_rom+pc,"\x51\xce\xff\xce",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fcdcu;
slot=97;break;}
case 0x4fd10: { next=0x4fd14;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=98;break;}
case 0x4fd14: { next=0x4fd18;
if(memcmp(g_rom+pc,"\x51\xcd\xff\xc2",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[5]-1);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fcd8u;
slot=99;break;}
case 0x4fd18: { next=0x4fd20;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xa0\x32",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffa032u,(uint8_t)(value));
render_nz(value,1);
slot=100;break;}
case 0x4fd20: { next=0x4fd24;
if(memcmp(g_rom+pc,"\x4c\xdf\x30\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[4]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=101;break;}
case 0x4fd24: { next=0x4fd26;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=102;break;}
case 0x4fd26: { next=0x4fd2c;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xa0\x32",6))return 0;
uint32_t value=m68k_read8(0xffa032u);
render_nz(value,1);
slot=103;break;}
case 0x4fd2c: { next=0x4fd2e;
if(memcmp(g_rom+pc,"\x67\x3c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4fd6au:next;
slot=104;break;}
case 0x4fd2e: { next=0x4fd34;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xff\x83\xc8",6))return 0;
g_cpu.A[0]=0xff83c8u;
slot=105;break;}
case 0x4fd34: { next=0x4fd3a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xc0\x00\x00",6))return 0;
g_cpu.A[1]=0xc00000u;
slot=106;break;}
case 0x4fd3a: { next=0x4fd40;
if(memcmp(g_rom+pc,"\x33\x7c\x8f\x02\x00\x04",6))return 0;
uint32_t value=0x8f02u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=107;break;}
case 0x4fd40: { next=0x4fd42;
if(memcmp(g_rom+pc,"\x7e\x12",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x12;
render_nz(g_cpu.D[7],4);
slot=108;break;}
case 0x4fd42: { next=0x4fd46;
if(memcmp(g_rom+pc,"\x23\x58\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
m68k_write32((uint32_t)(g_cpu.A[1] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=109;break;}
case 0x4fd46: { next=0x4fd48;
if(memcmp(g_rom+pc,"\x24\x58",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=4;
g_cpu.A[2]=value;
slot=110;break;}
case 0x4fd48: { next=0x4fd4a;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=111;break;}
case 0x4fd4a: { next=0x4fd4c;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=112;break;}
case 0x4fd4c: { next=0x4fd4e;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=113;break;}
case 0x4fd4e: { next=0x4fd50;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=114;break;}
case 0x4fd50: { next=0x4fd52;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=115;break;}
case 0x4fd52: { next=0x4fd54;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=116;break;}
case 0x4fd54: { next=0x4fd56;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=117;break;}
case 0x4fd56: { next=0x4fd58;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=118;break;}
case 0x4fd58: { next=0x4fd5a;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=119;break;}
case 0x4fd5a: { next=0x4fd5c;
if(memcmp(g_rom+pc,"\x32\x9a",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]+=2;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=120;break;}
case 0x4fd5c: { next=0x4fd60;
if(memcmp(g_rom+pc,"\x51\xce\xff\xec",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[6]-1);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fd4au;
slot=121;break;}
case 0x4fd60: { next=0x4fd64;
if(memcmp(g_rom+pc,"\x51\xcf\xff\xe0",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[7]-1);
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x4fd42u;
slot=122;break;}
case 0x4fd64: { next=0x4fd6a;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\xa0\x32",6))return 0;
m68k_write8(0xffa032u,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=123;break;}
case 0x4fd6a: { next=0x4fd6c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=124;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions71_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions71_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions71_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
