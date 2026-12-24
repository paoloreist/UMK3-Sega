/* AUTO-GENERATED static C. See generate_skill57.py and SKILL57_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_skill57_instructions;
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

static const unsigned pcs[]={0x1ee2e,0x1ee34,0x1ee3a,0x1ee3e,0x1ee42,0x1ee48,0x1ee4c,0x1ee52,0x1ee56,0x1ee5c,0x1ee60,0x1ee62,0x1ee68,0x1ee6a,0x1ee70,0x1ee72,0x1ee76,0x1ee7a,0x1ee80,0x1f106,0x1f5b6,0x1f5bc,0x1f5c0,0x1f5c6,0x1f5ca,0x1f5ce,0x1f5d4,0x1f5da,0x1f5de,0x1f5e2,0x1f5e8,0x1f5ee,0x1f5f2,0x1f5f6,0x1ffd0,0x1ffd6,0x1ffda,0x1ffe0,0x1ffe6,0x1ffea,0x1ffee,0x1fff2,0x1fff6,0x1fffc,0x20000,0x20006,0x2000a,0x20026,0x2002c,0x20030,0x20038,0x2003c,0x20040,0x20048,0x2004c,0x2007a,0x20080,0x20102,0x20108,0x2010c,0x20110,0x20116,0x2011a,0x2011e,0x20232,0x20238,0x2023c,0x20240,0x20246,0x2024c,0x20250,0x20254,0x20284,0x2028a,0x2028e,0x20292,0x20298,0x2029e,0x202a2,0x202a6,0x202ac,0x202b2,0x202b6,0x202ba,0x202be,0x202c4,0x202ca,0x202d0,0x202d4,0x202d8,0x202dc,0x202e2,0x202e6,0x202ea,0x202f0,0x202f6,0x202fa,0x202fe,0x20302,0x20308,0x2030c,0x20310,0x20314,0x20318,0x2031c,0x20320,0x20326,0x2032a,0x2032e,0x20334,0x2033a,0x2033e,0x20342,0x20346,0x2034c,0x20350,0x20354,0x20386,0x2038c,0x20392,0x20396,0x2039a,0x203a0,0x203a6,0x203aa,0x203ae,0x203b4,0x203b8,0x203bc,0x203c0,0x203c6,0x203cc,0x203d0,0x203d4,0x20828,0x2082c,0x20830,0x20834,0x2083a,0x2083e,0x20b0e,0x20b14,0x20b1a,0x20b20,0x20b24,0x20b2a,0x20b30,0x20b34,0x20b38,0x20b3e,0x20b42,0x20b46,0x20b4c,0x20b50,0x20b54,0x20b58,0x20b5c,0x20b62,0x20b68,0x20b6c,0x20b70,0x20b76,0x20b7a,0x20b7e,0x21694,0x2169a,0x216a0,0x216a6,0x216aa,0x2187e,0x21880,0x21882,0x21888,0x2188e,0x21892,0x21894,0x21896,0x2189c,0x218a2,0x218a6,0x218ac,0x218b0,0x218b4,0x218ba,0x218be,0x218c2,0x21a7a,0x21a80,0x21a86,0x21a8a,0x21a8c,0x21a92,0x21a98,0x21a9e,0x21aa2,0x21aa6,0x21aaa,0x21aac,0x21aae,0x21ac2,0x21ac8,0x21ace,0x21ad2,0x21ad8,0x21ade,0x21ae4,0x21aea,0x21af0,0x21af6,0x21afa,0x21b00,0x21b04,0x21b1c,0x21b22,0x21b24,0x21b28,0x21b2a,0x21b2e,0x21b30,0x21b34,0x21b38,0x21b3e,0x21b42,0x21b78,0x21b7e,0x21b84,0x21b90,0x21b92,0x21b94,0x21bb8,0x21bbe,0x21bc4,0x21bc8,0x21bce,0x21bd4,0x21bda,0x21bde,0x21be4,0x21be8,0x21c02,0x21c08,0x21c0e,0x21c14,0x21c18,0x21c1c,0x21c1e,0x21c24,0x21c28,0x21c2e,0x21c34,0x21c38,0x21c3e,0x21c44,0x21c48,0x21c4a,0x21c4c,0x21c4e,0x21c54,0x21c5a,0x21c60,0x21c64,0x21c6a,0x21c70,0x21c72,0x21c78,0x21c7e,0x21c98,0x21c9e,0x21ca4,0x21caa,0x21cae,0x21cb0,0x21cb2,0x21cb8,0x21cba,0x21cbe,0x21cc0,0x21cc4,0x21cc8,0x21cce,0x21cd0,0x21cd4,0x21cd6,0x21cda,0x21cde,0x21d3e,0x21d44,0x21d4a,0x21d4e,0x21d50,0x21d56,0x21d5c,0x21d60,0x21d62,0x21d68,0x21d6e,0x21d72,0x21d74,0x21d7a,0x21d7e,0x21d80,0x21d86,0x21d8c,0x21d90,0x21d94,0x21d9a,0x21d9e,0x21da2,0x21da8,0x21dac,0x21db0,0x21db2,0x21db4,0x21db8,0x21dbc,0x21dbe,0x21dc4,0x21dc8,0x21dce,0x21dd2,0x21dd6,0x21dda,0x21de0,0x21de6,0x21dea,0x21dee,0x21df4,0x21dfa,0x21dfe,0x21e02,0x21e06,0x21e0c,0x21e10,0x21e14,0x21e30,0x21e34,0x21e38,0x21e3a,0x21e3e,0x21e40,0x21e46,0x21e4c,0x21e4e,0x21e54,0x21e56,0x21e5c,0x21e5e,0x21e64,0x21e66,0x21e6a,0x21e6e,0x21e72,0x21e76,0x21e78,0x21e7e,0x21e82,0x21e86,0x28ca8,0x28cac,0x28e4c,0x28e50,0x28e54,0x28e58,0x28e5e,0x28e62};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_skill57_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1ee2e:return 2;case 0x1ee6a:return 2;case 0x1f5b6:return 2;case 0x1f5c0:return 2;case 0x1f5d4:return 2;case 0x1f5e8:return 2;case 0x1ffd0:return 2;case 0x1ffe0:return 2;case 0x20000:return 2;case 0x20102:return 2;case 0x20110:return 2;case 0x20232:return 2;case 0x20246:return 2;case 0x20284:return 2;case 0x20298:return 2;case 0x202ac:return 2;case 0x202ca:return 2;case 0x202dc:return 2;case 0x202f0:return 2;case 0x20302:return 2;case 0x20320:return 2;case 0x20334:return 2;case 0x20346:return 2;case 0x2038c:return 2;case 0x203a0:return 2;case 0x203ae:return 2;case 0x203c6:return 2;case 0x20828:return 2;case 0x20834:return 2;case 0x20b14:return 2;case 0x20b24:return 2;case 0x20b38:return 2;case 0x20b46:return 2;case 0x20b62:return 2;case 0x20b70:return 2;case 0x2169a:return 2;case 0x21888:return 2;case 0x2189c:return 2;case 0x218a6:return 2;case 0x218b4:return 2;case 0x21a80:return 2;case 0x21a98:return 2;case 0x21ac8:return 2;case 0x21aea:return 2;case 0x21afa:return 2;case 0x21b38:return 2;case 0x21bce:return 2;case 0x21c08:return 2;case 0x21c54:return 2;case 0x21c9e:return 2;case 0x21cb2:return 2;case 0x21cc8:return 2;case 0x21d3e:return 2;case 0x21d50:return 2;case 0x21d62:return 2;case 0x21d74:return 2;case 0x21d86:return 2;case 0x21d94:return 2;case 0x21de0:return 2;case 0x21df4:return 2;case 0x21e06:return 2;case 0x21e40:return 2;case 0x21e78:return 2;case 0x28e58:return 2;case 0x28e62:return 3;default:return 0;}}
int umk3_native_skill57_step(unsigned pc){if(pc<0x1ee2e||pc>0x28e62)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1ee2e: { next=0x1ee34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ee34u);
next=target;
slot=0;break;}
case 0x1ee34: { next=0x1ee3a;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x50",6))return 0;
uint32_t b=0x50u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=1;break;}
case 0x1ee3a: { next=0x1ee3e;
if(memcmp(g_rom+pc,"\x62\x00\x00\x98",4))return 0;
next=((g_cpu.SR&5)==0)?0x1eed4u:next;
slot=2;break;}
case 0x1ee3e: { next=0x1ee42;
if(memcmp(g_rom+pc,"\x67\x00\x30\x74",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=3;break;}
case 0x1ee42: { next=0x1ee48;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x10",6))return 0;
uint32_t value=m68k_read16(0xfff510u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=4;break;}
case 0x1ee48: { next=0x1ee4c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x8a",4))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=5;break;}
case 0x1ee4c: { next=0x1ee52;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x00\x1a",6))return 0;
uint32_t value=m68k_read16(0xff001au);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=6;break;}
case 0x1ee52: { next=0x1ee56;
if(memcmp(g_rom+pc,"\x66\x00\x00\x80",4))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=7;break;}
case 0x1ee56: { next=0x1ee5c;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x1e",6))return 0;
uint32_t value=m68k_read16(0xfff51eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=8;break;}
case 0x1ee5c: { next=0x1ee60;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=9;break;}
case 0x1ee60: { next=0x1ee62;
if(memcmp(g_rom+pc,"\x66\x72",2))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=10;break;}
case 0x1ee62: { next=0x1ee68;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf4\xfe",6))return 0;
uint32_t value=m68k_read16(0xfff4feu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=11;break;}
case 0x1ee68: { next=0x1ee6a;
if(memcmp(g_rom+pc,"\x66\x6a",2))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=12;break;}
case 0x1ee6a: { next=0x1ee70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ee70u);
next=target;
slot=13;break;}
case 0x1ee70: { next=0x1ee72;
if(memcmp(g_rom+pc,"\x65\x62",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=14;break;}
case 0x1ee72: { next=0x1ee76;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=15;break;}
case 0x1ee76: { next=0x1ee7a;
if(memcmp(g_rom+pc,"\x20\x36\x08\x1c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (28)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=16;break;}
case 0x1ee7a: { next=0x1ee80;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x02\x85\x00",6))return 0;
uint32_t b=0x28500u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=17;break;}
case 0x1ee80: { next=0x1ee82;
if(memcmp(g_rom+pc,"\x66\x52",2))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=18;break;}
case 0x1f106: { next=0x1f10a;
if(memcmp(g_rom+pc,"\x60\x00\x2d\xa6",4))return 0;
next=(1)?0x21eaeu:next;
slot=19;break;}
case 0x1f5b6: { next=0x1f5bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f5bcu);
next=target;
slot=20;break;}
case 0x1f5bc: { next=0x1f5c0;
if(memcmp(g_rom+pc,"\x65\x00\x28\xf6",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=21;break;}
case 0x1f5c0: { next=0x1f5c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f5c6u);
next=target;
slot=22;break;}
case 0x1f5c6: { next=0x1f5ca;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x04",4))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=23;break;}
case 0x1f5ca: { next=0x1f5ce;
if(memcmp(g_rom+pc,"\x6e\x00\x28\xe8",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x21eb4u:next;
slot=24;break;}
case 0x1f5ce: { next=0x1f5d4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x14",6))return 0;
uint32_t value=0xfff614u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=25;break;}
case 0x1f5d4: { next=0x1f5da;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f5dau);
next=target;
slot=26;break;}
case 0x1f5da: { next=0x1f5de;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=27;break;}
case 0x1f5de: { next=0x1f5e2;
if(memcmp(g_rom+pc,"\x65\x00\x28\xd4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=28;break;}
case 0x1f5e2: { next=0x1f5e8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x18",6))return 0;
uint32_t value=0xfff618u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=29;break;}
case 0x1f5e8: { next=0x1f5ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f5eeu);
next=target;
slot=30;break;}
case 0x1f5ee: { next=0x1f5f2;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x78",4))return 0;
uint32_t b=0x78u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=31;break;}
case 0x1f5f2: { next=0x1f5f6;
if(memcmp(g_rom+pc,"\x65\x00\x28\xc0",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=32;break;}
case 0x1f5f6: { next=0x1f5fa;
if(memcmp(g_rom+pc,"\x60\x00\x28\xb6",4))return 0;
next=(1)?0x21eaeu:next;
slot=33;break;}
case 0x1ffd0: { next=0x1ffd6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x00\xb6",6))return 0;
uint32_t target=0x200b6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ffd6u);
next=target;
slot=34;break;}
case 0x1ffd6: { next=0x1ffda;
if(memcmp(g_rom+pc,"\x64\x00\x1e\xdc",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=35;break;}
case 0x1ffda: { next=0x1ffe0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xe0",6))return 0;
uint32_t value=0xfff5e0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=36;break;}
case 0x1ffe0: { next=0x1ffe6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ffe6u);
next=target;
slot=37;break;}
case 0x1ffe6: { next=0x1ffea;
if(memcmp(g_rom+pc,"\x0c\x41\x00\xa0",4))return 0;
uint32_t b=0xa0u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=38;break;}
case 0x1ffea: { next=0x1ffee;
if(memcmp(g_rom+pc,"\x65\x00\x1e\xc8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=39;break;}
case 0x1ffee: { next=0x1fff2;
if(memcmp(g_rom+pc,"\x60\x00\x1e\xbe",4))return 0;
next=(1)?0x21eaeu:next;
slot=40;break;}
case 0x1fff2: { next=0x1fff6;
if(memcmp(g_rom+pc,"\x20\x36\x58\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=41;break;}
case 0x1fff6: { next=0x1fffc;
if(memcmp(g_rom+pc,"\x0c\x76\x00\x2b\x08\x6c",6))return 0;
uint32_t b=0x2bu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (108)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=42;break;}
case 0x1fffc: { next=0x20000;
if(memcmp(g_rom+pc,"\x67\x00\x1e\xb6",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=43;break;}
case 0x20000: { next=0x20006;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20006u);
next=target;
slot=44;break;}
case 0x20006: { next=0x2000a;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=45;break;}
case 0x2000a: { next=0x2000e;
if(memcmp(g_rom+pc,"\x6e\x00\x1e\xa8",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x21eb4u:next;
slot=46;break;}
case 0x20026: { next=0x2002c;
if(memcmp(g_rom+pc,"\xba\xb9\x00\xff\xf2\x20",6))return 0;
uint32_t b=m68k_read32(0xfff220u);
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=47;break;}
case 0x2002c: { next=0x20030;
if(memcmp(g_rom+pc,"\x66\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)==0)?0x20040u:next;
slot=48;break;}
case 0x20030: { next=0x20038;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=49;break;}
case 0x20038: { next=0x2003c;
if(memcmp(g_rom+pc,"\x67\x00\x1e\x74",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eaeu:next;
slot=50;break;}
case 0x2003c: { next=0x20040;
if(memcmp(g_rom+pc,"\x60\x00\x1e\x76",4))return 0;
next=(1)?0x21eb4u:next;
slot=51;break;}
case 0x20040: { next=0x20048;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=52;break;}
case 0x20048: { next=0x2004c;
if(memcmp(g_rom+pc,"\x67\x00\x1e\x64",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eaeu:next;
slot=53;break;}
case 0x2004c: { next=0x20050;
if(memcmp(g_rom+pc,"\x60\x00\x1e\x66",4))return 0;
next=(1)?0x21eb4u:next;
slot=54;break;}
case 0x2007a: { next=0x20080;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x0c",6))return 0;
uint32_t value=0xfff60cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=55;break;}
case 0x20080: { next=0x20084;
if(memcmp(g_rom+pc,"\x60\x00\x00\x08",4))return 0;
next=(1)?0x2008au:next;
slot=56;break;}
case 0x20102: { next=0x20108;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20108u);
next=target;
slot=57;break;}
case 0x20108: { next=0x2010c;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=58;break;}
case 0x2010c: { next=0x20110;
if(memcmp(g_rom+pc,"\x6a\x00\x1d\xa6",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=59;break;}
case 0x20110: { next=0x20116;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20116u);
next=target;
slot=60;break;}
case 0x20116: { next=0x2011a;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x22",4))return 0;
uint32_t b=0x622u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=61;break;}
case 0x2011a: { next=0x2011e;
if(memcmp(g_rom+pc,"\x67\x00\x1d\x98",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=62;break;}
case 0x2011e: { next=0x20122;
if(memcmp(g_rom+pc,"\x60\x00\x1d\x8e",4))return 0;
next=(1)?0x21eaeu:next;
slot=63;break;}
case 0x20232: { next=0x20238;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20238u);
next=target;
slot=64;break;}
case 0x20238: { next=0x2023c;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x04",4))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=65;break;}
case 0x2023c: { next=0x20240;
if(memcmp(g_rom+pc,"\x6e\x00\x1c\x76",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x21eb4u:next;
slot=66;break;}
case 0x20240: { next=0x20246;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x04",6))return 0;
uint32_t value=0xfff604u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=67;break;}
case 0x20246: { next=0x2024c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2024cu);
next=target;
slot=68;break;}
case 0x2024c: { next=0x20250;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=69;break;}
case 0x20250: { next=0x20254;
if(memcmp(g_rom+pc,"\x65\x00\x1c\x62",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=70;break;}
case 0x20254: { next=0x20258;
if(memcmp(g_rom+pc,"\x60\x00\x1c\x58",4))return 0;
next=(1)?0x21eaeu:next;
slot=71;break;}
case 0x20284: { next=0x2028a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2028au);
next=target;
slot=72;break;}
case 0x2028a: { next=0x2028e;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=73;break;}
case 0x2028e: { next=0x20292;
if(memcmp(g_rom+pc,"\x6a\x00\x1c\x24",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=74;break;}
case 0x20292: { next=0x20298;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf0",6))return 0;
uint32_t value=0xfff5f0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=75;break;}
case 0x20298: { next=0x2029e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2029eu);
next=target;
slot=76;break;}
case 0x2029e: { next=0x202a2;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=77;break;}
case 0x202a2: { next=0x202a6;
if(memcmp(g_rom+pc,"\x65\x00\x1c\x10",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=78;break;}
case 0x202a6: { next=0x202ac;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf4",6))return 0;
uint32_t value=0xfff5f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=79;break;}
case 0x202ac: { next=0x202b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x202b2u);
next=target;
slot=80;break;}
case 0x202b2: { next=0x202b6;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=81;break;}
case 0x202b6: { next=0x202ba;
if(memcmp(g_rom+pc,"\x65\x00\x1b\xfc",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=82;break;}
case 0x202ba: { next=0x202be;
if(memcmp(g_rom+pc,"\x60\x00\x1b\xf2",4))return 0;
next=(1)?0x21eaeu:next;
slot=83;break;}
case 0x202be: { next=0x202c4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x8d\xfc",6))return 0;
next=0x28dfcu;
slot=84;break;}
case 0x202c4: { next=0x202ca;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xe8",6))return 0;
uint32_t value=0xfff5e8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=85;break;}
case 0x202ca: { next=0x202d0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x202d0u);
next=target;
slot=86;break;}
case 0x202d0: { next=0x202d4;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=87;break;}
case 0x202d4: { next=0x202d8;
if(memcmp(g_rom+pc,"\x65\x00\x1b\xde",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=88;break;}
case 0x202d8: { next=0x202dc;
if(memcmp(g_rom+pc,"\x60\x00\x1b\xd4",4))return 0;
next=(1)?0x21eaeu:next;
slot=89;break;}
case 0x202dc: { next=0x202e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x202e2u);
next=target;
slot=90;break;}
case 0x202e2: { next=0x202e6;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=91;break;}
case 0x202e6: { next=0x202ea;
if(memcmp(g_rom+pc,"\x6a\x00\x1b\xcc",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=92;break;}
case 0x202ea: { next=0x202f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xe4",6))return 0;
uint32_t value=0xfff5e4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=93;break;}
case 0x202f0: { next=0x202f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x202f6u);
next=target;
slot=94;break;}
case 0x202f6: { next=0x202fa;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=95;break;}
case 0x202fa: { next=0x202fe;
if(memcmp(g_rom+pc,"\x65\x00\x1b\xb8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=96;break;}
case 0x202fe: { next=0x20302;
if(memcmp(g_rom+pc,"\x60\x00\x1b\xae",4))return 0;
next=(1)?0x21eaeu:next;
slot=97;break;}
case 0x20302: { next=0x20308;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20308u);
next=target;
slot=98;break;}
case 0x20308: { next=0x2030c;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x0c",4))return 0;
uint32_t b=0x60cu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=99;break;}
case 0x2030c: { next=0x20310;
if(memcmp(g_rom+pc,"\x67\x00\x1b\xa6",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=100;break;}
case 0x20310: { next=0x20314;
if(memcmp(g_rom+pc,"\x0c\x41\x05\x09",4))return 0;
uint32_t b=0x509u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=101;break;}
case 0x20314: { next=0x20318;
if(memcmp(g_rom+pc,"\x67\x00\x1b\x9e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=102;break;}
case 0x20318: { next=0x2031c;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x00",4))return 0;
uint32_t b=0x600u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=103;break;}
case 0x2031c: { next=0x20320;
if(memcmp(g_rom+pc,"\x67\x00\x1b\x96",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=104;break;}
case 0x20320: { next=0x20326;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20326u);
next=target;
slot=105;break;}
case 0x20326: { next=0x2032a;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=106;break;}
case 0x2032a: { next=0x2032e;
if(memcmp(g_rom+pc,"\x6a\x00\x1b\x88",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=107;break;}
case 0x2032e: { next=0x20334;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf0",6))return 0;
uint32_t value=0xfff5f0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=108;break;}
case 0x20334: { next=0x2033a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2033au);
next=target;
slot=109;break;}
case 0x2033a: { next=0x2033e;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=110;break;}
case 0x2033e: { next=0x20342;
if(memcmp(g_rom+pc,"\x65\x00\x1b\x74",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=111;break;}
case 0x20342: { next=0x20346;
if(memcmp(g_rom+pc,"\x60\x00\x1b\x6a",4))return 0;
next=(1)?0x21eaeu:next;
slot=112;break;}
case 0x20346: { next=0x2034c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2034cu);
next=target;
slot=113;break;}
case 0x2034c: { next=0x20350;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=114;break;}
case 0x20350: { next=0x20354;
if(memcmp(g_rom+pc,"\x6a\x00\x1b\x62",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=115;break;}
case 0x20354: { next=0x20358;
if(memcmp(g_rom+pc,"\x60\x00\x1b\x58",4))return 0;
next=(1)?0x21eaeu:next;
slot=116;break;}
case 0x20386: { next=0x2038c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf0",6))return 0;
uint32_t value=0xfff5f0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=117;break;}
case 0x2038c: { next=0x20392;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20392u);
next=target;
slot=118;break;}
case 0x20392: { next=0x20396;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x30",4))return 0;
uint32_t b=0x30u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=119;break;}
case 0x20396: { next=0x2039a;
if(memcmp(g_rom+pc,"\x65\x00\x1b\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=120;break;}
case 0x2039a: { next=0x203a0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xec",6))return 0;
uint32_t value=0xfff5ecu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=121;break;}
case 0x203a0: { next=0x203a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x203a6u);
next=target;
slot=122;break;}
case 0x203a6: { next=0x203aa;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=123;break;}
case 0x203aa: { next=0x203ae;
if(memcmp(g_rom+pc,"\x65\x00\x1b\x08",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=124;break;}
case 0x203ae: { next=0x203b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x203b4u);
next=target;
slot=125;break;}
case 0x203b4: { next=0x203b8;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=126;break;}
case 0x203b8: { next=0x203bc;
if(memcmp(g_rom+pc,"\x6a\x00\x1a\xfa",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=127;break;}
case 0x203bc: { next=0x203c0;
if(memcmp(g_rom+pc,"\x60\x00\x1a\xf0",4))return 0;
next=(1)?0x21eaeu:next;
slot=128;break;}
case 0x203c0: { next=0x203c6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x00",6))return 0;
uint32_t value=0xfff600u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=129;break;}
case 0x203c6: { next=0x203cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x203ccu);
next=target;
slot=130;break;}
case 0x203cc: { next=0x203d0;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=131;break;}
case 0x203d0: { next=0x203d4;
if(memcmp(g_rom+pc,"\x65\x00\x1a\xe2",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=132;break;}
case 0x203d4: { next=0x203d8;
if(memcmp(g_rom+pc,"\x60\x00\x1a\xd8",4))return 0;
next=(1)?0x21eaeu:next;
slot=133;break;}
case 0x20828: { next=0x2082c;
if(memcmp(g_rom+pc,"\x61\x00\x12\x42",4))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2082cu);
next=target;
slot=134;break;}
case 0x2082c: { next=0x20830;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=135;break;}
case 0x20830: { next=0x20834;
if(memcmp(g_rom+pc,"\x6a\x00\x16\x82",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=136;break;}
case 0x20834: { next=0x2083a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2083au);
next=target;
slot=137;break;}
case 0x2083a: { next=0x2083e;
if(memcmp(g_rom+pc,"\x65\x00\x16\x78",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=138;break;}
case 0x2083e: { next=0x20842;
if(memcmp(g_rom+pc,"\x60\x00\x16\x6e",4))return 0;
next=(1)?0x21eaeu:next;
slot=139;break;}
case 0x20b0e: { next=0x20b14;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xbe",6))return 0;
uint32_t value=0xfff5beu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=140;break;}
case 0x20b14: { next=0x20b1a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b1au);
next=target;
slot=141;break;}
case 0x20b1a: { next=0x20b20;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x01\x00",6))return 0;
uint32_t b=0x100u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=142;break;}
case 0x20b20: { next=0x20b24;
if(memcmp(g_rom+pc,"\x65\x00\x13\x92",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=143;break;}
case 0x20b24: { next=0x20b2a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b2au);
next=target;
slot=144;break;}
case 0x20b2a: { next=0x20b30;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x10",6))return 0;
uint32_t b=0x610u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=145;break;}
case 0x20b30: { next=0x20b34;
if(memcmp(g_rom+pc,"\x67\x00\x13\x82",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=146;break;}
case 0x20b34: { next=0x20b38;
if(memcmp(g_rom+pc,"\x60\x00\x13\x78",4))return 0;
next=(1)?0x21eaeu:next;
slot=147;break;}
case 0x20b38: { next=0x20b3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b3eu);
next=target;
slot=148;break;}
case 0x20b3e: { next=0x20b42;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x10",4))return 0;
uint32_t b=0x610u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=149;break;}
case 0x20b42: { next=0x20b46;
if(memcmp(g_rom+pc,"\x67\x00\x13\x70",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=150;break;}
case 0x20b46: { next=0x20b4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\xa8",6))return 0;
uint32_t target=0x28ca8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b4cu);
next=target;
slot=151;break;}
case 0x20b4c: { next=0x20b50;
if(memcmp(g_rom+pc,"\x0c\x45\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=152;break;}
case 0x20b50: { next=0x20b54;
if(memcmp(g_rom+pc,"\x65\x00\x13\x62",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=153;break;}
case 0x20b54: { next=0x20b58;
if(memcmp(g_rom+pc,"\x0c\x46\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[6] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=154;break;}
case 0x20b58: { next=0x20b5c;
if(memcmp(g_rom+pc,"\x65\x00\x13\x5a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=155;break;}
case 0x20b5c: { next=0x20b62;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf8",6))return 0;
uint32_t value=0xfff5f8u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=156;break;}
case 0x20b62: { next=0x20b68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b68u);
next=target;
slot=157;break;}
case 0x20b68: { next=0x20b6c;
if(memcmp(g_rom+pc,"\x0c\x41\x00\xc0",4))return 0;
uint32_t b=0xc0u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=158;break;}
case 0x20b6c: { next=0x20b70;
if(memcmp(g_rom+pc,"\x65\x00\x13\x46",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=159;break;}
case 0x20b70: { next=0x20b76;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20b76u);
next=target;
slot=160;break;}
case 0x20b76: { next=0x20b7a;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=161;break;}
case 0x20b7a: { next=0x20b7e;
if(memcmp(g_rom+pc,"\x6a\x00\x13\x38",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=162;break;}
case 0x20b7e: { next=0x20b82;
if(memcmp(g_rom+pc,"\x60\x00\x13\x2e",4))return 0;
next=(1)?0x21eaeu:next;
slot=163;break;}
case 0x21694: { next=0x2169a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x4c",6))return 0;
uint32_t value=0xfff54cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=164;break;}
case 0x2169a: { next=0x216a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x216a0u);
next=target;
slot=165;break;}
case 0x216a0: { next=0x216a6;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=166;break;}
case 0x216a6: { next=0x216aa;
if(memcmp(g_rom+pc,"\x65\x00\x08\x0c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=167;break;}
case 0x216aa: { next=0x216ae;
if(memcmp(g_rom+pc,"\x60\x00\x08\x02",4))return 0;
next=(1)?0x21eaeu:next;
slot=168;break;}
case 0x2187e: { next=0x21880;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=169;break;}
case 0x21880: { next=0x21882;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=170;break;}
case 0x21882: { next=0x21888;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x06",6))return 0;
uint32_t value=0x206u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=171;break;}
case 0x21888: { next=0x2188e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2188eu);
next=target;
slot=172;break;}
case 0x2188e: { next=0x21892;
if(memcmp(g_rom+pc,"\x66\x00\x06\x24",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=173;break;}
case 0x21892: { next=0x21894;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=174;break;}
case 0x21894: { next=0x21896;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=175;break;}
case 0x21896: { next=0x2189c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x07",6))return 0;
uint32_t value=0x207u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=176;break;}
case 0x2189c: { next=0x218a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x218a2u);
next=target;
slot=177;break;}
case 0x218a2: { next=0x218a6;
if(memcmp(g_rom+pc,"\x66\x00\x06\x10",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=178;break;}
case 0x218a6: { next=0x218ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x218acu);
next=target;
slot=179;break;}
case 0x218ac: { next=0x218b0;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=180;break;}
case 0x218b0: { next=0x218b4;
if(memcmp(g_rom+pc,"\x6a\x00\x06\x02",4))return 0;
next=((g_cpu.SR&8)==0)?0x21eb4u:next;
slot=181;break;}
case 0x218b4: { next=0x218ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x218bau);
next=target;
slot=182;break;}
case 0x218ba: { next=0x218be;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x17",4))return 0;
uint32_t b=0x617u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=183;break;}
case 0x218be: { next=0x218c2;
if(memcmp(g_rom+pc,"\x67\x00\x05\xf4",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=184;break;}
case 0x218c2: { next=0x218c6;
if(memcmp(g_rom+pc,"\x60\x00\x05\xea",4))return 0;
next=(1)?0x21eaeu:next;
slot=185;break;}
case 0x21a7a: { next=0x21a80;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x10",6))return 0;
uint32_t value=0x2010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=186;break;}
case 0x21a80: { next=0x21a86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xe5\x9c",6))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21a86u);
next=target;
slot=187;break;}
case 0x21a86: { next=0x21a8a;
if(memcmp(g_rom+pc,"\x64\x00\x04\x2c",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=188;break;}
case 0x21a8a: { next=0x21a8c;
if(memcmp(g_rom+pc,"\x7a\x70",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[5],4);
slot=189;break;}
case 0x21a8c: { next=0x21a92;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xa0",6))return 0;
uint32_t value=0xa0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=190;break;}
case 0x21a92: { next=0x21a98;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1c\xc8",6))return 0;
next=0x21cc8u;
slot=191;break;}
case 0x21a98: { next=0x21a9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21a9eu);
next=target;
slot=192;break;}
case 0x21a9e: { next=0x21aa2;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x2b",4))return 0;
uint32_t b=0x62bu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=193;break;}
case 0x21aa2: { next=0x21aa6;
if(memcmp(g_rom+pc,"\x67\x00\x04\x10",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=194;break;}
case 0x21aa6: { next=0x21aaa;
if(memcmp(g_rom+pc,"\x60\x00\x04\x06",4))return 0;
next=(1)?0x21eaeu:next;
slot=195;break;}
case 0x21aaa: { next=0x21aac;
if(memcmp(g_rom+pc,"\x7a\x30",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[5],4);
slot=196;break;}
case 0x21aac: { next=0x21aae;
if(memcmp(g_rom+pc,"\x7c\x50",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[6],4);
slot=197;break;}
case 0x21aae: { next=0x21ab4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1c\xc8",6))return 0;
next=0x21cc8u;
slot=198;break;}
case 0x21ac2: { next=0x21ac8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x10",6))return 0;
uint32_t value=0x2010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=199;break;}
case 0x21ac8: { next=0x21ace;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xe5\x9c",6))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21aceu);
next=target;
slot=200;break;}
case 0x21ace: { next=0x21ad2;
if(memcmp(g_rom+pc,"\x64\x00\x03\xe4",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=201;break;}
case 0x21ad2: { next=0x21ad8;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\xd0",6))return 0;
uint32_t value=0xd0u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=202;break;}
case 0x21ad8: { next=0x21ade;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x01\x40",6))return 0;
uint32_t value=0x140u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=203;break;}
case 0x21ade: { next=0x21ae4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1c\xc8",6))return 0;
next=0x21cc8u;
slot=204;break;}
case 0x21ae4: { next=0x21aea;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x50",6))return 0;
uint32_t value=0xfff550u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=205;break;}
case 0x21aea: { next=0x21af0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21af0u);
next=target;
slot=206;break;}
case 0x21af0: { next=0x21af6;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=207;break;}
case 0x21af6: { next=0x21afa;
if(memcmp(g_rom+pc,"\x65\x00\x03\xbc",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=208;break;}
case 0x21afa: { next=0x21b00;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x80",6))return 0;
uint32_t target=0x16380u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21b00u);
next=target;
slot=209;break;}
case 0x21b00: { next=0x21b04;
if(memcmp(g_rom+pc,"\x65\x00\x03\xb2",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=210;break;}
case 0x21b04: { next=0x21b08;
if(memcmp(g_rom+pc,"\x60\x00\x01\x42",4))return 0;
next=(1)?0x21c48u:next;
slot=211;break;}
case 0x21b1c: { next=0x21b22;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\x4c",6))return 0;
uint32_t value=m68k_read16(0xff014cu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=212;break;}
case 0x21b22: { next=0x21b24;
if(memcmp(g_rom+pc,"\x67\x14",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21b38u:next;
slot=213;break;}
case 0x21b24: { next=0x21b28;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x07",4))return 0;
uint32_t b=0x7u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=214;break;}
case 0x21b28: { next=0x21b2a;
if(memcmp(g_rom+pc,"\x67\x0e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21b38u:next;
slot=215;break;}
case 0x21b2a: { next=0x21b2e;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x12",4))return 0;
uint32_t b=0x12u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=216;break;}
case 0x21b2e: { next=0x21b30;
if(memcmp(g_rom+pc,"\x67\x08",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21b38u:next;
slot=217;break;}
case 0x21b30: { next=0x21b34;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x0a",4))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=218;break;}
case 0x21b34: { next=0x21b38;
if(memcmp(g_rom+pc,"\x66\x00\x03\x7e",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=219;break;}
case 0x21b38: { next=0x21b3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x4c",6))return 0;
uint32_t target=0x28e4cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21b3eu);
next=target;
slot=220;break;}
case 0x21b3e: { next=0x21b42;
if(memcmp(g_rom+pc,"\x64\x00\x03\x74",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=221;break;}
case 0x21b42: { next=0x21b46;
if(memcmp(g_rom+pc,"\x60\x00\x01\x04",4))return 0;
next=(1)?0x21c48u:next;
slot=222;break;}
case 0x21b78: { next=0x21b7e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x01\x00",6))return 0;
uint32_t value=0x100u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=223;break;}
case 0x21b7e: { next=0x21b84;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x01\x30",6))return 0;
uint32_t value=0x130u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=224;break;}
case 0x21b84: { next=0x21b88;
if(memcmp(g_rom+pc,"\x60\x00\x01\x42",4))return 0;
next=(1)?0x21cc8u:next;
slot=225;break;}
case 0x21b90: { next=0x21b92;
if(memcmp(g_rom+pc,"\x7a\x20",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[5],4);
slot=226;break;}
case 0x21b92: { next=0x21b94;
if(memcmp(g_rom+pc,"\x7c\x70",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[6],4);
slot=227;break;}
case 0x21b94: { next=0x21b98;
if(memcmp(g_rom+pc,"\x60\x00\x01\x32",4))return 0;
next=(1)?0x21cc8u:next;
slot=228;break;}
case 0x21bb8: { next=0x21bbe;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=229;break;}
case 0x21bbe: { next=0x21bc4;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xf0",6))return 0;
uint32_t value=0xf0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=230;break;}
case 0x21bc4: { next=0x21bc8;
if(memcmp(g_rom+pc,"\x60\x00\x01\x02",4))return 0;
next=(1)?0x21cc8u:next;
slot=231;break;}
case 0x21bc8: { next=0x21bce;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x4c",6))return 0;
uint32_t value=0xfff54cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=232;break;}
case 0x21bce: { next=0x21bd4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21bd4u);
next=target;
slot=233;break;}
case 0x21bd4: { next=0x21bda;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=234;break;}
case 0x21bda: { next=0x21bde;
if(memcmp(g_rom+pc,"\x65\x00\x02\xd8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=235;break;}
case 0x21bde: { next=0x21be4;
if(memcmp(g_rom+pc,"\x3a\x39\x00\xff\xf5\xb8",6))return 0;
uint32_t value=m68k_read16(0xfff5b8u);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=236;break;}
case 0x21be4: { next=0x21be8;
if(memcmp(g_rom+pc,"\x67\x00\x02\xce",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=237;break;}
case 0x21be8: { next=0x21bea;
if(memcmp(g_rom+pc,"\x60\x5e",2))return 0;
next=(1)?0x21c48u:next;
slot=238;break;}
case 0x21c02: { next=0x21c08;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x50",6))return 0;
uint32_t value=0xfff550u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=239;break;}
case 0x21c08: { next=0x21c0e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21c0eu);
next=target;
slot=240;break;}
case 0x21c0e: { next=0x21c14;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=241;break;}
case 0x21c14: { next=0x21c18;
if(memcmp(g_rom+pc,"\x65\x00\x02\x9e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=242;break;}
case 0x21c18: { next=0x21c1c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2e",4))return 0;
next=(1)?0x21c48u:next;
slot=243;break;}
case 0x21c1c: { next=0x21c1e;
if(memcmp(g_rom+pc,"\x7a\x60",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[5],4);
slot=244;break;}
case 0x21c1e: { next=0x21c24;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=245;break;}
case 0x21c24: { next=0x21c28;
if(memcmp(g_rom+pc,"\x60\x00\x00\xa2",4))return 0;
next=(1)?0x21cc8u:next;
slot=246;break;}
case 0x21c28: { next=0x21c2e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\xa0",6))return 0;
uint32_t value=0xa0u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=247;break;}
case 0x21c2e: { next=0x21c34;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xe0",6))return 0;
uint32_t value=0xe0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=248;break;}
case 0x21c34: { next=0x21c38;
if(memcmp(g_rom+pc,"\x60\x00\x00\x92",4))return 0;
next=(1)?0x21cc8u:next;
slot=249;break;}
case 0x21c38: { next=0x21c3e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\xf0",6))return 0;
uint32_t value=0xf0u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=250;break;}
case 0x21c3e: { next=0x21c44;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x01\x50",6))return 0;
uint32_t value=0x150u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=251;break;}
case 0x21c44: { next=0x21c48;
if(memcmp(g_rom+pc,"\x60\x00\x00\x82",4))return 0;
next=(1)?0x21cc8u:next;
slot=252;break;}
case 0x21c48: { next=0x21c4a;
if(memcmp(g_rom+pc,"\x7a\x20",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[5],4);
slot=253;break;}
case 0x21c4a: { next=0x21c4c;
if(memcmp(g_rom+pc,"\x7c\x50",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[6],4);
slot=254;break;}
case 0x21c4c: { next=0x21c4e;
if(memcmp(g_rom+pc,"\x60\x7a",2))return 0;
next=(1)?0x21cc8u:next;
slot=255;break;}
case 0x21c4e: { next=0x21c54;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x5c",6))return 0;
uint32_t value=0xfff55cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=256;break;}
case 0x21c54: { next=0x21c5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21c5au);
next=target;
slot=257;break;}
case 0x21c5a: { next=0x21c60;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=258;break;}
case 0x21c60: { next=0x21c64;
if(memcmp(g_rom+pc,"\x65\x00\x02\x52",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=259;break;}
case 0x21c64: { next=0x21c6a;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\xa0",6))return 0;
uint32_t value=0xa0u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=260;break;}
case 0x21c6a: { next=0x21c70;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xe0",6))return 0;
uint32_t value=0xe0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=261;break;}
case 0x21c70: { next=0x21c72;
if(memcmp(g_rom+pc,"\x60\x56",2))return 0;
next=(1)?0x21cc8u:next;
slot=262;break;}
case 0x21c72: { next=0x21c78;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=263;break;}
case 0x21c78: { next=0x21c7e;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xb0",6))return 0;
uint32_t value=0xb0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=264;break;}
case 0x21c7e: { next=0x21c80;
if(memcmp(g_rom+pc,"\x60\x48",2))return 0;
next=(1)?0x21cc8u:next;
slot=265;break;}
case 0x21c98: { next=0x21c9e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x4c",6))return 0;
uint32_t value=0xfff54cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=266;break;}
case 0x21c9e: { next=0x21ca4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21ca4u);
next=target;
slot=267;break;}
case 0x21ca4: { next=0x21caa;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=268;break;}
case 0x21caa: { next=0x21cae;
if(memcmp(g_rom+pc,"\x65\x00\x02\x08",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=269;break;}
case 0x21cae: { next=0x21cb0;
if(memcmp(g_rom+pc,"\x7a\x40",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[5],4);
slot=270;break;}
case 0x21cb0: { next=0x21cb2;
if(memcmp(g_rom+pc,"\x7c\x70",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[6],4);
slot=271;break;}
case 0x21cb2: { next=0x21cb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21cb8u);
next=target;
slot=272;break;}
case 0x21cb8: { next=0x21cba;
if(memcmp(g_rom+pc,"\xb6\x85",2))return 0;
uint32_t b=g_cpu.D[5] & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=273;break;}
case 0x21cba: { next=0x21cbe;
if(memcmp(g_rom+pc,"\x65\x00\x01\xf8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=274;break;}
case 0x21cbe: { next=0x21cc0;
if(memcmp(g_rom+pc,"\xb6\x86",2))return 0;
uint32_t b=g_cpu.D[6] & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=275;break;}
case 0x21cc0: { next=0x21cc4;
if(memcmp(g_rom+pc,"\x62\x00\x01\xf2",4))return 0;
next=((g_cpu.SR&5)==0)?0x21eb4u:next;
slot=276;break;}
case 0x21cc4: { next=0x21cc8;
if(memcmp(g_rom+pc,"\x60\x00\x00\xf8",4))return 0;
next=(1)?0x21dbeu:next;
slot=277;break;}
case 0x21cc8: { next=0x21cce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21cceu);
next=target;
slot=278;break;}
case 0x21cce: { next=0x21cd0;
if(memcmp(g_rom+pc,"\xb6\x85",2))return 0;
uint32_t b=g_cpu.D[5] & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=279;break;}
case 0x21cd0: { next=0x21cd4;
if(memcmp(g_rom+pc,"\x65\x00\x01\xe2",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=280;break;}
case 0x21cd4: { next=0x21cd6;
if(memcmp(g_rom+pc,"\xb6\x86",2))return 0;
uint32_t b=g_cpu.D[6] & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=281;break;}
case 0x21cd6: { next=0x21cda;
if(memcmp(g_rom+pc,"\x62\x00\x01\xdc",4))return 0;
next=((g_cpu.SR&5)==0)?0x21eb4u:next;
slot=282;break;}
case 0x21cda: { next=0x21cde;
if(memcmp(g_rom+pc,"\x60\x00\x00\xec",4))return 0;
next=(1)?0x21dc8u:next;
slot=283;break;}
case 0x21cde: { next=0x21ce2;
if(memcmp(g_rom+pc,"\x60\x00\x01\xd4",4))return 0;
next=(1)?0x21eb4u:next;
slot=284;break;}
case 0x21d3e: { next=0x21d44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21d44u);
next=target;
slot=285;break;}
case 0x21d44: { next=0x21d4a;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xc0",6))return 0;
uint32_t b=0xc0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=286;break;}
case 0x21d4a: { next=0x21d4e;
if(memcmp(g_rom+pc,"\x65\x00\x01\x68",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=287;break;}
case 0x21d4e: { next=0x21d50;
if(memcmp(g_rom+pc,"\x60\x52",2))return 0;
next=(1)?0x21da2u:next;
slot=288;break;}
case 0x21d50: { next=0x21d56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21d56u);
next=target;
slot=289;break;}
case 0x21d56: { next=0x21d5c;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xd0",6))return 0;
uint32_t b=0xd0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=290;break;}
case 0x21d5c: { next=0x21d60;
if(memcmp(g_rom+pc,"\x65\x00\x01\x56",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=291;break;}
case 0x21d60: { next=0x21d62;
if(memcmp(g_rom+pc,"\x60\x40",2))return 0;
next=(1)?0x21da2u:next;
slot=292;break;}
case 0x21d62: { next=0x21d68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21d68u);
next=target;
slot=293;break;}
case 0x21d68: { next=0x21d6e;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\xa0",6))return 0;
uint32_t b=0xa0u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=294;break;}
case 0x21d6e: { next=0x21d72;
if(memcmp(g_rom+pc,"\x65\x00\x01\x44",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=295;break;}
case 0x21d72: { next=0x21d74;
if(memcmp(g_rom+pc,"\x60\x2e",2))return 0;
next=(1)?0x21da2u:next;
slot=296;break;}
case 0x21d74: { next=0x21d7a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\xae",6))return 0;
uint32_t target=0x1b9aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21d7au);
next=target;
slot=297;break;}
case 0x21d7a: { next=0x21d7e;
if(memcmp(g_rom+pc,"\x64\x00\x01\x38",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=298;break;}
case 0x21d7e: { next=0x21d80;
if(memcmp(g_rom+pc,"\x60\x22",2))return 0;
next=(1)?0x21da2u:next;
slot=299;break;}
case 0x21d80: { next=0x21d86;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x00",6))return 0;
uint32_t value=0x2000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=300;break;}
case 0x21d86: { next=0x21d8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xe5\x9c",6))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21d8cu);
next=target;
slot=301;break;}
case 0x21d8c: { next=0x21d90;
if(memcmp(g_rom+pc,"\x64\x00\x01\x26",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=302;break;}
case 0x21d90: { next=0x21d94;
if(memcmp(g_rom+pc,"\x60\x00\x00\x10",4))return 0;
next=(1)?0x21da2u:next;
slot=303;break;}
case 0x21d94: { next=0x21d9a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21d9au);
next=target;
slot=304;break;}
case 0x21d9a: { next=0x21d9e;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x70",4))return 0;
uint32_t b=0x70u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=305;break;}
case 0x21d9e: { next=0x21da2;
if(memcmp(g_rom+pc,"\x62\x00\x01\x14",4))return 0;
next=((g_cpu.SR&5)==0)?0x21eb4u:next;
slot=306;break;}
case 0x21da2: { next=0x21da8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x54",6))return 0;
uint32_t value=0xfff554u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=307;break;}
case 0x21da8: { next=0x21dac;
if(memcmp(g_rom+pc,"\x32\x28\x00\x2c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (44)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=308;break;}
case 0x21dac: { next=0x21db0;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=309;break;}
case 0x21db0: { next=0x21db2;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21db4u:next;
slot=310;break;}
case 0x21db2: { next=0x21db4;
if(memcmp(g_rom+pc,"\x54\x80",2))return 0;
uint32_t b=0x2u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=311;break;}
case 0x21db4: { next=0x21db8;
if(memcmp(g_rom+pc,"\x30\x36\x08\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=312;break;}
case 0x21db8: { next=0x21dbc;
if(memcmp(g_rom+pc,"\x66\x00\x00\xfa",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=313;break;}
case 0x21dbc: { next=0x21dbe;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x21dc8u:next;
slot=314;break;}
case 0x21dbe: { next=0x21dc4;
if(memcmp(g_rom+pc,"\x3a\x39\x00\xff\xf5\xb8",6))return 0;
uint32_t value=m68k_read16(0xfff5b8u);
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=315;break;}
case 0x21dc4: { next=0x21dc8;
if(memcmp(g_rom+pc,"\x67\x00\x00\xee",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=316;break;}
case 0x21dc8: { next=0x21dce;
if(memcmp(g_rom+pc,"\x38\x39\x00\xff\xf5\x1e",6))return 0;
uint32_t value=m68k_read16(0xfff51eu);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=317;break;}
case 0x21dce: { next=0x21dd2;
if(memcmp(g_rom+pc,"\x0c\x44\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=318;break;}
case 0x21dd2: { next=0x21dd6;
if(memcmp(g_rom+pc,"\x66\x00\x00\xe0",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=319;break;}
case 0x21dd6: { next=0x21dda;
if(memcmp(g_rom+pc,"\x60\x00\x00\xd6",4))return 0;
next=(1)?0x21eaeu:next;
slot=320;break;}
case 0x21dda: { next=0x21de0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x10",6))return 0;
uint32_t value=0xfff610u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=321;break;}
case 0x21de0: { next=0x21de6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21de6u);
next=target;
slot=322;break;}
case 0x21de6: { next=0x21dea;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x40",4))return 0;
uint32_t b=0x40u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=323;break;}
case 0x21dea: { next=0x21dee;
if(memcmp(g_rom+pc,"\x65\x00\x00\xc8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=324;break;}
case 0x21dee: { next=0x21df4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xf0",6))return 0;
uint32_t value=0xfff5f0u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=325;break;}
case 0x21df4: { next=0x21dfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21dfau);
next=target;
slot=326;break;}
case 0x21dfa: { next=0x21dfe;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x28",4))return 0;
uint32_t b=0x28u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=327;break;}
case 0x21dfe: { next=0x21e02;
if(memcmp(g_rom+pc,"\x65\x00\x00\xb4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=328;break;}
case 0x21e02: { next=0x21e06;
if(memcmp(g_rom+pc,"\x60\x00\x00\xaa",4))return 0;
next=(1)?0x21eaeu:next;
slot=329;break;}
case 0x21e06: { next=0x21e0c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21e0cu);
next=target;
slot=330;break;}
case 0x21e0c: { next=0x21e10;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x0c",4))return 0;
uint32_t b=0x60cu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=331;break;}
case 0x21e10: { next=0x21e14;
if(memcmp(g_rom+pc,"\x67\x00\x00\xa2",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=332;break;}
case 0x21e14: { next=0x21e18;
if(memcmp(g_rom+pc,"\x60\x00\x00\x98",4))return 0;
next=(1)?0x21eaeu:next;
slot=333;break;}
case 0x21e30: { next=0x21e34;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=334;break;}
case 0x21e34: { next=0x21e38;
if(memcmp(g_rom+pc,"\x10\x36\x08\x72",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (114)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=335;break;}
case 0x21e38: { next=0x21e3a;
if(memcmp(g_rom+pc,"\x48\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)((uint32_t)(int32_t)(int8_t)value);
render_nz(g_cpu.D[0],2);
slot=336;break;}
case 0x21e3a: { next=0x21e3e;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x01",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=337;break;}
case 0x21e3e: { next=0x21e40;
if(memcmp(g_rom+pc,"\x62\x74",2))return 0;
next=((g_cpu.SR&5)==0)?0x21eb4u:next;
slot=338;break;}
case 0x21e40: { next=0x21e46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21e46u);
next=target;
slot=339;break;}
case 0x21e46: { next=0x21e4c;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x0c",6))return 0;
uint32_t b=0x60cu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=340;break;}
case 0x21e4c: { next=0x21e4e;
if(memcmp(g_rom+pc,"\x67\x66",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=341;break;}
case 0x21e4e: { next=0x21e54;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x0b",6))return 0;
uint32_t b=0x60bu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=342;break;}
case 0x21e54: { next=0x21e56;
if(memcmp(g_rom+pc,"\x67\x5e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=343;break;}
case 0x21e56: { next=0x21e5c;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x17",6))return 0;
uint32_t b=0x617u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=344;break;}
case 0x21e5c: { next=0x21e5e;
if(memcmp(g_rom+pc,"\x67\x56",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=345;break;}
case 0x21e5e: { next=0x21e64;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x00",6))return 0;
uint32_t b=0x600u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=346;break;}
case 0x21e64: { next=0x21e66;
if(memcmp(g_rom+pc,"\x67\x4e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=347;break;}
case 0x21e66: { next=0x21e6a;
if(memcmp(g_rom+pc,"\x0c\x41\x05\x09",4))return 0;
uint32_t b=0x509u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=348;break;}
case 0x21e6a: { next=0x21e6e;
if(memcmp(g_rom+pc,"\x67\x00\x00\x48",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=349;break;}
case 0x21e6e: { next=0x21e72;
if(memcmp(g_rom+pc,"\x0c\x41\x01\x0d",4))return 0;
uint32_t b=0x10du & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=350;break;}
case 0x21e72: { next=0x21e76;
if(memcmp(g_rom+pc,"\x67\x00\x00\x04",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21e78u:next;
slot=351;break;}
case 0x21e76: { next=0x21e78;
if(memcmp(g_rom+pc,"\x60\x36",2))return 0;
next=(1)?0x21eaeu:next;
slot=352;break;}
case 0x21e78: { next=0x21e7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21e7eu);
next=target;
slot=353;break;}
case 0x21e7e: { next=0x21e82;
if(memcmp(g_rom+pc,"\x0c\x43\x00\xa0",4))return 0;
uint32_t b=0xa0u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=354;break;}
case 0x21e82: { next=0x21e86;
if(memcmp(g_rom+pc,"\x62\x00\x00\x2a",4))return 0;
next=((g_cpu.SR&5)==0)?0x21eaeu:next;
slot=355;break;}
case 0x21e86: { next=0x21e8a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2c",4))return 0;
next=(1)?0x21eb4u:next;
slot=356;break;}
case 0x28ca8: { next=0x28cac;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=357;break;}
case 0x28cac: { next=0x28cb0;
if(memcmp(g_rom+pc,"\x36\x36\x08\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=358;break;}
case 0x28e4c: { next=0x28e50;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=359;break;}
case 0x28e50: { next=0x28e54;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=360;break;}
case 0x28e54: { next=0x28e58;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=361;break;}
case 0x28e58: { next=0x28e5e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x28",6))return 0;
uint32_t target=0x28e28u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28e5eu);
next=target;
slot=362;break;}
case 0x28e5e: { next=0x28e62;
if(memcmp(g_rom+pc,"\x4c\xdf\x21\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=363;break;}
case 0x28e62: { next=0x28e64;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=364;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_skill57_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_skill57_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("skill57_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
