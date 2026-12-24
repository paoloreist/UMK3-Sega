/* AUTO-GENERATED static C. See generate_return60.py and RETURN60_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_return60_instructions;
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

static const unsigned pcs[]={0x18a58,0x1b4bc,0x1b4c2,0x1b4c4,0x1b4c8,0x1b4cc,0x1b4ce,0x1b4d4,0x1b4d6,0x1b4d8,0x1b4da,0x1b4dc,0x1b4de,0x1b4e2,0x1b4e6,0x1b4e8,0x1b4ec,0x1b50c,0x1b512,0x1b518,0x1b51e,0x1f144,0x1f146,0x1f14a,0x1f150,0x1f156,0x1f15c,0x1f162,0x1f164,0x1f16a,0x1f170,0x1f176,0x1f17c,0x1f17e,0x1f180,0x1f186,0x1f188,0x2869a,0x2b648,0x2b64a,0x2b650,0x2c16a,0x2c16c,0x2c170,0x2c172,0x2c174,0x2c176,0x2c17c,0x2c186,0x2c18a,0x2c18e,0x2c192,0x2c196,0x2c19c,0x2c1a2,0x2c1a4,0x2c1aa,0x2c1b0,0x2c1b6,0x2c1b8,0x2c1bc,0x2c1be,0x2c1c2,0x2c1c8,0x30c90,0x30c92,0x30c98,0x30c9e,0x30ca4,0x30ca8,0x30caa,0x30cae,0x4fc12,0x4fc14,0x4fc1e,0x4fc24};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_return60_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b4ce:return 2;case 0x1b512:return 2;case 0x1b518:return 2;case 0x1f14a:return 2;case 0x1f150:return 2;case 0x1f15c:return 2;case 0x1f164:return 2;case 0x1f16a:return 2;case 0x1f176:return 2;case 0x2b64a:return 2;case 0x2c16c:return 2;case 0x2c176:return 2;case 0x2c186:return 2;case 0x2c19c:return 2;case 0x2c1a4:return 2;case 0x2c1b0:return 2;case 0x4fc1e:return 2;case 0x4fc24:return 3;default:return 0;}}
int umk3_native_return60_step(unsigned pc){if(pc<0x18a58||pc>0x4fc24)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x18a58: { next=0x18a5e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=0;break;}
case 0x1b4bc: { next=0x1b4c2;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x16",6))return 0;
uint32_t value=m68k_read16(0xfff516u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=1;break;}
case 0x1b4c2: { next=0x1b4c4;
if(memcmp(g_rom+pc,"\x66\x48",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b50cu:next;
slot=2;break;}
case 0x1b4c4: { next=0x1b4c8;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=3;break;}
case 0x1b4c8: { next=0x1b4cc;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=4;break;}
case 0x1b4cc: { next=0x1b4ce;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=5;break;}
case 0x1b4ce: { next=0x1b4d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b4d4u);
next=target;
slot=6;break;}
case 0x1b4d4: { next=0x1b4d6;
if(memcmp(g_rom+pc,"\x64\x08",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b4deu:next;
slot=7;break;}
case 0x1b4d6: { next=0x1b4d8;
if(memcmp(g_rom+pc,"\x26\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[3]=value;
slot=8;break;}
case 0x1b4d8: { next=0x1b4da;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=9;break;}
case 0x1b4da: { next=0x1b4dc;
if(memcmp(g_rom+pc,"\x46\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.D[7]=~value;
render_nz(~value,4);
slot=10;break;}
case 0x1b4dc: { next=0x1b4de;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=11;break;}
case 0x1b4de: { next=0x1b4e2;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=12;break;}
case 0x1b4e2: { next=0x1b4e6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b4f2u;
slot=13;break;}
case 0x1b4e6: { next=0x1b4e8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=14;break;}
case 0x1b4e8: { next=0x1b4ec;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=15;break;}
case 0x1b4ec: { next=0x1b4f2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb7\x7e",6))return 0;
next=0x1b77eu;
slot=16;break;}
case 0x1b50c: { next=0x1b512;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=17;break;}
case 0x1b512: { next=0x1b518;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b518u);
next=target;
slot=18;break;}
case 0x1b518: { next=0x1b51e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b51eu);
next=target;
slot=19;break;}
case 0x1b51e: { next=0x1b522;
if(memcmp(g_rom+pc,"\x60\x00\xfe\x2e",4))return 0;
next=(1)?0x1b34eu:next;
slot=20;break;}
case 0x1f144: { next=0x1f146;
if(memcmp(g_rom+pc,"\x22\x5c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.A[1]=value;
slot=21;break;}
case 0x1f146: { next=0x1f14a;
if(memcmp(g_rom+pc,"\x31\x49\x00\x3e",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=22;break;}
case 0x1f14a: { next=0x1f150;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4c\x88",6))return 0;
uint32_t target=0x14c88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f150u);
next=target;
slot=23;break;}
case 0x1f150: { next=0x1f156;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4a\xc4",6))return 0;
uint32_t target=0x14ac4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f156u);
next=target;
slot=24;break;}
case 0x1f156: { next=0x1f15c;
if(memcmp(g_rom+pc,"\x3b\x68\x00\x14\x00\x40",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
m68k_write16((uint32_t)(g_cpu.A[5] + (64)),(uint16_t)(value));
render_nz(value,2);
slot=25;break;}
case 0x1f15c: { next=0x1f162;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f162u);
next=target;
slot=26;break;}
case 0x1f162: { next=0x1f164;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=27;break;}
case 0x1f164: { next=0x1f16a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f16au);
next=target;
slot=28;break;}
case 0x1f16a: { next=0x1f170;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f170u);
next=target;
slot=29;break;}
case 0x1f170: { next=0x1f176;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xc2",6))return 0;
uint32_t value=0xfff5c2u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=30;break;}
case 0x1f176: { next=0x1f17c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f17cu);
next=target;
slot=31;break;}
case 0x1f17c: { next=0x1f17e;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=32;break;}
case 0x1f17e: { next=0x1f180;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=33;break;}
case 0x1f180: { next=0x1f186;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=34;break;}
case 0x1f186: { next=0x1f188;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=35;break;}
case 0x1f188: { next=0x1f18c;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=36;break;}
case 0x2869a: { next=0x2869e;
if(memcmp(g_rom+pc,"\x60\x00\x02\x64",4))return 0;
next=(1)?0x28900u:next;
slot=37;break;}
case 0x2b648: { next=0x2b64a;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=38;break;}
case 0x2b64a: { next=0x2b650;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\xac",6))return 0;
uint32_t target=0x345acu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b650u);
next=target;
slot=39;break;}
case 0x2b650: { next=0x2b656;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=40;break;}
case 0x2c16a: { next=0x2c16c;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=41;break;}
case 0x2c16c: { next=0x2c170;
if(memcmp(g_rom+pc,"\x61\x00\x18\xa6",4))return 0;
uint32_t target=0x2da14u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c170u);
next=target;
slot=42;break;}
case 0x2c170: { next=0x2c172;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=43;break;}
case 0x2c172: { next=0x2c174;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=44;break;}
case 0x2c174: { next=0x2c176;
if(memcmp(g_rom+pc,"\x72\xc0",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xc0;
render_nz(g_cpu.D[1],4);
slot=45;break;}
case 0x2c176: { next=0x2c17c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c17cu);
next=target;
slot=46;break;}
case 0x2c17c: { next=0x2c186;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xc2\x44\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2c244u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=47;break;}
case 0x2c186: { next=0x2c18a;
if(memcmp(g_rom+pc,"\x61\x00\x17\x7c",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c18au);
next=target;
slot=48;break;}
case 0x2c18a: { next=0x2c18e;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=49;break;}
case 0x2c18e: { next=0x2c192;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x09",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<9))?0:4);
g_cpu.D[0]|=(1u<<9);
slot=50;break;}
case 0x2c192: { next=0x2c196;
if(memcmp(g_rom+pc,"\x35\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=51;break;}
case 0x2c196: { next=0x2c19c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=52;break;}
case 0x2c19c: { next=0x2c1a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c1a2u);
next=target;
slot=53;break;}
case 0x2c1a2: { next=0x2c1a4;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=54;break;}
case 0x2c1a4: { next=0x2c1aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c1aau);
next=target;
slot=55;break;}
case 0x2c1aa: { next=0x2c1b0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=56;break;}
case 0x2c1b0: { next=0x2c1b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c1b6u);
next=target;
slot=57;break;}
case 0x2c1b6: { next=0x2c1b8;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=58;break;}
case 0x2c1b8: { next=0x2c1bc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2c1c8u;
slot=59;break;}
case 0x2c1bc: { next=0x2c1be;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=60;break;}
case 0x2c1be: { next=0x2c1c2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=61;break;}
case 0x2c1c2: { next=0x2c1c8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=62;break;}
case 0x2c1c8: { next=0x2c1ce;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x0c\x90",6))return 0;
next=0x30c90u;
slot=63;break;}
case 0x30c90: { next=0x30c92;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=64;break;}
case 0x30c92: { next=0x30c98;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x80\x00",6))return 0;
uint32_t value=0x18000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=65;break;}
case 0x30c98: { next=0x30c9e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=66;break;}
case 0x30c9e: { next=0x30ca4;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=67;break;}
case 0x30ca4: { next=0x30ca8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30cb4u;
slot=68;break;}
case 0x30ca8: { next=0x30caa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=69;break;}
case 0x30caa: { next=0x30cae;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=70;break;}
case 0x30cae: { next=0x30cb4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=71;break;}
case 0x4fc12: { next=0x4fc14;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=72;break;}
case 0x4fc14: { next=0x4fc1e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xfc\x3a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4fc3au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=73;break;}
case 0x4fc1e: { next=0x4fc24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fc24u);
next=target;
slot=74;break;}
case 0x4fc24: { next=0x4fc26;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=75;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_return60_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_return60_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("return60_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
