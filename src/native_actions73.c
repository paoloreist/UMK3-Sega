/* AUTO-GENERATED static C. See generate_actions73.py and ACTION73_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions73_instructions;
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

static const unsigned pcs[]={0x1c028,0x1c02a,0x1c030,0x1c032,0x1c038,0x28b60,0x28b64,0x28b68,0x28faa,0x28fb0,0x28fb6,0x28fba,0x28ffa,0x29000,0x299f6,0x2f4c0,0x2f4c2,0x2f4c6,0x2f4cc,0x2f4d0,0x2f4d4,0x2f4da,0x2f4e0,0x2f4e2,0x2f4e8,0x2f4ee,0x2f4f0,0x2f4f8,0x2f4fe,0x2f500,0x2f506,0x2f50c,0x2f510,0x2f516,0x2f518,0x2f51a,0x2f520,0x2f526,0x2f52c,0x2f536,0x2f53c,0x2f53e,0x2f540,0x2f542,0x2f548,0x2f54c,0x2f54e,0x2f550,0x2f552,0x2f558,0x2f55a,0x2f560,0x2f564,0x2f56a,0x2f56e,0x2f574,0x2f57a,0x2f580,0x2f584,0x2f586,0x2f58c,0x2f590,0x2f592,0x2f594,0x2f596,0x2f598,0x2f59e,0x2f5a0,0x2f5a4,0x2f5a6,0x2f5a8,0x2f5aa,0x2f5ac,0x2f5ae,0x2f5b2,0x2f5b4,0x2f5b6,0x2f5b8,0x2f5ba,0x2f5bc,0x2f5be,0x2f5c0,0x2f5c2,0x2f5c8,0x2f5ca,0x2f5cc,0x2f5ce,0x2f5d0,0x2f5d2,0x2f5d4,0x2f5d6,0x2f5d8,0x2f5da,0x2f5dc,0x2f5e0,0x2f5e2,0x2f5e8,0x2f5ee,0x2f5f0,0x2f5f6,0x2f5fc,0x2f5fe,0x2f600,0x2f604,0x2f60a,0x2f60e,0x2f614,0x2f616,0x2f61c,0x2f61e,0x2f624,0x32166,0x3216c,0x32172,0x3217a,0x32180,0x32186,0x3218c,0x32192,0x32198,0x3219c,0x321a0,0x321a6,0x321ac,0x321ae,0x321b2,0x321b4,0x321b8,0x321be,0x321c2,0x321c8,0x321ca,0x32ca2,0x32ca4,0x32caa,0x32cac,0x32cae,0x32cb4,0x32cb6,0x32cd0,0x32cd4,0x32cd6,0x32cda,0x32ce0,0x32ce6,0x32cec,0x32cf0,0x32cf6,0x32cfc,0x32d00,0x32d08,0x32d0e,0x32d14,0x32d1a,0x32d1c,0x32d1e,0x32d20,0x32d26,0x32d28,0x32d2a,0x32d2c,0x32d32,0x33f9c,0x33fa2,0x33fa8,0x33fb2,0x33fb8,0x4c906,0x4c90a,0x4c90c,0x4c910,0x4c916,0x4c91a,0x4c91e,0x4c924,0x4c926,0x4c92c,0x4c932,0x4c936,0x4c93c,0x4c940,0x4c942,0x4c946,0x4c94c,0x4c952,0x4c956,0x4c958,0x4c95c,0x4c962,0x4c966,0x4c96a,0x4c970,0x4c976,0x4c97a,0x4c97c,0x4c980,0x4c986,0x4c988,0x4c98e,0x4c992,0x4c998,0x4c99e,0x4c9a2,0x4c9a4,0x4c9aa,0x4c9b0,0x4c9b4,0x4c9b8,0x4c9be,0x4c9c4,0x4c9c8,0x4c9ce,0x4c9d2,0x4c9d6,0x4c9da,0x4c9e0,0x4c9e6,0x4c9ea,0x4c9ee,0x4c9f4,0x4c9fa,0x4c9fe,0x4ca04,0x4ca0e,0x4ca14,0x4ca1a,0x4ca1e,0x4ca20,0x4ca24,0x4ca28,0x4ca2c,0x4ca2e,0x4ca30,0x4ca32,0x4ca38,0x4ca3a,0x4ca3e,0x4ca44,0x4ca4a,0x4ca4e,0x4ca52,0x4ca58,0x4ca5e,0x4ca62,0x4ca66,0x4ca6c,0x4ca6e,0x4ca74,0x4ca78,0x4ca7c,0x4ca80,0x4ca86,0x4ca8c,0x4ca92,0x4ca96,0x4ca98,0x4ca9c,0x4caa2,0x4caa6,0x4caaa,0x4cab0,0x4cab6,0x4cabc,0x4cabe,0x4cac4,0x4caca,0x4cace,0x4cad4,0x4cad8,0x4cadc,0x4cade,0x4cae0,0x4cae2,0x4cae6,0x4caec,0x4caf4,0x4cafa,0x4cafc,0x4cb02,0x4cb08,0x4cb0a,0x4cb10,0x4cb1a,0x4cb20,0x4cb24,0x4cb2a,0x4cb2e,0x4cb34,0x4cb36,0x4cb3c,0x4cb42,0x4cb44,0x4cb48,0x4cb4e,0x4cb50,0x4cb56,0x4cb58,0x4cb5c,0x4cb5e,0x4cb62,0x4cb66,0x4cb6a,0x4cb70,0x4cb72,0x4cb74,0x4cb78,0x4cb7e,0x4cb80,0x4cb82,0x4cb88,0x4cb8e,0x4cb90,0x4cb96,0x4cb98,0x4cb9e,0x4cba4,0x4cba8,0x4cbaa,0x4cbb0,0x4cbb2,0x4cbb4,0x4cbb6,0x4cbba,0x4cbbc,0x4cbc2,0x4cbc4,0x4cbc6};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions73_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1c032:return 2;case 0x28fb6:return 2;case 0x28ffa:return 2;case 0x2f4d0:return 2;case 0x2f4da:return 2;case 0x2f4e2:return 2;case 0x2f510:return 2;case 0x2f51a:return 2;case 0x2f520:return 2;case 0x2f536:return 2;case 0x2f552:return 2;case 0x2f55a:return 2;case 0x2f56e:return 2;case 0x2f574:return 2;case 0x2f57a:return 2;case 0x2f5c2:return 2;case 0x2f5e2:return 2;case 0x2f5f0:return 2;case 0x2f5f6:return 2;case 0x2f604:return 2;case 0x2f60e:return 2;case 0x2f616:return 2;case 0x2f61e:return 2;case 0x3216c:return 2;case 0x321a0:return 2;case 0x321c2:return 2;case 0x32ca4:return 2;case 0x32cac:return 2;case 0x32cae:return 2;case 0x32cf6:return 2;case 0x32d14:return 2;case 0x32d20:return 2;case 0x32d2c:return 2;case 0x33fb2:return 2;case 0x4c916:return 2;case 0x4c91e:return 2;case 0x4c926:return 2;case 0x4c92c:return 2;case 0x4c932:return 2;case 0x4c962:return 2;case 0x4c96a:return 2;case 0x4c988:return 2;case 0x4c992:return 2;case 0x4c998:return 2;case 0x4c9a4:return 2;case 0x4c9b4:return 2;case 0x4c9b8:return 2;case 0x4c9c8:return 2;case 0x4c9da:return 2;case 0x4c9ea:return 2;case 0x4c9ee:return 2;case 0x4ca0e:return 2;case 0x4ca24:return 2;case 0x4ca32:return 2;case 0x4ca3e:return 2;case 0x4ca4e:return 2;case 0x4ca52:return 2;case 0x4ca66:return 2;case 0x4ca6e:return 2;case 0x4ca80:return 2;case 0x4ca86:return 2;case 0x4ca8c:return 2;case 0x4caa2:return 2;case 0x4cab0:return 2;case 0x4cab6:return 2;case 0x4cac4:return 2;case 0x4caca:return 2;case 0x4cae6:return 2;case 0x4cb1a:return 2;case 0x4cb36:return 2;case 0x4cb3c:return 2;case 0x4cb44:return 2;case 0x4cb50:return 2;case 0x4cb6a:return 2;case 0x4cb82:return 2;case 0x4cb88:return 2;case 0x4cb90:return 2;case 0x4cb98:return 2;case 0x4cbaa:return 2;case 0x4cbba:return 2;case 0x4cbbc:return 2;default:return 0;}}
int umk3_native_actions73_step(unsigned pc){if(pc<0x1c028||pc>0x4cbc6)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1c028: { next=0x1c02a;
if(memcmp(g_rom+pc,"\x29\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=0;break;}
case 0x1c02a: { next=0x1c030;
if(memcmp(g_rom+pc,"\xb3\xfc\x00\x00\x00\xff",6))return 0;
uint32_t raw=0xffu & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[1];
render_arith(a,b,a-b,4,0,1);
slot=1;break;}
case 0x1c030: { next=0x1c032;
if(memcmp(g_rom+pc,"\x62\x18",2))return 0;
next=((g_cpu.SR&5)==0)?0x1c04au:next;
slot=2;break;}
case 0x1c032: { next=0x1c038;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1c038u);
next=target;
slot=3;break;}
case 0x1c038: { next=0x1c03a;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x1c04au:next;
slot=4;break;}
case 0x28b60: { next=0x28b64;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=5;break;}
case 0x28b64: { next=0x28b68;
if(memcmp(g_rom+pc,"\x00\x47\x00\x10",4))return 0;
uint32_t b=0x10u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=6;break;}
case 0x28b68: { next=0x28b6c;
if(memcmp(g_rom+pc,"\x60\x00\x00\xb2",4))return 0;
next=(1)?0x28c1cu:next;
slot=7;break;}
case 0x28faa: { next=0x28fb0;
if(memcmp(g_rom+pc,"\x2f\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=8;break;}
case 0x28fb0: { next=0x28fb6;
if(memcmp(g_rom+pc,"\x42\xb9\x00\xff\xc4\xa0",6))return 0;
m68k_write32(0xffc4a0u,(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=9;break;}
case 0x28fb6: { next=0x28fba;
if(memcmp(g_rom+pc,"\x61\x00\x01\x2c",4))return 0;
uint32_t target=0x290e4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28fbau);
next=target;
slot=10;break;}
case 0x28fba: { next=0x28fc0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x8f\x9e",6))return 0;
next=0x28f9eu;
slot=11;break;}
case 0x28ffa: { next=0x29000;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xaa",6))return 0;
uint32_t target=0x28faau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29000u);
next=target;
slot=12;break;}
case 0x29000: { next=0x29006;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x8b\x9e",6))return 0;
next=0x28b9eu;
slot=13;break;}
case 0x299f6: { next=0x299f8;
if(memcmp(g_rom+pc,"\x70\x4e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4e;
render_nz(g_cpu.D[0],4);
slot=14;break;}
case 0x2f4c0: { next=0x2f4c2;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=15;break;}
case 0x2f4c2: { next=0x2f4c6;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=16;break;}
case 0x2f4c6: { next=0x2f4cc;
if(memcmp(g_rom+pc,"\x2f\x3c\x00\x02\xf6\xca",6))return 0;
uint32_t value=0x2f6cau & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=17;break;}
case 0x2f4cc: { next=0x2f4d0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x07",4))return 0;
uint32_t value=0x7u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=18;break;}
case 0x2f4d0: { next=0x2f4d4;
if(memcmp(g_rom+pc,"\x61\x00\x12\x82",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f4d4u);
next=target;
slot=19;break;}
case 0x2f4d4: { next=0x2f4da;
if(memcmp(g_rom+pc,"\x23\xcb\x00\xff\xc4\xa4",6))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=20;break;}
case 0x2f4da: { next=0x2f4e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xe8",6))return 0;
uint32_t target=0x1bce8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f4e0u);
next=target;
slot=21;break;}
case 0x2f4e0: { next=0x2f4e2;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=22;break;}
case 0x2f4e2: { next=0x2f4e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xfa",6))return 0;
uint32_t target=0x28ffau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f4e8u);
next=target;
slot=23;break;}
case 0x2f4e8: { next=0x2f4ee;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x3e\x00\x3e",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (62)));
m68k_write16((uint32_t)(g_cpu.A[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=24;break;}
case 0x2f4ee: { next=0x2f4f0;
if(memcmp(g_rom+pc,"\x2e\x17",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=25;break;}
case 0x2f4f0: { next=0x2f4f8;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=26;break;}
case 0x2f4f8: { next=0x2f4fe;
if(memcmp(g_rom+pc,"\x11\x76\x78\x00\x00\x48",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=27;break;}
case 0x2f4fe: { next=0x2f500;
if(memcmp(g_rom+pc,"\x52\x97",2))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
slot=28;break;}
case 0x2f500: { next=0x2f506;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=29;break;}
case 0x2f506: { next=0x2f50c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x02\x00",6))return 0;
uint32_t value=0x200u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=30;break;}
case 0x2f50c: { next=0x2f510;
if(memcmp(g_rom+pc,"\x31\x40\x00\x2c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=31;break;}
case 0x2f510: { next=0x2f516;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf2",6))return 0;
uint32_t target=0x299f2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f516u);
next=target;
slot=32;break;}
case 0x2f516: { next=0x2f518;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=33;break;}
case 0x2f518: { next=0x2f51a;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=34;break;}
case 0x2f51a: { next=0x2f520;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f520u);
next=target;
slot=35;break;}
case 0x2f520: { next=0x2f526;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f526u);
next=target;
slot=36;break;}
case 0x2f526: { next=0x2f52c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x12",6))return 0;
uint32_t value=0x112u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=37;break;}
case 0x2f52c: { next=0x2f536;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xf5\x8c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2f58cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=38;break;}
case 0x2f536: { next=0x2f53c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f53cu);
next=target;
slot=39;break;}
case 0x2f53c: { next=0x2f53e;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=40;break;}
case 0x2f53e: { next=0x2f540;
if(memcmp(g_rom+pc,"\x52\x8b",2))return 0;
g_cpu.A[3]+=1;
slot=41;break;}
case 0x2f540: { next=0x2f542;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=42;break;}
case 0x2f542: { next=0x2f548;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x00\x00\x09",6))return 0;
uint32_t b=0x9u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=43;break;}
case 0x2f548: { next=0x2f54c;
if(memcmp(g_rom+pc,"\x66\x00\xff\x82",4))return 0;
next=((g_cpu.SR&4)==0)?0x2f4ccu:next;
slot=44;break;}
case 0x2f54c: { next=0x2f54e;
if(memcmp(g_rom+pc,"\x58\x8f",2))return 0;
g_cpu.A[7]+=4;
slot=45;break;}
case 0x2f54e: { next=0x2f550;
if(memcmp(g_rom+pc,"\x26\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=46;break;}
case 0x2f550: { next=0x2f552;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=47;break;}
case 0x2f552: { next=0x2f558;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f558u);
next=target;
slot=48;break;}
case 0x2f558: { next=0x2f55a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=49;break;}
case 0x2f55a: { next=0x2f560;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f560u);
next=target;
slot=50;break;}
case 0x2f560: { next=0x2f564;
if(memcmp(g_rom+pc,"\x20\x2b\x00\x1c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (28)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=51;break;}
case 0x2f564: { next=0x2f56a;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x02\xf6\x1c",6))return 0;
uint32_t b=0x2f61cu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=52;break;}
case 0x2f56a: { next=0x2f56e;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x2f558u:next;
slot=53;break;}
case 0x2f56e: { next=0x2f574;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xec",6))return 0;
uint32_t target=0x28becu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f574u);
next=target;
slot=54;break;}
case 0x2f574: { next=0x2f57a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xb4",6))return 0;
uint32_t target=0x28bb4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f57au);
next=target;
slot=55;break;}
case 0x2f57a: { next=0x2f580;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x60",6))return 0;
uint32_t target=0x28b60u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f580u);
next=target;
slot=56;break;}
case 0x2f580: { next=0x2f584;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x07",4))return 0;
uint32_t value=0x7u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=57;break;}
case 0x2f584: { next=0x2f586;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=58;break;}
case 0x2f586: { next=0x2f58c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x28",6))return 0;
next=0x1c028u;
slot=59;break;}
case 0x2f58c: { next=0x2f590;
if(memcmp(g_rom+pc,"\x2b\x49\x00\x46",4))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (70)),(uint32_t)(value));
render_nz(value,4);
slot=60;break;}
case 0x2f590: { next=0x2f592;
if(memcmp(g_rom+pc,"\x55\x8b",2))return 0;
g_cpu.A[3]-=2;
slot=61;break;}
case 0x2f592: { next=0x2f594;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=62;break;}
case 0x2f594: { next=0x2f596;
if(memcmp(g_rom+pc,"\xe7\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<3;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=63;break;}
case 0x2f596: { next=0x2f598;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=64;break;}
case 0x2f598: { next=0x2f59e;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x02\xf6\x92",6))return 0;
uint32_t value=0x2f692u & 0xffffffffu;
g_cpu.A[3]+=value;
slot=65;break;}
case 0x2f59e: { next=0x2f5a0;
if(memcmp(g_rom+pc,"\x2a\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=66;break;}
case 0x2f5a0: { next=0x2f5a4;
if(memcmp(g_rom+pc,"\x20\x36\x58\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=67;break;}
case 0x2f5a4: { next=0x2f5a6;
if(memcmp(g_rom+pc,"\x58\x85",2))return 0;
uint32_t b=0x4u & 0xffffffffu;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[5]=value;
slot=68;break;}
case 0x2f5a6: { next=0x2f5a8;
if(memcmp(g_rom+pc,"\xe7\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<3;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=69;break;}
case 0x2f5a8: { next=0x2f5aa;
if(memcmp(g_rom+pc,"\x24\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=70;break;}
case 0x2f5aa: { next=0x2f5ac;
if(memcmp(g_rom+pc,"\xd0\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=71;break;}
case 0x2f5ac: { next=0x2f5ae;
if(memcmp(g_rom+pc,"\xd0\x82",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=72;break;}
case 0x2f5ae: { next=0x2f5b2;
if(memcmp(g_rom+pc,"\x22\x36\x58\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (0)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=73;break;}
case 0x2f5b2: { next=0x2f5b4;
if(memcmp(g_rom+pc,"\xe7\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<3;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=74;break;}
case 0x2f5b4: { next=0x2f5b6;
if(memcmp(g_rom+pc,"\x24\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=75;break;}
case 0x2f5b6: { next=0x2f5b8;
if(memcmp(g_rom+pc,"\xe3\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=76;break;}
case 0x2f5b8: { next=0x2f5ba;
if(memcmp(g_rom+pc,"\xd2\x82",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[1]=value;
slot=77;break;}
case 0x2f5ba: { next=0x2f5bc;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=78;break;}
case 0x2f5bc: { next=0x2f5be;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=79;break;}
case 0x2f5be: { next=0x2f5c0;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=80;break;}
case 0x2f5c0: { next=0x2f5c2;
if(memcmp(g_rom+pc,"\x48\x41",2))return 0;
uint32_t value=g_cpu.D[1];
g_cpu.D[1]=(value>>16)|(value<<16);
render_nz(g_cpu.D[1],4);
slot=81;break;}
case 0x2f5c2: { next=0x2f5c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f5c8u);
next=target;
slot=82;break;}
case 0x2f5c8: { next=0x2f5ca;
if(memcmp(g_rom+pc,"\x20\x1b",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=83;break;}
case 0x2f5ca: { next=0x2f5cc;
if(memcmp(g_rom+pc,"\x22\x13",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=84;break;}
case 0x2f5cc: { next=0x2f5ce;
if(memcmp(g_rom+pc,"\x24\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=85;break;}
case 0x2f5ce: { next=0x2f5d0;
if(memcmp(g_rom+pc,"\x26\x01",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=86;break;}
case 0x2f5d0: { next=0x2f5d2;
if(memcmp(g_rom+pc,"\xe2\x82",2))return 0;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[2]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=87;break;}
case 0x2f5d2: { next=0x2f5d4;
if(memcmp(g_rom+pc,"\xe2\x83",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<1;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[3]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=88;break;}
case 0x2f5d4: { next=0x2f5d6;
if(memcmp(g_rom+pc,"\xd0\x82",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=89;break;}
case 0x2f5d6: { next=0x2f5d8;
if(memcmp(g_rom+pc,"\xd2\x83",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[1]=value;
slot=90;break;}
case 0x2f5d8: { next=0x2f5da;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=91;break;}
case 0x2f5da: { next=0x2f5dc;
if(memcmp(g_rom+pc,"\x44\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[1]=value;
slot=92;break;}
case 0x2f5dc: { next=0x2f5e0;
if(memcmp(g_rom+pc,"\x21\x41\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=93;break;}
case 0x2f5e0: { next=0x2f5e2;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=94;break;}
case 0x2f5e2: { next=0x2f5e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f5e8u);
next=target;
slot=95;break;}
case 0x2f5e8: { next=0x2f5ee;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[3]=value;
slot=96;break;}
case 0x2f5ee: { next=0x2f5f0;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=97;break;}
case 0x2f5f0: { next=0x2f5f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f5f6u);
next=target;
slot=98;break;}
case 0x2f5f6: { next=0x2f5fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f5fcu);
next=target;
slot=99;break;}
case 0x2f5fc: { next=0x2f5fe;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=100;break;}
case 0x2f5fe: { next=0x2f600;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=101;break;}
case 0x2f600: { next=0x2f604;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x2f5eeu:next;
slot=102;break;}
case 0x2f604: { next=0x2f60a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f60au);
next=target;
slot=103;break;}
case 0x2f60a: { next=0x2f60e;
if(memcmp(g_rom+pc,"\x22\x6d\x00\x46",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.A[1]=value;
slot=104;break;}
case 0x2f60e: { next=0x2f614;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\xca",6))return 0;
uint32_t target=0x1c1cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f614u);
next=target;
slot=105;break;}
case 0x2f614: { next=0x2f616;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=106;break;}
case 0x2f616: { next=0x2f61c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f61cu);
next=target;
slot=107;break;}
case 0x2f61c: { next=0x2f61e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=108;break;}
case 0x2f61e: { next=0x2f624;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2f624u);
next=target;
slot=109;break;}
case 0x2f624: { next=0x2f62a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=110;break;}
case 0x32166: { next=0x3216c;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x17\x00\xc9",6))return 0;
uint32_t value=0x801700c9u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=111;break;}
case 0x3216c: { next=0x32172;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32172u);
next=target;
slot=112;break;}
case 0x32172: { next=0x3217a;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\xfa\x00\x40",8))return 0;
uint32_t value=0x11efau & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=113;break;}
case 0x3217a: { next=0x32180;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x24\x00\x48",6))return 0;
uint32_t value=0x24u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=114;break;}
case 0x32180: { next=0x32186;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=115;break;}
case 0x32186: { next=0x3218c;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xd5\x00\x10",6))return 0;
uint32_t value=0xd5u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=116;break;}
case 0x3218c: { next=0x32192;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x78\x00\x14",6))return 0;
uint32_t value=0x78u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=117;break;}
case 0x32192: { next=0x32198;
if(memcmp(g_rom+pc,"\x31\x7c\x40\x00\x00\x18",6))return 0;
uint32_t value=0x4000u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=118;break;}
case 0x32198: { next=0x3219c;
if(memcmp(g_rom+pc,"\x42\x68\x00\x1e",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=119;break;}
case 0x3219c: { next=0x321a0;
if(memcmp(g_rom+pc,"\x42\x68\x00\x26",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[0] + (38)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=120;break;}
case 0x321a0: { next=0x321a6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x321a6u);
next=target;
slot=121;break;}
case 0x321a6: { next=0x321ac;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x21\xd0",6))return 0;
uint32_t value=0x321d0u & 0xffffffffu;
g_cpu.A[1]=value;
slot=122;break;}
case 0x321ac: { next=0x321ae;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=123;break;}
case 0x321ae: { next=0x321b2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x321beu;
slot=124;break;}
case 0x321b2: { next=0x321b4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=125;break;}
case 0x321b4: { next=0x321b8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=126;break;}
case 0x321b8: { next=0x321be;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc1\x5c",6))return 0;
next=0x1c15cu;
slot=127;break;}
case 0x321be: { next=0x321c2;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x2c",4))return 0;
uint32_t value=0x2cu & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=128;break;}
case 0x321c2: { next=0x321c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x321c8u);
next=target;
slot=129;break;}
case 0x321c8: { next=0x321ca;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=130;break;}
case 0x321ca: { next=0x321d0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=131;break;}
case 0x32ca2: { next=0x32ca4;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=132;break;}
case 0x32ca4: { next=0x32caa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32caau);
next=target;
slot=133;break;}
case 0x32caa: { next=0x32cac;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=134;break;}
case 0x32cac: { next=0x32cae;
if(memcmp(g_rom+pc,"\x61\x38",2))return 0;
uint32_t target=0x32ce6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32caeu);
next=target;
slot=135;break;}
case 0x32cae: { next=0x32cb4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32cb4u);
next=target;
slot=136;break;}
case 0x32cb4: { next=0x32cb6;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=137;break;}
case 0x32cb6: { next=0x32cb8;
if(memcmp(g_rom+pc,"\x60\x18",2))return 0;
next=(1)?0x32cd0u:next;
slot=138;break;}
case 0x32cd0: { next=0x32cd4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x32ce0u;
slot=139;break;}
case 0x32cd4: { next=0x32cd6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=140;break;}
case 0x32cd6: { next=0x32cda;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=141;break;}
case 0x32cda: { next=0x32ce0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=142;break;}
case 0x32ce0: { next=0x32ce6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd8\x70",6))return 0;
next=0x2d870u;
slot=143;break;}
case 0x32ce6: { next=0x32cec;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\x0b",6))return 0;
uint32_t value=0x10bu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=144;break;}
case 0x32cec: { next=0x32cf0;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=145;break;}
case 0x32cf0: { next=0x32cf6;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x2e\x9a",6))return 0;
uint32_t value=0x32e9au & 0xffffffffu;
g_cpu.A[1]=value;
slot=146;break;}
case 0x32cf6: { next=0x32cfc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32cfcu);
next=target;
slot=147;break;}
case 0x32cfc: { next=0x32d00;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=148;break;}
case 0x32d00: { next=0x32d08;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=149;break;}
case 0x32d08: { next=0x32d0e;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x16\x00\x48",6))return 0;
uint32_t value=0x16u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=150;break;}
case 0x32d0e: { next=0x32d14;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=151;break;}
case 0x32d14: { next=0x32d1a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x99\xf6",6))return 0;
uint32_t target=0x299f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32d1au);
next=target;
slot=152;break;}
case 0x32d1a: { next=0x32d1c;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=153;break;}
case 0x32d1c: { next=0x32d1e;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=154;break;}
case 0x32d1e: { next=0x32d20;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=155;break;}
case 0x32d20: { next=0x32d26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32d26u);
next=target;
slot=156;break;}
case 0x32d26: { next=0x32d28;
if(memcmp(g_rom+pc,"\x20\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[0]=value;
slot=157;break;}
case 0x32d28: { next=0x32d2a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=158;break;}
case 0x32d2a: { next=0x32d2c;
if(memcmp(g_rom+pc,"\x72\x10",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[1],4);
slot=159;break;}
case 0x32d2c: { next=0x32d32;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32d32u);
next=target;
slot=160;break;}
case 0x32d32: { next=0x32d38;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x95\x9a",6))return 0;
next=0x2959au;
slot=161;break;}
case 0x33f9c: { next=0x33fa2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x30\x00\x00",6))return 0;
uint32_t value=0x300000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=162;break;}
case 0x33fa2: { next=0x33fa8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=163;break;}
case 0x33fa8: { next=0x33fb2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xec\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339ecu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=164;break;}
case 0x33fb2: { next=0x33fb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x33fb8u);
next=target;
slot=165;break;}
case 0x33fb8: { next=0x33fbe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=166;break;}
case 0x4c906: { next=0x4c90a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c916u;
slot=167;break;}
case 0x4c90a: { next=0x4c90c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=168;break;}
case 0x4c90c: { next=0x4c910;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=169;break;}
case 0x4c910: { next=0x4c916;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xeb\xf2",6))return 0;
next=0x4ebf2u;
slot=170;break;}
case 0x4c916: { next=0x4c91a;
if(memcmp(g_rom+pc,"\x61\x00\x22\xc6",4))return 0;
uint32_t target=0x4ebdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c91au);
next=target;
slot=171;break;}
case 0x4c91a: { next=0x4c91e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0e",4))return 0;
uint32_t value=0xeu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=172;break;}
case 0x4c91e: { next=0x4c924;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c924u);
next=target;
slot=173;break;}
case 0x4c924: { next=0x4c926;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=174;break;}
case 0x4c926: { next=0x4c92c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c92cu);
next=target;
slot=175;break;}
case 0x4c92c: { next=0x4c932;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x0e",6))return 0;
uint32_t target=0x1b90eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c932u);
next=target;
slot=176;break;}
case 0x4c932: { next=0x4c936;
if(memcmp(g_rom+pc,"\x61\x00\x02\x90",4))return 0;
uint32_t target=0x4cbc4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c936u);
next=target;
slot=177;break;}
case 0x4c936: { next=0x4c93c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x10",6))return 0;
uint32_t value=0x20010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=178;break;}
case 0x4c93c: { next=0x4c940;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c94cu;
slot=179;break;}
case 0x4c940: { next=0x4c942;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=180;break;}
case 0x4c942: { next=0x4c946;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=181;break;}
case 0x4c946: { next=0x4c94c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=182;break;}
case 0x4c94c: { next=0x4c952;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x10",6))return 0;
uint32_t value=0x10010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=183;break;}
case 0x4c952: { next=0x4c956;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c962u;
slot=184;break;}
case 0x4c956: { next=0x4c958;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=185;break;}
case 0x4c958: { next=0x4c95c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=186;break;}
case 0x4c95c: { next=0x4c962;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=187;break;}
case 0x4c962: { next=0x4c966;
if(memcmp(g_rom+pc,"\x61\x00\x02\x60",4))return 0;
uint32_t target=0x4cbc4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c966u);
next=target;
slot=188;break;}
case 0x4c966: { next=0x4c96a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0e",4))return 0;
uint32_t value=0xeu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=189;break;}
case 0x4c96a: { next=0x4c970;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c970u);
next=target;
slot=190;break;}
case 0x4c970: { next=0x4c976;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x10",6))return 0;
uint32_t value=0x10010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=191;break;}
case 0x4c976: { next=0x4c97a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4c986u;
slot=192;break;}
case 0x4c97a: { next=0x4c97c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=193;break;}
case 0x4c97c: { next=0x4c980;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=194;break;}
case 0x4c980: { next=0x4c986;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=195;break;}
case 0x4c986: { next=0x4c988;
if(memcmp(g_rom+pc,"\x70\x5f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5f;
render_nz(g_cpu.D[0],4);
slot=196;break;}
case 0x4c988: { next=0x4c98e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c98eu);
next=target;
slot=197;break;}
case 0x4c98e: { next=0x4c992;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0e",4))return 0;
uint32_t value=0xeu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=198;break;}
case 0x4c992: { next=0x4c998;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c998u);
next=target;
slot=199;break;}
case 0x4c998: { next=0x4c99e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c99eu);
next=target;
slot=200;break;}
case 0x4c99e: { next=0x4c9a2;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=201;break;}
case 0x4c9a2: { next=0x4c9a4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=202;break;}
case 0x4c9a4: { next=0x4c9aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9aau);
next=target;
slot=203;break;}
case 0x4c9aa: { next=0x4c9b0;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xff\xe0\x00",6))return 0;
uint32_t value=0xffffe000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=204;break;}
case 0x4c9b0: { next=0x4c9b4;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=205;break;}
case 0x4c9b4: { next=0x4c9b8;
if(memcmp(g_rom+pc,"\x61\x00\x01\xee",4))return 0;
uint32_t target=0x4cba4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9b8u);
next=target;
slot=206;break;}
case 0x4c9b8: { next=0x4c9be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x9c",6))return 0;
uint32_t target=0x2919cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9beu);
next=target;
slot=207;break;}
case 0x4c9be: { next=0x4c9c4;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xf0",6))return 0;
uint32_t b=0xf0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=208;break;}
case 0x4c9c4: { next=0x4c9c8;
if(memcmp(g_rom+pc,"\x65\x00\xff\xee",4))return 0;
next=((g_cpu.SR&1)!=0)?0x4c9b4u:next;
slot=209;break;}
case 0x4c9c8: { next=0x4c9ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9ceu);
next=target;
slot=210;break;}
case 0x4c9ce: { next=0x4c9d2;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=211;break;}
case 0x4c9d2: { next=0x4c9d6;
if(memcmp(g_rom+pc,"\x32\x36\x08\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=212;break;}
case 0x4c9d6: { next=0x4c9da;
if(memcmp(g_rom+pc,"\x31\x41\x00\x10",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=213;break;}
case 0x4c9da: { next=0x4c9e0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xec",6))return 0;
uint32_t target=0x1c2ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9e0u);
next=target;
slot=214;break;}
case 0x4c9e0: { next=0x4c9e6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=215;break;}
case 0x4c9e6: { next=0x4c9ea;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=216;break;}
case 0x4c9ea: { next=0x4c9ee;
if(memcmp(g_rom+pc,"\x61\x00\x01\xb8",4))return 0;
uint32_t target=0x4cba4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9eeu);
next=target;
slot=217;break;}
case 0x4c9ee: { next=0x4c9f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x9c",6))return 0;
uint32_t target=0x2919cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4c9f4u);
next=target;
slot=218;break;}
case 0x4c9f4: { next=0x4c9fa;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xa0",6))return 0;
uint32_t b=0xa0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=219;break;}
case 0x4c9fa: { next=0x4c9fe;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xee",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x4c9eau:next;
slot=220;break;}
case 0x4c9fe: { next=0x4ca04;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[2]=value;
slot=221;break;}
case 0x4ca04: { next=0x4ca0e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xca\xaa\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4caaau & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=222;break;}
case 0x4ca0e: { next=0x4ca14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca14u);
next=target;
slot=223;break;}
case 0x4ca14: { next=0x4ca1a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=224;break;}
case 0x4ca1a: { next=0x4ca1e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=225;break;}
case 0x4ca1e: { next=0x4ca20;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=226;break;}
case 0x4ca20: { next=0x4ca24;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x56",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (86)),(uint16_t)(value));
render_nz(value,2);
slot=227;break;}
case 0x4ca24: { next=0x4ca28;
if(memcmp(g_rom+pc,"\x61\x00\x01\x7e",4))return 0;
uint32_t target=0x4cba4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca28u);
next=target;
slot=228;break;}
case 0x4ca28: { next=0x4ca2c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x56",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (86)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=229;break;}
case 0x4ca2c: { next=0x4ca2e;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=230;break;}
case 0x4ca2e: { next=0x4ca30;
if(memcmp(g_rom+pc,"\x66\x0a",2))return 0;
next=((g_cpu.SR&4)==0)?0x4ca3au:next;
slot=231;break;}
case 0x4ca30: { next=0x4ca32;
if(memcmp(g_rom+pc,"\x70\x23",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x23;
render_nz(g_cpu.D[0],4);
slot=232;break;}
case 0x4ca32: { next=0x4ca38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca38u);
next=target;
slot=233;break;}
case 0x4ca38: { next=0x4ca3a;
if(memcmp(g_rom+pc,"\x70\x0e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[0],4);
slot=234;break;}
case 0x4ca3a: { next=0x4ca3e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x56",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (86)),(uint16_t)(value));
render_nz(value,2);
slot=235;break;}
case 0x4ca3e: { next=0x4ca44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x9c",6))return 0;
uint32_t target=0x2919cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca44u);
next=target;
slot=236;break;}
case 0x4ca44: { next=0x4ca4a;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x10",6))return 0;
uint32_t b=0x10u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=237;break;}
case 0x4ca4a: { next=0x4ca4e;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xd8",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x4ca24u:next;
slot=238;break;}
case 0x4ca4e: { next=0x4ca52;
if(memcmp(g_rom+pc,"\x61\x00\x01\x54",4))return 0;
uint32_t target=0x4cba4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca52u);
next=target;
slot=239;break;}
case 0x4ca52: { next=0x4ca58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x9c",6))return 0;
uint32_t target=0x2919cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca58u);
next=target;
slot=240;break;}
case 0x4ca58: { next=0x4ca5e;
if(memcmp(g_rom+pc,"\x0c\x80\xff\xff\xff\x66",6))return 0;
uint32_t b=0xffffff66u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=241;break;}
case 0x4ca5e: { next=0x4ca62;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xee",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x4ca4eu:next;
slot=242;break;}
case 0x4ca62: { next=0x4ca66;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\xa4",4))return 0;
uint32_t value=0xa4u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=243;break;}
case 0x4ca66: { next=0x4ca6c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x50",6))return 0;
uint32_t target=0x10b50u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca6cu);
next=target;
slot=244;break;}
case 0x4ca6c: { next=0x4ca6e;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=245;break;}
case 0x4ca6e: { next=0x4ca74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca74u);
next=target;
slot=246;break;}
case 0x4ca74: { next=0x4ca78;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=247;break;}
case 0x4ca78: { next=0x4ca7c;
if(memcmp(g_rom+pc,"\x02\x40\xff\xef",4))return 0;
uint32_t b=0xffefu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=248;break;}
case 0x4ca7c: { next=0x4ca80;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=249;break;}
case 0x4ca80: { next=0x4ca86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca86u);
next=target;
slot=250;break;}
case 0x4ca86: { next=0x4ca8c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca8cu);
next=target;
slot=251;break;}
case 0x4ca8c: { next=0x4ca92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ca92u);
next=target;
slot=252;break;}
case 0x4ca92: { next=0x4ca96;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4caa2u;
slot=253;break;}
case 0x4ca96: { next=0x4ca98;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=254;break;}
case 0x4ca98: { next=0x4ca9c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=255;break;}
case 0x4ca9c: { next=0x4caa2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xf4\xc0",6))return 0;
next=0x2f4c0u;
slot=256;break;}
case 0x4caa2: { next=0x4caa6;
if(memcmp(g_rom+pc,"\x61\x00\x22\x06",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4caa6u);
next=target;
slot=257;break;}
case 0x4caa6: { next=0x4caaa;
if(memcmp(g_rom+pc,"\x60\x00\x22\x56",4))return 0;
next=(1)?0x4ecfeu:next;
slot=258;break;}
case 0x4caaa: { next=0x4cab0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x06\x00\x20",6))return 0;
uint32_t value=0x60020u & 0xffffffffu;
g_cpu.A[3]=value;
slot=259;break;}
case 0x4cab0: { next=0x4cab6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cab6u);
next=target;
slot=260;break;}
case 0x4cab6: { next=0x4cabc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xde",6))return 0;
uint32_t target=0x292deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cabcu);
next=target;
slot=261;break;}
case 0x4cabc: { next=0x4cabe;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=262;break;}
case 0x4cabe: { next=0x4cac4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\xed\xce",6))return 0;
uint32_t value=0x4edceu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=263;break;}
case 0x4cac4: { next=0x4caca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\xfc",6))return 0;
uint32_t target=0x290fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cacau);
next=target;
slot=264;break;}
case 0x4caca: { next=0x4cace;
if(memcmp(g_rom+pc,"\x61\x00\x05\xca",4))return 0;
uint32_t target=0x4d096u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4caceu);
next=target;
slot=265;break;}
case 0x4cace: { next=0x4cad4;
if(memcmp(g_rom+pc,"\x2e\x3c\x00\x04\xed\x7c",6))return 0;
uint32_t value=0x4ed7cu & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=266;break;}
case 0x4cad4: { next=0x4cad8;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=267;break;}
case 0x4cad8: { next=0x4cadc;
if(memcmp(g_rom+pc,"\x2a\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=268;break;}
case 0x4cadc: { next=0x4cade;
if(memcmp(g_rom+pc,"\x58\x80",2))return 0;
uint32_t b=0x4u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=269;break;}
case 0x4cade: { next=0x4cae0;
if(memcmp(g_rom+pc,"\x4a\x85",2))return 0;
uint32_t value=g_cpu.D[5] & 0xffffffffu;
render_nz(value,4);
slot=270;break;}
case 0x4cae0: { next=0x4cae2;
if(memcmp(g_rom+pc,"\x67\x52",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4cb34u:next;
slot=271;break;}
case 0x4cae2: { next=0x4cae6;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=272;break;}
case 0x4cae6: { next=0x4caec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4caecu);
next=target;
slot=273;break;}
case 0x4caec: { next=0x4caf4;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=274;break;}
case 0x4caf4: { next=0x4cafa;
if(memcmp(g_rom+pc,"\x11\x76\x78\x00\x00\x48",6))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0)));
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=275;break;}
case 0x4cafa: { next=0x4cafc;
if(memcmp(g_rom+pc,"\x52\x87",2))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[7]=value;
slot=276;break;}
case 0x4cafc: { next=0x4cb02;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=277;break;}
case 0x4cb02: { next=0x4cb08;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x18\x00\x18",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (24)));
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=278;break;}
case 0x4cb08: { next=0x4cb0a;
if(memcmp(g_rom+pc,"\x53\x46",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[6] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[6]=(g_cpu.D[6]&0xffff0000u)|(uint16_t)(value);
slot=279;break;}
case 0x4cb0a: { next=0x4cb10;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=280;break;}
case 0x4cb10: { next=0x4cb1a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xcb\x7e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4cb7eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=281;break;}
case 0x4cb1a: { next=0x4cb20;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb20u);
next=target;
slot=282;break;}
case 0x4cb20: { next=0x4cb24;
if(memcmp(g_rom+pc,"\x2d\x8b\x08\x14",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=283;break;}
case 0x4cb24: { next=0x4cb2a;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[3]+=value;
slot=284;break;}
case 0x4cb2a: { next=0x4cb2e;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=285;break;}
case 0x4cb2e: { next=0x4cb34;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xca\xd8",6))return 0;
next=0x4cad8u;
slot=286;break;}
case 0x4cb34: { next=0x4cb36;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=287;break;}
case 0x4cb36: { next=0x4cb3c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb3cu);
next=target;
slot=288;break;}
case 0x4cb3c: { next=0x4cb42;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xaf\x9c",6))return 0;
uint32_t target=0xaf9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb42u);
next=target;
slot=289;break;}
case 0x4cb42: { next=0x4cb44;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=290;break;}
case 0x4cb44: { next=0x4cb48;
if(memcmp(g_rom+pc,"\x61\x00\x13\x62",4))return 0;
uint32_t target=0x4dea8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb48u);
next=target;
slot=291;break;}
case 0x4cb48: { next=0x4cb4e;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[2]=value;
slot=292;break;}
case 0x4cb4e: { next=0x4cb50;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=293;break;}
case 0x4cb50: { next=0x4cb56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb56u);
next=target;
slot=294;break;}
case 0x4cb56: { next=0x4cb58;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=295;break;}
case 0x4cb58: { next=0x4cb5c;
if(memcmp(g_rom+pc,"\x08\x07\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=296;break;}
case 0x4cb5c: { next=0x4cb5e;
if(memcmp(g_rom+pc,"\x67\x0c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x4cb6au:next;
slot=297;break;}
case 0x4cb5e: { next=0x4cb62;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=298;break;}
case 0x4cb62: { next=0x4cb66;
if(memcmp(g_rom+pc,"\x06\x40\x00\x0a",4))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=299;break;}
case 0x4cb66: { next=0x4cb6a;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=300;break;}
case 0x4cb6a: { next=0x4cb70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\x70",6))return 0;
uint32_t target=0x28070u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb70u);
next=target;
slot=301;break;}
case 0x4cb70: { next=0x4cb72;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=302;break;}
case 0x4cb72: { next=0x4cb74;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=303;break;}
case 0x4cb74: { next=0x4cb78;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd8",4))return 0;
next=((g_cpu.SR&4)==0)?0x4cb4eu:next;
slot=304;break;}
case 0x4cb78: { next=0x4cb7e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=305;break;}
case 0x4cb7e: { next=0x4cb80;
if(memcmp(g_rom+pc,"\x22\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=306;break;}
case 0x4cb80: { next=0x4cb82;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=307;break;}
case 0x4cb82: { next=0x4cb88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x9a",6))return 0;
uint32_t target=0x2929au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb88u);
next=target;
slot=308;break;}
case 0x4cb88: { next=0x4cb8e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb8eu);
next=target;
slot=309;break;}
case 0x4cb8e: { next=0x4cb90;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=310;break;}
case 0x4cb90: { next=0x4cb96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb96u);
next=target;
slot=311;break;}
case 0x4cb96: { next=0x4cb98;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=312;break;}
case 0x4cb98: { next=0x4cb9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x64",6))return 0;
uint32_t target=0x29664u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cb9eu);
next=target;
slot=313;break;}
case 0x4cb9e: { next=0x4cba4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=314;break;}
case 0x4cba4: { next=0x4cba8;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=315;break;}
case 0x4cba8: { next=0x4cbaa;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=316;break;}
case 0x4cbaa: { next=0x4cbb0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbb0u);
next=target;
slot=317;break;}
case 0x4cbb0: { next=0x4cbb2;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=318;break;}
case 0x4cbb2: { next=0x4cbb4;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=319;break;}
case 0x4cbb4: { next=0x4cbb6;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x4cbbcu:next;
slot=320;break;}
case 0x4cbb6: { next=0x4cbba;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=321;break;}
case 0x4cbba: { next=0x4cbbc;
if(memcmp(g_rom+pc,"\x61\x08",2))return 0;
uint32_t target=0x4cbc4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbbcu);
next=target;
slot=322;break;}
case 0x4cbbc: { next=0x4cbc2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cbc2u);
next=target;
slot=323;break;}
case 0x4cbc2: { next=0x4cbc4;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=324;break;}
case 0x4cbc4: { next=0x4cbc6;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=325;break;}
case 0x4cbc6: { next=0x4cbcc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x81\xa4",6))return 0;
next=0x281a4u;
slot=326;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions73_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions73_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions73_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
