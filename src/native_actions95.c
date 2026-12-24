/* AUTO-GENERATED static C. See generate_actions95.py and ACTION95_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions95_instructions;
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

static const unsigned pcs[]={0x17282,0x17288,0x1728e,0x17294,0x17298,0x1729a,0x1729e,0x172a4,0x17560,0x17742,0x17748,0x1774e,0x178b2,0x178b8,0x178bc,0x178be,0x178c2,0x178c8,0x178cc,0x178ce,0x178d2,0x178d8,0x178de,0x178e4,0x178e8,0x178ea,0x178ee,0x178f4,0x178fa,0x178fe,0x17902,0x17908,0x1790e,0x17910,0x17916,0x17918,0x1791a,0x1791c,0x17922,0x17928,0x1792e,0x17934,0x17956,0x17958,0x1795a,0x17960,0x17962,0x179ca,0x179d0,0x179d6,0x179d8,0x179de,0x179e2,0x179e4,0x179e8,0x179ee,0x179f0,0x179f4,0x179f6,0x17d3a,0x17f50,0x181ba,0x185ee,0x185f4,0x185f6,0x185fc,0x18652,0x186cc,0x554ae,0x554b4};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions95_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x17282:return 2;case 0x17560:return 2;case 0x17748:return 2;case 0x178b2:return 2;case 0x178fa:return 2;case 0x17910:return 2;case 0x17922:return 2;case 0x1792e:return 2;case 0x179d0:return 2;case 0x179f6:return 3;case 0x17d3a:return 2;case 0x17f50:return 2;case 0x181ba:return 2;case 0x18652:return 2;case 0x186cc:return 2;case 0x554ae:return 2;default:return 0;}}
int umk3_native_actions95_step(unsigned pc){if(pc<0x17282||pc>0x554b4)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x17282: { next=0x17288;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x60\x5a",6))return 0;
uint32_t target=0x1605au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17288u);
next=target;
slot=0;break;}
case 0x17288: { next=0x1728e;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[2]=value;
slot=1;break;}
case 0x1728e: { next=0x17294;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[3]=value;
slot=2;break;}
case 0x17294: { next=0x17298;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x172a4u;
slot=3;break;}
case 0x17298: { next=0x1729a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=4;break;}
case 0x1729a: { next=0x1729e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=5;break;}
case 0x1729e: { next=0x172a4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x52\xd6",6))return 0;
next=0x152d6u;
slot=6;break;}
case 0x172a4: { next=0x172aa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5a\x8a",6))return 0;
next=0x15a8au;
slot=7;break;}
case 0x17560: { next=0x17564;
if(memcmp(g_rom+pc,"\x4e\xba\x12\xac",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17564u);
next=target;
slot=8;break;}
case 0x17742: { next=0x17748;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x88\x7a",6))return 0;
uint32_t value=0x1887au & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=9;break;}
case 0x17748: { next=0x1774e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x5c\xf8",6))return 0;
uint32_t target=0x15cf8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1774eu);
next=target;
slot=10;break;}
case 0x1774e: { next=0x17752;
if(memcmp(g_rom+pc,"\x64\x00\x0f\xe4",4))return 0;
next=((g_cpu.SR&1)==0)?0x18734u:next;
slot=11;break;}
case 0x178b2: { next=0x178b8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\xee",6))return 0;
uint32_t target=0x28eeeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x178b8u);
next=target;
slot=12;break;}
case 0x178b8: { next=0x178bc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x178c8u;
slot=13;break;}
case 0x178bc: { next=0x178be;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=14;break;}
case 0x178be: { next=0x178c2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=15;break;}
case 0x178c2: { next=0x178c8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xaa\x00",6))return 0;
next=0x1aa00u;
slot=16;break;}
case 0x178c8: { next=0x178cc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x178d8u;
slot=17;break;}
case 0x178cc: { next=0x178ce;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=18;break;}
case 0x178ce: { next=0x178d2;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=19;break;}
case 0x178d2: { next=0x178d8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x79\x08",6))return 0;
next=0x17908u;
slot=20;break;}
case 0x178d8: { next=0x178de;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\x78\xfa",6))return 0;
uint32_t value=0x178fau & 0xffffffffu;
g_cpu.A[3]=value;
slot=21;break;}
case 0x178de: { next=0x178e4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x50",6))return 0;
uint32_t value=0x50u & 0xffffffffu;
g_cpu.A[2]=value;
slot=22;break;}
case 0x178e4: { next=0x178e8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x178f4u;
slot=23;break;}
case 0x178e8: { next=0x178ea;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=24;break;}
case 0x178ea: { next=0x178ee;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=25;break;}
case 0x178ee: { next=0x178f4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x58\xdc",6))return 0;
next=0x158dcu;
slot=26;break;}
case 0x178f4: { next=0x178fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x59\xc0",6))return 0;
next=0x159c0u;
slot=27;break;}
case 0x178fa: { next=0x178fe;
if(memcmp(g_rom+pc,"\x61\x00\x00\xce",4))return 0;
uint32_t target=0x179cau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x178feu);
next=target;
slot=28;break;}
case 0x178fe: { next=0x17902;
if(memcmp(g_rom+pc,"\x67\x00\xea\x94",4))return 0;
next=((g_cpu.SR&4)!=0)?0x16394u:next;
slot=29;break;}
case 0x17902: { next=0x17908;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x63\x8e",6))return 0;
next=0x1638eu;
slot=30;break;}
case 0x17908: { next=0x1790e;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x20",6))return 0;
uint32_t value=0x20u & 0xffffffffu;
g_cpu.A[2]=value;
slot=31;break;}
case 0x1790e: { next=0x17910;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=32;break;}
case 0x17910: { next=0x17916;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17916u);
next=target;
slot=33;break;}
case 0x17916: { next=0x17918;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=34;break;}
case 0x17918: { next=0x1791a;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=35;break;}
case 0x1791a: { next=0x1791c;
if(memcmp(g_rom+pc,"\x67\x3a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x17956u:next;
slot=36;break;}
case 0x1791c: { next=0x17922;
if(memcmp(g_rom+pc,"\x20\x3c\x08\x00\x07\x00",6))return 0;
uint32_t value=0x8000700u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=37;break;}
case 0x17922: { next=0x17928;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17928u);
next=target;
slot=38;break;}
case 0x17928: { next=0x1792e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x0f\x00",6))return 0;
uint32_t value=0xf00u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=39;break;}
case 0x1792e: { next=0x17934;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17934u);
next=target;
slot=40;break;}
case 0x17934: { next=0x17936;
if(memcmp(g_rom+pc,"\x66\x20",2))return 0;
next=((g_cpu.SR&4)==0)?0x17956u:next;
slot=41;break;}
case 0x17956: { next=0x17958;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=42;break;}
case 0x17958: { next=0x1795a;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=43;break;}
case 0x1795a: { next=0x17960;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=44;break;}
case 0x17960: { next=0x17962;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=45;break;}
case 0x17962: { next=0x17966;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=46;break;}
case 0x179ca: { next=0x179d0;
if(memcmp(g_rom+pc,"\x20\x3c\x08\x00\x07\x00",6))return 0;
uint32_t value=0x8000700u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=47;break;}
case 0x179d0: { next=0x179d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x179d6u);
next=target;
slot=48;break;}
case 0x179d6: { next=0x179d8;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=49;break;}
case 0x179d8: { next=0x179de;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xa0\x3e",6))return 0;
uint32_t value=0xffa03eu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=50;break;}
case 0x179de: { next=0x179e2;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=51;break;}
case 0x179e2: { next=0x179e4;
if(memcmp(g_rom+pc,"\x67\x12",2))return 0;
next=((g_cpu.SR&4)!=0)?0x179f6u:next;
slot=52;break;}
case 0x179e4: { next=0x179e8;
if(memcmp(g_rom+pc,"\x34\x36\x08\x04",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (4)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=53;break;}
case 0x179e8: { next=0x179ee;
if(memcmp(g_rom+pc,"\x02\x82\x00\x00\xff\x00",6))return 0;
uint32_t b=0xff00u & 0xffffffffu;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[2]=value;
render_nz(value,4);
slot=54;break;}
case 0x179ee: { next=0x179f0;
if(memcmp(g_rom+pc,"\xb4\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=55;break;}
case 0x179f0: { next=0x179f4;
if(memcmp(g_rom+pc,"\x66\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)==0)?0x179deu:next;
slot=56;break;}
case 0x179f4: { next=0x179f6;
if(memcmp(g_rom+pc,"\x4a\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
render_nz(value,4);
slot=57;break;}
case 0x179f6: { next=0x179f8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=58;break;}
case 0x17d3a: { next=0x17d3c;
if(memcmp(g_rom+pc,"\x61\x6a",2))return 0;
uint32_t target=0x17da6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17d3cu);
next=target;
slot=59;break;}
case 0x17f50: { next=0x17f54;
if(memcmp(g_rom+pc,"\x4e\xba\x08\xbc",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17f54u);
next=target;
slot=60;break;}
case 0x181ba: { next=0x181be;
if(memcmp(g_rom+pc,"\x4e\xba\x06\x52",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x181beu);
next=target;
slot=61;break;}
case 0x185ee: { next=0x185f4;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x12",6))return 0;
uint32_t value=0x112u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=62;break;}
case 0x185f4: { next=0x185f6;
if(memcmp(g_rom+pc,"\x60\x16",2))return 0;
next=(1)?0x1860cu:next;
slot=63;break;}
case 0x185f6: { next=0x185fc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x11",6))return 0;
uint32_t value=0x111u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=64;break;}
case 0x185fc: { next=0x185fe;
if(memcmp(g_rom+pc,"\x60\x0e",2))return 0;
next=(1)?0x1860cu:next;
slot=65;break;}
case 0x18652: { next=0x18656;
if(memcmp(g_rom+pc,"\x4e\xba\x01\xba",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18656u);
next=target;
slot=66;break;}
case 0x186cc: { next=0x186d0;
if(memcmp(g_rom+pc,"\x4e\xba\x01\x40",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x186d0u);
next=target;
slot=67;break;}
case 0x554ae: { next=0x554b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\x54\xb8",6))return 0;
uint32_t target=0x554b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x554b4u);
next=target;
slot=68;break;}
case 0x554b4: { next=0x554b8;
if(memcmp(g_rom+pc,"\x60\x00\x1c\xb8",4))return 0;
next=(1)?0x5716eu:next;
slot=69;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions95_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions95_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions95_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
