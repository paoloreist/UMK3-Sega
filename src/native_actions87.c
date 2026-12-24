/* AUTO-GENERATED static C. See generate_actions87.py and ACTION87_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions87_instructions;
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

static const unsigned pcs[]={0x25d06,0x25d0c,0x25d10,0x25d12,0x25d18,0x25d1c,0x25d1e,0x25d20,0x25d26,0x25d28,0x25d2c,0x25d30,0x25d32,0x25d36,0x25d3a,0x25d40,0x25d44,0x25d46,0x25d48,0x25d4e,0x25d50,0x25d54,0x25d58,0x25d5a,0x25d5e,0x25d62,0x25d64,0x25d66,0x25d6a,0x25d6e,0x25d74,0x25d7a,0x26894,0x2689a,0x26a5a,0x26a60,0x26a62,0x26a64,0x26a6e,0x26a74,0x26a78,0x26a7c,0x277e8,0x277ea,0x277f0,0x277f6,0x277fc,0x27802,0x27808,0x2780e,0x27814,0x27818,0x2781e,0x27828,0x2782e,0x27834,0x27838,0x2783e,0x27844,0x2784a,0x2784e,0x27852,0x27856,0x2785c,0x27862,0x27864,0x27868,0x2786a,0x2786e,0x27874,0x28092,0x28094,0x4ce56,0x4ce5a,0x4ce5c,0x4ce60,0x4ce66,0x4ce68,0x4ce6e,0x4ce74,0x4ce78,0x4ce7a,0x4ce7e,0x4ce84,0x4ce86,0x4e134,0x4e138,0x4e13a,0x4e13e,0x4e144,0x4e148,0x4e14c,0x4e152,0x4e154,0x4e156,0x4e15c,0x4e164,0x4e16a,0x4e16c,0x4e172,0x4e174,0x4e17a,0x4e17e,0x4e180,0x4e182,0x4e188,0x4e18c,0x4e192,0x4e196,0x4e19a,0x4e1a0,0x4e1a4,0x4e1a6,0x4e1aa,0x4e1ac,0x4e1b0,0x4e1b6,0x4e1c0,0x4e1c6,0x4e1cc,0x4e1d2,0x4e1d8,0x4e1de,0x4e1e2,0x4e1e6,0x4e1e8,0x4e1ea,0x4e1f0,0x4e1f6,0x4e1fc,0x4e206,0x4e20a,0x4e20c,0x4e212,0x4e218,0x4e21c,0x4e220,0x4e224,0x4e226,0x4e22a,0x4e22e,0x4e234,0x4e238,0x4e23c,0x4e242,0x4e246,0x4e24a,0x4e24c,0x4e250,0x4e254,0x4e25a,0x4e25e,0x4e260,0x4e262,0x4e266,0x4e26c,0x4e270,0x4e274,0x4e27a,0x4e27e,0x4e282,0x4e286,0x4e288,0x4e28a,0x4e28c,0x4e28e,0x4e290,0x4e292,0x4e294,0x4e296,0x4e29a,0x4e29e,0x4e2a0,0x4e2a6,0x4e2aa,0x4e2ac,0x4e2ae,0x4e2b0,0x4e2b4,0x4e2be,0x4e2c4,0x4e2c6,0x4e2cc,0x4e2d2,0x4e2d6,0x4e2d8,0x4e2de,0x4e2e2,0x4e2e4,0x4e2e6,0x4e2ec,0x4e2ee,0x4e2f2,0x4e2f4,0x4e2fa,0x4e2fc,0x4e300,0x4e304,0x4e30a,0x4e30c,0x4e312,0x4e328,0x4e32e,0x4e334,0x4e336,0x4e340,0x4e346,0x4e34a,0x4e34c,0x4e352,0x4e354,0x4e358,0x4e35a,0x4e35e,0x4e364,0x4e366,0x4e36a,0x4e36c,0x4e36e,0x4e372,0x4e374,0x4e378,0x4e37e,0x4e380,0x4e382,0x4e386,0x4e388,0x4e38c,0x4e38e,0x4e392,0x4e398,0x4e39a,0x4e3a0,0x4e3a2,0x4e3a8,0x4e3aa,0x4e3ae,0x4e3b0,0x4e3b4,0x4e422,0x4e424,0x4e428,0x4ed0a};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions87_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x25d06:return 2;case 0x25d12:return 2;case 0x25d3a:return 2;case 0x25d6e:return 2;case 0x25d74:return 2;case 0x25d7a:return 3;case 0x26894:return 2;case 0x26a5a:return 2;case 0x26a6e:return 2;case 0x27814:return 2;case 0x27828:return 2;case 0x27834:return 2;case 0x2783e:return 2;case 0x27856:return 2;case 0x28094:return 2;case 0x4ce68:return 2;case 0x4ce86:return 2;case 0x4e14c:return 2;case 0x4e156:return 2;case 0x4e174:return 2;case 0x4e182:return 2;case 0x4e18c:return 2;case 0x4e192:return 2;case 0x4e196:return 2;case 0x4e1a0:return 2;case 0x4e1ac:return 2;case 0x4e1c0:return 2;case 0x4e1d8:return 2;case 0x4e1de:return 2;case 0x4e1f6:return 2;case 0x4e20c:return 2;case 0x4e21c:return 2;case 0x4e242:return 2;case 0x4e266:return 2;case 0x4e2a0:return 2;case 0x4e2aa:return 2;case 0x4e2be:return 2;case 0x4e2c6:return 2;case 0x4e2d8:return 2;case 0x4e2e6:return 2;case 0x4e2f4:return 2;case 0x4e304:return 2;case 0x4e30c:return 2;case 0x4e32e:return 2;case 0x4e340:return 2;case 0x4e34c:return 2;case 0x4e39a:return 2;case 0x4e3a2:return 2;default:return 0;}}
int umk3_native_actions87_step(unsigned pc){if(pc<0x25d06||pc>0x4ed0a)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x25d06: { next=0x25d0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d0cu);
next=target;
slot=0;break;}
case 0x25d0c: { next=0x25d10;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=1;break;}
case 0x25d10: { next=0x25d12;
if(memcmp(g_rom+pc,"\x6a\x28",2))return 0;
next=((g_cpu.SR&8)==0)?0x25d3au:next;
slot=2;break;}
case 0x25d12: { next=0x25d18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\xb8",6))return 0;
uint32_t target=0x1c4b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d18u);
next=target;
slot=3;break;}
case 0x25d18: { next=0x25d1c;
if(memcmp(g_rom+pc,"\xc1\xfc\x60\x00",4))return 0;
uint32_t value=0x6000u & 0xffffu;
g_cpu.D[0]=(uint32_t)((int32_t)(int16_t)g_cpu.D[0]*(int32_t)(int16_t)value);
render_nz(g_cpu.D[0],4);
slot=4;break;}
case 0x25d1c: { next=0x25d1e;
if(memcmp(g_rom+pc,"\xd0\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=5;break;}
case 0x25d1e: { next=0x25d20;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x25d20: { next=0x25d26;
if(memcmp(g_rom+pc,"\x3a\x39\x00\xff\x01\x32",6))return 0;
uint32_t value=m68k_read16(0xff0132u);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=7;break;}
case 0x25d26: { next=0x25d28;
if(memcmp(g_rom+pc,"\x36\x05",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=8;break;}
case 0x25d28: { next=0x25d2c;
if(memcmp(g_rom+pc,"\x06\x45\x00\x28",4))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=9;break;}
case 0x25d2c: { next=0x25d30;
if(memcmp(g_rom+pc,"\x06\x43\x01\x18",4))return 0;
uint32_t b=0x118u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=10;break;}
case 0x25d30: { next=0x25d32;
if(memcmp(g_rom+pc,"\xba\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=11;break;}
case 0x25d32: { next=0x25d36;
if(memcmp(g_rom+pc,"\x6f\x00\x00\x46",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x25d7au:next;
slot=12;break;}
case 0x25d36: { next=0x25d3a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x26",4))return 0;
next=(1)?0x25d5eu:next;
slot=13;break;}
case 0x25d3a: { next=0x25d40;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc4\x66",6))return 0;
uint32_t target=0x1c466u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d40u);
next=target;
slot=14;break;}
case 0x25d40: { next=0x25d44;
if(memcmp(g_rom+pc,"\xc1\xfc\x60\x00",4))return 0;
uint32_t value=0x6000u & 0xffffu;
g_cpu.D[0]=(uint32_t)((int32_t)(int16_t)g_cpu.D[0]*(int32_t)(int16_t)value);
render_nz(g_cpu.D[0],4);
slot=15;break;}
case 0x25d44: { next=0x25d46;
if(memcmp(g_rom+pc,"\xd0\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=16;break;}
case 0x25d46: { next=0x25d48;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=17;break;}
case 0x25d48: { next=0x25d4e;
if(memcmp(g_rom+pc,"\x3a\x39\x00\xff\x01\x32",6))return 0;
uint32_t value=m68k_read16(0xff0132u);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=18;break;}
case 0x25d4e: { next=0x25d50;
if(memcmp(g_rom+pc,"\x36\x05",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=19;break;}
case 0x25d50: { next=0x25d54;
if(memcmp(g_rom+pc,"\x06\x43\x00\x28",4))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=20;break;}
case 0x25d54: { next=0x25d58;
if(memcmp(g_rom+pc,"\x06\x45\x01\x18",4))return 0;
uint32_t b=0x118u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=21;break;}
case 0x25d58: { next=0x25d5a;
if(memcmp(g_rom+pc,"\xba\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=22;break;}
case 0x25d5a: { next=0x25d5e;
if(memcmp(g_rom+pc,"\x6c\x00\x00\x1e",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x25d7au:next;
slot=23;break;}
case 0x25d5e: { next=0x25d62;
if(memcmp(g_rom+pc,"\xc7\xfc\x15\x55",4))return 0;
uint32_t value=0x1555u & 0xffffu;
g_cpu.D[3]=(uint32_t)((int32_t)(int16_t)g_cpu.D[3]*(int32_t)(int16_t)value);
render_nz(g_cpu.D[3],4);
slot=24;break;}
case 0x25d62: { next=0x25d64;
if(memcmp(g_rom+pc,"\xe9\x83",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<4;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[3]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=25;break;}
case 0x25d64: { next=0x25d66;
if(memcmp(g_rom+pc,"\x48\x43",2))return 0;
uint32_t value=g_cpu.D[3];
g_cpu.D[3]=(value>>16)|(value<<16);
render_nz(g_cpu.D[3],4);
slot=26;break;}
case 0x25d66: { next=0x25d6a;
if(memcmp(g_rom+pc,"\x31\x43\x00\x10",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=27;break;}
case 0x25d6a: { next=0x25d6e;
if(memcmp(g_rom+pc,"\x42\xad\x00\x52",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=28;break;}
case 0x25d6e: { next=0x25d74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d74u);
next=target;
slot=29;break;}
case 0x25d74: { next=0x25d7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x30",6))return 0;
uint32_t target=0x28b30u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25d7au);
next=target;
slot=30;break;}
case 0x25d7a: { next=0x25d7c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=31;break;}
case 0x26894: { next=0x2689a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x88",6))return 0;
uint32_t target=0x28088u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2689au);
next=target;
slot=32;break;}
case 0x2689a: { next=0x268a0;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=33;break;}
case 0x26a5a: { next=0x26a60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x92",6))return 0;
uint32_t target=0x28092u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26a60u);
next=target;
slot=34;break;}
case 0x26a60: { next=0x26a62;
if(memcmp(g_rom+pc,"\x7a\x00",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=35;break;}
case 0x26a62: { next=0x26a64;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=36;break;}
case 0x26a64: { next=0x26a6e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x5e\xa0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x25ea0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=37;break;}
case 0x26a6e: { next=0x26a74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x5f\xc0",6))return 0;
uint32_t target=0x25fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26a74u);
next=target;
slot=38;break;}
case 0x26a74: { next=0x26a78;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=39;break;}
case 0x26a78: { next=0x26a7c;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x26a7c: { next=0x26a7e;
if(memcmp(g_rom+pc,"\x60\x30",2))return 0;
next=(1)?0x26aaeu:next;
slot=41;break;}
case 0x277e8: { next=0x277ea;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=42;break;}
case 0x277ea: { next=0x277f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=43;break;}
case 0x277f0: { next=0x277f6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=44;break;}
case 0x277f6: { next=0x277fc;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x05\x00\x00",6))return 0;
uint32_t value=0x50000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=45;break;}
case 0x277fc: { next=0x27802;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=46;break;}
case 0x27802: { next=0x27808;
if(memcmp(g_rom+pc,"\x28\x3c\xff\xac\xff\xf0",6))return 0;
uint32_t value=0xffacfff0u & 0xffffffffu;
g_cpu.D[4]=value;
render_nz(value,4);
slot=47;break;}
case 0x27808: { next=0x2780e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=48;break;}
case 0x2780e: { next=0x27814;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x01",6))return 0;
uint32_t value=0x1u & 0xffffffffu;
g_cpu.A[2]=value;
slot=49;break;}
case 0x27814: { next=0x27818;
if(memcmp(g_rom+pc,"\x61\x00\x02\x82",4))return 0;
uint32_t target=0x27a98u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27818u);
next=target;
slot=50;break;}
case 0x27818: { next=0x2781e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=51;break;}
case 0x2781e: { next=0x27828;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x78\x34\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x27834u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=52;break;}
case 0x27828: { next=0x2782e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2782eu);
next=target;
slot=53;break;}
case 0x2782e: { next=0x27834;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=54;break;}
case 0x27834: { next=0x27838;
if(memcmp(g_rom+pc,"\x61\x00\x03\x9e",4))return 0;
uint32_t target=0x27bd4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27838u);
next=target;
slot=55;break;}
case 0x27838: { next=0x2783e;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xc4\xff\xf0",6))return 0;
uint32_t value=0xffc4fff0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=56;break;}
case 0x2783e: { next=0x27844;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x77\xc4",6))return 0;
uint32_t target=0x277c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x27844u);
next=target;
slot=57;break;}
case 0x27844: { next=0x2784a;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x23\x00\x48",6))return 0;
uint32_t value=0x23u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=58;break;}
case 0x2784a: { next=0x2784e;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=59;break;}
case 0x2784e: { next=0x27852;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x08",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<8))?0:4);
g_cpu.D[0]|=(1u<<8);
slot=60;break;}
case 0x27852: { next=0x27856;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=61;break;}
case 0x27856: { next=0x2785c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2785cu);
next=target;
slot=62;break;}
case 0x2785c: { next=0x27862;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x02\x7c\x90",6))return 0;
uint32_t value=0x27c90u & 0xffffffffu;
g_cpu.A[1]=value;
slot=63;break;}
case 0x27862: { next=0x27864;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=64;break;}
case 0x27864: { next=0x27868;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x27874u;
slot=65;break;}
case 0x27868: { next=0x2786a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=66;break;}
case 0x2786a: { next=0x2786e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=67;break;}
case 0x2786e: { next=0x27874;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=68;break;}
case 0x27874: { next=0x27878;
if(memcmp(g_rom+pc,"\x60\x00\x04\x0c",4))return 0;
next=(1)?0x27c82u:next;
slot=69;break;}
case 0x28092: { next=0x28094;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=70;break;}
case 0x28094: { next=0x28098;
if(memcmp(g_rom+pc,"\x4e\xba\x00\x76",4))return 0;
uint32_t target=0x2810cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28098u);
next=target;
slot=71;break;}
case 0x4ce56: { next=0x4ce5a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ce66u;
slot=72;break;}
case 0x4ce5a: { next=0x4ce5c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=73;break;}
case 0x4ce5c: { next=0x4ce60;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=74;break;}
case 0x4ce60: { next=0x4ce66;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=75;break;}
case 0x4ce66: { next=0x4ce68;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=76;break;}
case 0x4ce68: { next=0x4ce6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce6eu);
next=target;
slot=77;break;}
case 0x4ce6e: { next=0x4ce74;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x05\x00\x03",6))return 0;
uint32_t value=0x50003u & 0xffffffffu;
g_cpu.A[1]=value;
slot=78;break;}
case 0x4ce74: { next=0x4ce78;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4ce84u;
slot=79;break;}
case 0x4ce78: { next=0x4ce7a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=80;break;}
case 0x4ce7a: { next=0x4ce7e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=81;break;}
case 0x4ce7e: { next=0x4ce84;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x62",6))return 0;
next=0x1bf62u;
slot=82;break;}
case 0x4ce84: { next=0x4ce86;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=83;break;}
case 0x4ce86: { next=0x4ce8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ce8cu);
next=target;
slot=84;break;}
case 0x4e134: { next=0x4e138;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e144u;
slot=85;break;}
case 0x4e138: { next=0x4e13a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=86;break;}
case 0x4e13a: { next=0x4e13e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=87;break;}
case 0x4e13e: { next=0x4e144;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=88;break;}
case 0x4e144: { next=0x4e148;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=89;break;}
case 0x4e148: { next=0x4e14c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=90;break;}
case 0x4e14c: { next=0x4e152;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e152u);
next=target;
slot=91;break;}
case 0x4e152: { next=0x4e154;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=92;break;}
case 0x4e154: { next=0x4e156;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=93;break;}
case 0x4e156: { next=0x4e15c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e15cu);
next=target;
slot=94;break;}
case 0x4e15c: { next=0x4e164;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=95;break;}
case 0x4e164: { next=0x4e16a;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x21\x00\x48",6))return 0;
uint32_t value=0x21u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=96;break;}
case 0x4e16a: { next=0x4e16c;
if(memcmp(g_rom+pc,"\x2e\x17",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=97;break;}
case 0x4e16c: { next=0x4e172;
if(memcmp(g_rom+pc,"\x31\x76\x78\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=98;break;}
case 0x4e172: { next=0x4e174;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=99;break;}
case 0x4e174: { next=0x4e17a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e17au);
next=target;
slot=100;break;}
case 0x4e17a: { next=0x4e17e;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=101;break;}
case 0x4e17e: { next=0x4e180;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=102;break;}
case 0x4e180: { next=0x4e182;
if(memcmp(g_rom+pc,"\x22\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=103;break;}
case 0x4e182: { next=0x4e188;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e188u);
next=target;
slot=104;break;}
case 0x4e188: { next=0x4e18c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=105;break;}
case 0x4e18c: { next=0x4e192;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e192u);
next=target;
slot=106;break;}
case 0x4e192: { next=0x4e196;
if(memcmp(g_rom+pc,"\x61\x00\x01\x3e",4))return 0;
uint32_t target=0x4e2d2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e196u);
next=target;
slot=107;break;}
case 0x4e196: { next=0x4e19a;
if(memcmp(g_rom+pc,"\x61\x00\x01\x3a",4))return 0;
uint32_t target=0x4e2d2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e19au);
next=target;
slot=108;break;}
case 0x4e19a: { next=0x4e1a0;
if(memcmp(g_rom+pc,"\x35\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=109;break;}
case 0x4e1a0: { next=0x4e1a4;
if(memcmp(g_rom+pc,"\x61\x00\x01\x30",4))return 0;
uint32_t target=0x4e2d2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e1a4u);
next=target;
slot=110;break;}
case 0x4e1a4: { next=0x4e1a6;
if(memcmp(g_rom+pc,"\x20\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=111;break;}
case 0x4e1a6: { next=0x4e1aa;
if(memcmp(g_rom+pc,"\x66\x00\xff\xf8",4))return 0;
next=((g_cpu.SR&4)==0)?0x4e1a0u:next;
slot=112;break;}
case 0x4e1aa: { next=0x4e1ac;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=113;break;}
case 0x4e1ac: { next=0x4e1b0;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x5c",4))return 0;
uint32_t target=0x4ed0au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e1b0u);
next=target;
slot=114;break;}
case 0x4e1b0: { next=0x4e1b6;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x00",6))return 0;
uint32_t value=0x100u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=115;break;}
case 0x4e1b6: { next=0x4e1c0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe1\xe6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e1e6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=116;break;}
case 0x4e1c0: { next=0x4e1c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e1c6u);
next=target;
slot=117;break;}
case 0x4e1c6: { next=0x4e1cc;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x28\x08\x28",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (40)),(uint32_t)(value));
render_nz(value,4);
slot=118;break;}
case 0x4e1cc: { next=0x4e1d2;
if(memcmp(g_rom+pc,"\x2d\xad\x00\x2e\x08\x2e",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (46)),(uint32_t)(value));
render_nz(value,4);
slot=119;break;}
case 0x4e1d2: { next=0x4e1d8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x00\x90",6))return 0;
uint32_t value=0x90u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=120;break;}
case 0x4e1d8: { next=0x4e1de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e1deu);
next=target;
slot=121;break;}
case 0x4e1de: { next=0x4e1e2;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xca",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e1e2u);
next=target;
slot=122;break;}
case 0x4e1e2: { next=0x4e1e6;
if(memcmp(g_rom+pc,"\x60\x00\x0b\x1a",4))return 0;
next=(1)?0x4ecfeu:next;
slot=123;break;}
case 0x4e1e6: { next=0x4e1e8;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=124;break;}
case 0x4e1e8: { next=0x4e1ea;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=125;break;}
case 0x4e1ea: { next=0x4e1f0;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x06\x00\x00",6))return 0;
uint32_t value=0x60000u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=126;break;}
case 0x4e1f0: { next=0x4e1f6;
if(memcmp(g_rom+pc,"\x26\x7c\xff\xff\x80\x00",6))return 0;
uint32_t value=0xffff8000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=127;break;}
case 0x4e1f6: { next=0x4e1fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x70",6))return 0;
uint32_t target=0x29170u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e1fcu);
next=target;
slot=128;break;}
case 0x4e1fc: { next=0x4e1fe;
if(memcmp(g_rom+pc,"\x65\x08",2))return 0;
next=((g_cpu.SR&1)!=0)?0x4e206u:next;
slot=129;break;}
case 0x4e206: { next=0x4e20a;
if(memcmp(g_rom+pc,"\x21\x45\x00\x08",4))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=130;break;}
case 0x4e20a: { next=0x4e20c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=131;break;}
case 0x4e20c: { next=0x4e212;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e212u);
next=target;
slot=132;break;}
case 0x4e212: { next=0x4e218;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf9\x00\x00",6))return 0;
uint32_t value=0xfff90000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=133;break;}
case 0x4e218: { next=0x4e21c;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=134;break;}
case 0x4e21c: { next=0x4e220;
if(memcmp(g_rom+pc,"\x61\x00\x00\xe2",4))return 0;
uint32_t target=0x4e300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e220u);
next=target;
slot=135;break;}
case 0x4e220: { next=0x4e224;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=136;break;}
case 0x4e224: { next=0x4e226;
if(memcmp(g_rom+pc,"\xd0\x8b",2))return 0;
uint32_t b=g_cpu.A[3] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=137;break;}
case 0x4e226: { next=0x4e22a;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=138;break;}
case 0x4e22a: { next=0x4e22e;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=139;break;}
case 0x4e22e: { next=0x4e234;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x40\x00",6))return 0;
uint32_t b=0x4000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=140;break;}
case 0x4e234: { next=0x4e238;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=141;break;}
case 0x4e238: { next=0x4e23c;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&8)!=0)?0x4e21cu:next;
slot=142;break;}
case 0x4e23c: { next=0x4e242;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[3]=value;
slot=143;break;}
case 0x4e242: { next=0x4e246;
if(memcmp(g_rom+pc,"\x61\x00\x00\xbc",4))return 0;
uint32_t target=0x4e300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e246u);
next=target;
slot=144;break;}
case 0x4e246: { next=0x4e24a;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=145;break;}
case 0x4e24a: { next=0x4e24c;
if(memcmp(g_rom+pc,"\xd0\x8b",2))return 0;
uint32_t b=g_cpu.A[3] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=146;break;}
case 0x4e24c: { next=0x4e250;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=147;break;}
case 0x4e250: { next=0x4e254;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=148;break;}
case 0x4e254: { next=0x4e25a;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x80\x00",6))return 0;
uint32_t b=0x8000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=149;break;}
case 0x4e25a: { next=0x4e25e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=150;break;}
case 0x4e25e: { next=0x4e260;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=151;break;}
case 0x4e260: { next=0x4e262;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=152;break;}
case 0x4e262: { next=0x4e266;
if(memcmp(g_rom+pc,"\x66\x00\xff\xde",4))return 0;
next=((g_cpu.SR&4)==0)?0x4e242u:next;
slot=153;break;}
case 0x4e266: { next=0x4e26c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e26cu);
next=target;
slot=154;break;}
case 0x4e26c: { next=0x4e270;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=155;break;}
case 0x4e270: { next=0x4e274;
if(memcmp(g_rom+pc,"\x36\x2a\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (16)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=156;break;}
case 0x4e274: { next=0x4e27a;
if(memcmp(g_rom+pc,"\x3a\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=157;break;}
case 0x4e27a: { next=0x4e27e;
if(memcmp(g_rom+pc,"\x04\x45\x00\x58",4))return 0;
uint32_t b=0x58u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=158;break;}
case 0x4e27e: { next=0x4e282;
if(memcmp(g_rom+pc,"\x32\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=159;break;}
case 0x4e282: { next=0x4e286;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=160;break;}
case 0x4e286: { next=0x4e288;
if(memcmp(g_rom+pc,"\x96\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=161;break;}
case 0x4e288: { next=0x4e28a;
if(memcmp(g_rom+pc,"\x9a\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
slot=162;break;}
case 0x4e28a: { next=0x4e28c;
if(memcmp(g_rom+pc,"\x48\x43",2))return 0;
uint32_t value=g_cpu.D[3];
g_cpu.D[3]=(value>>16)|(value<<16);
render_nz(g_cpu.D[3],4);
slot=163;break;}
case 0x4e28c: { next=0x4e28e;
if(memcmp(g_rom+pc,"\x42\x43",2))return 0;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=164;break;}
case 0x4e28e: { next=0x4e290;
if(memcmp(g_rom+pc,"\x48\x45",2))return 0;
uint32_t value=g_cpu.D[5];
g_cpu.D[5]=(value>>16)|(value<<16);
render_nz(g_cpu.D[5],4);
slot=165;break;}
case 0x4e290: { next=0x4e292;
if(memcmp(g_rom+pc,"\x42\x45",2))return 0;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=166;break;}
case 0x4e292: { next=0x4e294;
if(memcmp(g_rom+pc,"\xe8\x83",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<4;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[3]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=167;break;}
case 0x4e294: { next=0x4e296;
if(memcmp(g_rom+pc,"\xe8\x85",2))return 0;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<4;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[5]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=168;break;}
case 0x4e296: { next=0x4e29a;
if(memcmp(g_rom+pc,"\x21\x43\x00\x08",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=169;break;}
case 0x4e29a: { next=0x4e29e;
if(memcmp(g_rom+pc,"\x21\x45\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=170;break;}
case 0x4e29e: { next=0x4e2a0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=171;break;}
case 0x4e2a0: { next=0x4e2a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2a6u);
next=target;
slot=172;break;}
case 0x4e2a6: { next=0x4e2aa;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=173;break;}
case 0x4e2aa: { next=0x4e2ac;
if(memcmp(g_rom+pc,"\x61\x54",2))return 0;
uint32_t target=0x4e300u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2acu);
next=target;
slot=174;break;}
case 0x4e2ac: { next=0x4e2ae;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=175;break;}
case 0x4e2ae: { next=0x4e2b0;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=176;break;}
case 0x4e2b0: { next=0x4e2b4;
if(memcmp(g_rom+pc,"\x66\x00\xff\xf8",4))return 0;
next=((g_cpu.SR&4)==0)?0x4e2aau:next;
slot=177;break;}
case 0x4e2b4: { next=0x4e2be;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe3\x28\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e328u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=178;break;}
case 0x4e2be: { next=0x4e2c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2c4u);
next=target;
slot=179;break;}
case 0x4e2c4: { next=0x4e2c6;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=180;break;}
case 0x4e2c6: { next=0x4e2cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2ccu);
next=target;
slot=181;break;}
case 0x4e2cc: { next=0x4e2d2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=182;break;}
case 0x4e2d2: { next=0x4e2d6;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=183;break;}
case 0x4e2d6: { next=0x4e2d8;
if(memcmp(g_rom+pc,"\x29\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=184;break;}
case 0x4e2d8: { next=0x4e2de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2deu);
next=target;
slot=185;break;}
case 0x4e2de: { next=0x4e2e2;
if(memcmp(g_rom+pc,"\x48\xe7\x00\xc0",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[1]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=186;break;}
case 0x4e2e2: { next=0x4e2e4;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=187;break;}
case 0x4e2e4: { next=0x4e2e6;
if(memcmp(g_rom+pc,"\x22\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[1]=value;
slot=188;break;}
case 0x4e2e6: { next=0x4e2ec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2ecu);
next=target;
slot=189;break;}
case 0x4e2ec: { next=0x4e2ee;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=190;break;}
case 0x4e2ee: { next=0x4e2f2;
if(memcmp(g_rom+pc,"\x4c\xdf\x03\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=191;break;}
case 0x4e2f2: { next=0x4e2f4;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=192;break;}
case 0x4e2f4: { next=0x4e2fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e2fau);
next=target;
slot=193;break;}
case 0x4e2fa: { next=0x4e2fc;
if(memcmp(g_rom+pc,"\x20\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=194;break;}
case 0x4e2fc: { next=0x4e300;
if(memcmp(g_rom+pc,"\x4e\xf6\x08\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0));
slot=195;break;}
case 0x4e300: { next=0x4e304;
if(memcmp(g_rom+pc,"\x4c\xdf\x04\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=196;break;}
case 0x4e304: { next=0x4e30a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e30au);
next=target;
slot=197;break;}
case 0x4e30a: { next=0x4e30c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=198;break;}
case 0x4e30c: { next=0x4e312;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e312u);
next=target;
slot=199;break;}
case 0x4e312: { next=0x4e314;
if(memcmp(g_rom+pc,"\x4e\xd2",2))return 0;
next=(uint32_t)(g_cpu.A[2] + (0));
slot=200;break;}
case 0x4e328: { next=0x4e32e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x04\xe3\xca",6))return 0;
uint32_t value=0x4e3cau & 0xffffffffu;
g_cpu.A[1]=value;
slot=201;break;}
case 0x4e32e: { next=0x4e334;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\xde\xa8",6))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e334u);
next=target;
slot=202;break;}
case 0x4e334: { next=0x4e336;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=203;break;}
case 0x4e336: { next=0x4e340;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xe3\x4a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4e34au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=204;break;}
case 0x4e340: { next=0x4e346;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e346u);
next=target;
slot=205;break;}
case 0x4e346: { next=0x4e34a;
if(memcmp(g_rom+pc,"\x60\x00\x09\xbc",4))return 0;
next=(1)?0x4ed04u:next;
slot=206;break;}
case 0x4e34a: { next=0x4e34c;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=207;break;}
case 0x4e34c: { next=0x4e352;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e352u);
next=target;
slot=208;break;}
case 0x4e352: { next=0x4e354;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=209;break;}
case 0x4e354: { next=0x4e358;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e364u;
slot=210;break;}
case 0x4e358: { next=0x4e35a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=211;break;}
case 0x4e35a: { next=0x4e35e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=212;break;}
case 0x4e35e: { next=0x4e364;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=213;break;}
case 0x4e364: { next=0x4e366;
if(memcmp(g_rom+pc,"\x24\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[2]=value;
slot=214;break;}
case 0x4e366: { next=0x4e36a;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=215;break;}
case 0x4e36a: { next=0x4e36c;
if(memcmp(g_rom+pc,"\x22\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[1]=value;
slot=216;break;}
case 0x4e36c: { next=0x4e36e;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=217;break;}
case 0x4e36e: { next=0x4e372;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e37eu;
slot=218;break;}
case 0x4e372: { next=0x4e374;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=219;break;}
case 0x4e374: { next=0x4e378;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=220;break;}
case 0x4e378: { next=0x4e37e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=221;break;}
case 0x4e37e: { next=0x4e380;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=222;break;}
case 0x4e380: { next=0x4e382;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=223;break;}
case 0x4e382: { next=0x4e386;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&4)==0)?0x4e36au:next;
slot=224;break;}
case 0x4e386: { next=0x4e388;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=225;break;}
case 0x4e388: { next=0x4e38c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e398u;
slot=226;break;}
case 0x4e38c: { next=0x4e38e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=227;break;}
case 0x4e38e: { next=0x4e392;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=228;break;}
case 0x4e392: { next=0x4e398;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=229;break;}
case 0x4e398: { next=0x4e39a;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=230;break;}
case 0x4e39a: { next=0x4e3a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e3a0u);
next=target;
slot=231;break;}
case 0x4e3a0: { next=0x4e3a2;
if(memcmp(g_rom+pc,"\x70\x21",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x21;
render_nz(g_cpu.D[0],4);
slot=232;break;}
case 0x4e3a2: { next=0x4e3a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4e3a8u);
next=target;
slot=233;break;}
case 0x4e3a8: { next=0x4e3aa;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=234;break;}
case 0x4e3aa: { next=0x4e3ae;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4e3bau;
slot=235;break;}
case 0x4e3ae: { next=0x4e3b0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=236;break;}
case 0x4e3b0: { next=0x4e3b4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=237;break;}
case 0x4e3b4: { next=0x4e3ba;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=238;break;}
case 0x4e422: { next=0x4e424;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=239;break;}
case 0x4e424: { next=0x4e428;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=240;break;}
case 0x4e428: { next=0x4e42e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x00\xae\x2a",6))return 0;
next=0xae2au;
slot=241;break;}
case 0x4ed0a: { next=0x4ed10;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x81\xa4",6))return 0;
next=0x281a4u;
slot=242;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions87_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions87_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions87_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
