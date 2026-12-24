/* AUTO-GENERATED static C. See generate_cfg51.py and CFG51_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_cfg51_instructions;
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

static const unsigned pcs[]={0x1b2b8,0x1b2bc,0x1b2c0,0x1b2c2,0x1b2c8,0x1b2ce,0x1b2d4,0x1b2d6,0x1b2dc,0x1b2e0,0x1b2e2,0x1b2e6,0x1b3cc,0x1b3ce,0x1b3d0,0x1b3d2,0x1b450,0x1b452,0x1b454,0x1b456,0x1b470,0x1b472,0x1b474,0x1b47a,0x1b47e,0x1b484,0x1b488,0x1b48c,0x1b490,0x1b496,0x1b498,0x1b49e,0x1b4a4,0x1b4a6,0x1b4ac,0x1b4b0,0x1b4b2,0x1b4b6,0x1b532,0x1b538,0x1b53e,0x1b544,0x1b54a,0x1b550,0x1b556,0x1b62a,0x1b630,0x1b632,0x1b638,0x1b63e,0x1b640,0x1b646,0x1b648,0x1b64a,0x1b650,0x1b652,0x1b658,0x1b65e,0x1b660,0x1b662,0x1b666,0x1b668,0x1b66c,0x1b670,0x1b674,0x1b678,0x1b67c,0x1b684,0x1b688,0x1b68a,0x1b68e,0x1b690,0x1b694,0x1b6a8,0x1b6ae,0x1b6b2,0x1b6b4,0x1b6b6,0x1b6bc,0x1b6be,0x1b6c4,0x1b6c8,0x1b6ce,0x1b6d0,0x1b6d6,0x1b6dc,0x1b6de,0x1b6e4,0x1b6e8,0x1b6ee,0x1b6f4,0x1b6fe,0x1b704,0x1b706,0x1b70c,0x1b710,0x1b766,0x1b76a,0x1b76c,0x1b770,0x1b774,0x1b7a8,0x1b7ee,0x1b7f2,0x1b7f4,0x1b7f8,0x1ba92,0x1ba9a,0x1ba9e,0x1baae,0x1bae2,0x1bae8,0x1baee,0x1baf0,0x1baf4,0x1bafa,0x1bb04,0x1bb0a,0x1cfea,0x1cff2,0x1cff6,0x1cffc,0x1d002,0x1d006,0x1d008,0x1d012,0x1d3c8,0x1d3d0,0x1d3d4,0x1d3e4,0x1d3ee,0x1d470,0x1d48c,0x1d490,0x1d498,0x1d4b0,0x1d4b4,0x1d4b6,0x1d4c0,0x1d4d2,0x1d4dc,0x1d67e,0x1d684,0x1d68a,0x1d68e,0x1d698,0x1d6b8,0x1d6c2,0x1d6cc,0x1d6d6,0x1d6ee,0x1d6f4,0x1d6f8,0x1d6fc,0x1d718,0x1d71c,0x1d724,0x1d732,0x1d738,0x1d73e,0x1d742,0x1d748,0x1d74c,0x1d752,0x1d754,0x1d758,0x1d75c,0x1d762,0x1d768,0x1d76c,0x1d772,0x1d776,0x1d7f4,0x1d7fa,0x1d7fe,0x1d808,0x1d892,0x1d898,0x1d89c,0x1d8a6,0x1d8be,0x1d8c4,0x1d8ca,0x1d8ce,0x1d8d8,0x1de4a,0x1de50,0x1de56,0x1de5c,0x1de5e,0x1de68,0x1de80,0x1de8a,0x1deb0,0x1deba,0x1df88,0x1df90,0x1df94,0x1dfa4,0x1dfae,0x1e0dc,0x1e0e6,0x1e0fa,0x1e104,0x1e11a,0x1e124,0x1e12a,0x1e130,0x1e132,0x1e138,0x1e13c,0x1e172,0x1e176,0x1e17e,0x1e18c,0x1e18e,0x1e192,0x1e194,0x1e196,0x1e19a,0x1e19e,0x1e1a2,0x1e1a8,0x1e1ac,0x1e1ae,0x1e1b2,0x1e1b4,0x1e1b6,0x1e1ba,0x1e1bc,0x1e1be,0x1e1c2,0x1e1c6,0x1e1ca,0x1e1d4,0x1e284,0x1e28a,0x1e290,0x1e294,0x1e29a,0x1e2a0,0x1e2a4,0x1e2ae,0x1e33c,0x1e340,0x1e348,0x1e3a4,0x1e3a6,0x1e3ac,0x1e3b0,0x1e3b4,0x1e3ba,0x1e3c0,0x1e3c4,0x1e3ce,0x1e3d4,0x1e3da,0x1e3de,0x1e3e0,0x1e3ea,0x1e3f0,0x1e3f6,0x1e3fa,0x1e3fe,0x1e400,0x1e40a,0x1e426,0x1e42c,0x1e432,0x1e434,0x1e436,0x1e43c,0x1e440,0x1e44a,0x1e47c,0x1e482,0x1e488,0x1e48a,0x1e48c,0x1e492,0x1e496,0x1e49c,0x1e4a2,0x1e4a4,0x1e4a6,0x1e4ac,0x1e4b0,0x1e4b4,0x1e4be,0x1e562,0x1e566,0x1e56a,0x1e56c,0x1e570,0x1e572,0x1e574,0x1e57a,0x1e57c,0x1e57e,0x1e582,0x1e588,0x1e58a,0x1e58c,0x1e58e,0x1e594,0x1e598,0x1e5e2,0x1e5e4,0x1ee82,0x1ee86,0x1ee8a,0x1ee90,0x1ee94,0x1ee96,0x1ee9a,0x1ee9e,0x1eea2,0x1eea4,0x1eeaa,0x1eeac,0x1eeae,0x1eeb2,0x1eeb8,0x1eec2,0x1eec6,0x1eec8,0x1eed0,0x1eeda,0x1eee0,0x1eee6,0x1eee8,0x1eeea,0x1eef0,0x1eef2,0x1eef6,0x1eef8,0x1eefc,0x1ef3a,0x1ef6a,0x1ef6c,0x1ef6e,0x1efb8,0x1efc2,0x1efd8,0x200fa,0x200fc,0x200fe,0x20280,0x219ce,0x219d2,0x21a02,0x21a08,0x21a10,0x21a12,0x21a16,0x21a18,0x21a1e,0x21a22,0x21a26,0x2876e,0x28774,0x28778,0x2877a,0x28780,0x28786,0x2878a,0x2878c,0x28792,0x28796,0x2879a,0x2879c,0x287a2,0x287a4,0x287a6,0x287a8,0x287ac,0x287ae,0x287b4,0x287b8,0x287bc,0x287be,0x287c4,0x29b08,0x2cade,0x2cae2,0x2cae4,0x2cae6,0x2caec,0x2caee,0x2caf2,0x2caf4,0x2caf6,0x2cafa,0x2cafc,0x2cafe,0x2cb02,0x2cb04,0x2cb08,0x2cb0a,0x2cb0e,0x4189c};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_cfg51_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b2b8:return 2;case 0x1b2c2:return 2;case 0x1b2c8:return 2;case 0x1b488:return 2;case 0x1b498:return 2;case 0x1b49e:return 2;case 0x1b538:return 2;case 0x1b53e:return 2;case 0x1b544:return 2;case 0x1b54a:return 2;case 0x1b550:return 2;case 0x1b62a:return 2;case 0x1b632:return 2;case 0x1b640:return 2;case 0x1b648:return 2;case 0x1b64a:return 2;case 0x1b652:return 2;case 0x1b658:return 2;case 0x1b674:return 2;case 0x1b688:return 3;case 0x1b6c8:return 2;case 0x1b6d0:return 2;case 0x1b6de:return 2;case 0x1b6fe:return 2;case 0x1b706:return 2;case 0x1b710:return 3;case 0x1b7a8:return 2;case 0x1bb04:return 2;case 0x1d002:return 2;case 0x1d4b0:return 2;case 0x1d67e:return 2;case 0x1d6f4:return 2;case 0x1d732:return 2;case 0x1d754:return 2;case 0x1d75c:return 2;case 0x1d7f4:return 2;case 0x1d892:return 2;case 0x1d8be:return 2;case 0x1de50:return 2;case 0x1e12a:return 2;case 0x1e132:return 2;case 0x1e18e:return 2;case 0x1e196:return 2;case 0x1e1a2:return 2;case 0x1e1ae:return 2;case 0x1e1b6:return 2;case 0x1e1be:return 2;case 0x1e284:return 2;case 0x1e294:return 2;case 0x1e3ac:return 2;case 0x1e3b4:return 2;case 0x1e3da:return 2;case 0x1e3f6:return 2;case 0x1e40a:return 2;case 0x1e42c:return 2;case 0x1e436:return 2;case 0x1e482:return 2;case 0x1e48c:return 2;case 0x1e49c:return 2;case 0x1e4a6:return 2;case 0x1e574:return 2;case 0x1ee8a:return 2;case 0x1eea4:return 2;case 0x1eeb2:return 2;case 0x1eee0:return 2;case 0x1eeea:return 2;case 0x1eef6:return 3;case 0x1eefc:return 3;case 0x2877a:return 2;case 0x2878c:return 2;case 0x2879c:return 2;case 0x287ae:return 2;case 0x287be:return 2;case 0x2cb0e:return 3;default:return 0;}}
int umk3_native_cfg51_step(unsigned pc){if(pc<0x1b2b8||pc>0x4189c)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1b2b8: { next=0x1b2bc;
if(memcmp(g_rom+pc,"\x61\x00\x05\x04",4))return 0;
uint32_t target=0x1b7beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b2bcu);
next=target;
slot=0;break;}
case 0x1b2bc: { next=0x1b2c0;
if(memcmp(g_rom+pc,"\x2b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (78)),(uint32_t)(value));
render_nz(value,4);
slot=1;break;}
case 0x1b2c0: { next=0x1b2c2;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=2;break;}
case 0x1b2c2: { next=0x1b2c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b2c8u);
next=target;
slot=3;break;}
case 0x1b2c8: { next=0x1b2ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b2ceu);
next=target;
slot=4;break;}
case 0x1b2ce: { next=0x1b2d4;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x02\x00\x6a",6))return 0;
uint32_t value=0x2u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=5;break;}
case 0x1b2d4: { next=0x1b2d6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x1b2d6: { next=0x1b2dc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x01",6))return 0;
uint32_t value=0x101u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=7;break;}
case 0x1b2dc: { next=0x1b2e0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b2ecu;
slot=8;break;}
case 0x1b2e0: { next=0x1b2e2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=9;break;}
case 0x1b2e2: { next=0x1b2e6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=10;break;}
case 0x1b2e6: { next=0x1b2ec;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xf8",6))return 0;
next=0x1bff8u;
slot=11;break;}
case 0x1b3cc: { next=0x1b3ce;
if(memcmp(g_rom+pc,"\x26\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[3]=value;
slot=12;break;}
case 0x1b3ce: { next=0x1b3d0;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=13;break;}
case 0x1b3d0: { next=0x1b3d2;
if(memcmp(g_rom+pc,"\x46\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.D[7]=~value;
render_nz(~value,4);
slot=14;break;}
case 0x1b3d2: { next=0x1b3d4;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=15;break;}
case 0x1b450: { next=0x1b452;
if(memcmp(g_rom+pc,"\x26\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[3]=value;
slot=16;break;}
case 0x1b452: { next=0x1b454;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=17;break;}
case 0x1b454: { next=0x1b456;
if(memcmp(g_rom+pc,"\x46\x87",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.D[7]=~value;
render_nz(~value,4);
slot=18;break;}
case 0x1b456: { next=0x1b458;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=19;break;}
case 0x1b470: { next=0x1b472;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=20;break;}
case 0x1b472: { next=0x1b474;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=21;break;}
case 0x1b474: { next=0x1b47a;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x00",6))return 0;
uint32_t b=0x0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=22;break;}
case 0x1b47a: { next=0x1b47e;
if(memcmp(g_rom+pc,"\x67\x00\x00\xb6",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1b532u:next;
slot=23;break;}
case 0x1b47e: { next=0x1b484;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x01",6))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=24;break;}
case 0x1b484: { next=0x1b488;
if(memcmp(g_rom+pc,"\x66\x00\x00\x9c",4))return 0;
next=((g_cpu.SR&4)==0)?0x1b522u:next;
slot=25;break;}
case 0x1b488: { next=0x1b48c;
if(memcmp(g_rom+pc,"\x61\x00\x03\x34",4))return 0;
uint32_t target=0x1b7beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b48cu);
next=target;
slot=26;break;}
case 0x1b48c: { next=0x1b490;
if(memcmp(g_rom+pc,"\x2b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (78)),(uint32_t)(value));
render_nz(value,4);
slot=27;break;}
case 0x1b490: { next=0x1b496;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x03\x00\x6a",6))return 0;
uint32_t value=0x3u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=28;break;}
case 0x1b496: { next=0x1b498;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=29;break;}
case 0x1b498: { next=0x1b49e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b49eu);
next=target;
slot=30;break;}
case 0x1b49e: { next=0x1b4a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b4a4u);
next=target;
slot=31;break;}
case 0x1b4a4: { next=0x1b4a6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=32;break;}
case 0x1b4a6: { next=0x1b4ac;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x02",6))return 0;
uint32_t value=0x102u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=33;break;}
case 0x1b4ac: { next=0x1b4b0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b4bcu;
slot=34;break;}
case 0x1b4b0: { next=0x1b4b2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=35;break;}
case 0x1b4b2: { next=0x1b4b6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=36;break;}
case 0x1b4b6: { next=0x1b4bc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xf8",6))return 0;
next=0x1bff8u;
slot=37;break;}
case 0x1b532: { next=0x1b538;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=38;break;}
case 0x1b538: { next=0x1b53e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b53eu);
next=target;
slot=39;break;}
case 0x1b53e: { next=0x1b544;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b544u);
next=target;
slot=40;break;}
case 0x1b544: { next=0x1b54a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b54au);
next=target;
slot=41;break;}
case 0x1b54a: { next=0x1b550;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b550u);
next=target;
slot=42;break;}
case 0x1b550: { next=0x1b556;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b556u);
next=target;
slot=43;break;}
case 0x1b556: { next=0x1b55a;
if(memcmp(g_rom+pc,"\x60\x00\xfd\x60",4))return 0;
next=(1)?0x1b2b8u:next;
slot=44;break;}
case 0x1b62a: { next=0x1b630;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x28",6))return 0;
uint32_t target=0x28e28u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b630u);
next=target;
slot=45;break;}
case 0x1b630: { next=0x1b632;
if(memcmp(g_rom+pc,"\x64\x4c",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b67eu:next;
slot=46;break;}
case 0x1b632: { next=0x1b638;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b638u);
next=target;
slot=47;break;}
case 0x1b638: { next=0x1b63e;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x03\x04",6))return 0;
uint32_t b=0x304u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=48;break;}
case 0x1b63e: { next=0x1b640;
if(memcmp(g_rom+pc,"\x67\x3e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1b67eu:next;
slot=49;break;}
case 0x1b640: { next=0x1b646;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xfc",6))return 0;
uint32_t target=0x28dfcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b646u);
next=target;
slot=50;break;}
case 0x1b646: { next=0x1b648;
if(memcmp(g_rom+pc,"\x65\x02",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1b64au:next;
slot=51;break;}
case 0x1b648: { next=0x1b64a;
if(memcmp(g_rom+pc,"\x61\x5e",2))return 0;
uint32_t target=0x1b6a8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b64au);
next=target;
slot=52;break;}
case 0x1b64a: { next=0x1b650;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b650u);
next=target;
slot=53;break;}
case 0x1b650: { next=0x1b652;
if(memcmp(g_rom+pc,"\x64\x16",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b668u:next;
slot=54;break;}
case 0x1b652: { next=0x1b658;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8c\xde",6))return 0;
uint32_t target=0x28cdeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b658u);
next=target;
slot=55;break;}
case 0x1b658: { next=0x1b65e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x70",6))return 0;
uint32_t target=0x29170u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b65eu);
next=target;
slot=56;break;}
case 0x1b65e: { next=0x1b660;
if(memcmp(g_rom+pc,"\x65\x02",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1b662u:next;
slot=57;break;}
case 0x1b660: { next=0x1b662;
if(memcmp(g_rom+pc,"\x3a\x06",2))return 0;
uint32_t value=g_cpu.D[6] & 0xffffu;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=58;break;}
case 0x1b662: { next=0x1b666;
if(memcmp(g_rom+pc,"\x0c\x45\x00\x70",4))return 0;
uint32_t b=0x70u & 0xffffu;
uint32_t a=g_cpu.D[5] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=59;break;}
case 0x1b666: { next=0x1b668;
if(memcmp(g_rom+pc,"\x65\x16",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1b67eu:next;
slot=60;break;}
case 0x1b668: { next=0x1b66c;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x84",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=61;break;}
case 0x1b66c: { next=0x1b670;
if(memcmp(g_rom+pc,"\x20\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[0]=value;
slot=62;break;}
case 0x1b670: { next=0x1b674;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=63;break;}
case 0x1b674: { next=0x1b678;
if(memcmp(g_rom+pc,"\x61\x00\x03\x00",4))return 0;
uint32_t target=0x1b976u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b678u);
next=target;
slot=64;break;}
case 0x1b678: { next=0x1b67c;
if(memcmp(g_rom+pc,"\x4c\xdf\x21\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=65;break;}
case 0x1b67c: { next=0x1b67e;
if(memcmp(g_rom+pc,"\x64\x06",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b684u:next;
slot=66;break;}
case 0x1b684: { next=0x1b688;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=67;break;}
case 0x1b688: { next=0x1b68a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=68;break;}
case 0x1b68a: { next=0x1b68e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b69au;
slot=69;break;}
case 0x1b68e: { next=0x1b690;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=70;break;}
case 0x1b690: { next=0x1b694;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=71;break;}
case 0x1b694: { next=0x1b69a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x07\x90",6))return 0;
next=0x30790u;
slot=72;break;}
case 0x1b6a8: { next=0x1b6ae;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x1e",6))return 0;
uint32_t value=m68k_read16(0xfff51eu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=73;break;}
case 0x1b6ae: { next=0x1b6b2;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=74;break;}
case 0x1b6b2: { next=0x1b6b4;
if(memcmp(g_rom+pc,"\x67\x5c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1b710u:next;
slot=75;break;}
case 0x1b6b4: { next=0x1b6b6;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=76;break;}
case 0x1b6b6: { next=0x1b6bc;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x02\xa2",6))return 0;
uint32_t value=m68k_read16(0xff02a2u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=77;break;}
case 0x1b6bc: { next=0x1b6be;
if(memcmp(g_rom+pc,"\xe5\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=78;break;}
case 0x1b6be: { next=0x1b6c4;
if(memcmp(g_rom+pc,"\x06\x80\x00\x01\xb7\x12",6))return 0;
uint32_t b=0x1b712u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=79;break;}
case 0x1b6c4: { next=0x1b6c8;
if(memcmp(g_rom+pc,"\x30\x36\x08\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=80;break;}
case 0x1b6c8: { next=0x1b6ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b6ceu);
next=target;
slot=81;break;}
case 0x1b6ce: { next=0x1b6d0;
if(memcmp(g_rom+pc,"\x64\x40",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b710u:next;
slot=82;break;}
case 0x1b6d0: { next=0x1b6d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b6d6u);
next=target;
slot=83;break;}
case 0x1b6d6: { next=0x1b6dc;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x10",6))return 0;
uint32_t b=0x610u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=84;break;}
case 0x1b6dc: { next=0x1b6de;
if(memcmp(g_rom+pc,"\x67\x32",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1b710u:next;
slot=85;break;}
case 0x1b6de: { next=0x1b6e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x7e",6))return 0;
uint32_t target=0x1f57eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b6e4u);
next=target;
slot=86;break;}
case 0x1b6e4: { next=0x1b6e8;
if(memcmp(g_rom+pc,"\x65\x00\x00\x2a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1b710u:next;
slot=87;break;}
case 0x1b6e8: { next=0x1b6ee;
if(memcmp(g_rom+pc,"\x23\xdf\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=88;break;}
case 0x1b6ee: { next=0x1b6f4;
if(memcmp(g_rom+pc,"\x23\xdf\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=89;break;}
case 0x1b6f4: { next=0x1b6fe;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xb6\x8a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1b68au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=90;break;}
case 0x1b6fe: { next=0x1b704;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x86\x4e",6))return 0;
uint32_t target=0x4864eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b704u);
next=target;
slot=91;break;}
case 0x1b704: { next=0x1b706;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=92;break;}
case 0x1b706: { next=0x1b70c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b70cu);
next=target;
slot=93;break;}
case 0x1b70c: { next=0x1b710;
if(memcmp(g_rom+pc,"\x60\x00\x12\xfa",4))return 0;
next=(1)?0x1ca08u:next;
slot=94;break;}
case 0x1b710: { next=0x1b712;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=95;break;}
case 0x1b766: { next=0x1b76a;
if(memcmp(g_rom+pc,"\x38\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=96;break;}
case 0x1b76a: { next=0x1b76c;
if(memcmp(g_rom+pc,"\x48\xc4",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffffu;
g_cpu.D[4]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[4],4);
slot=97;break;}
case 0x1b76c: { next=0x1b770;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=98;break;}
case 0x1b770: { next=0x1b774;
if(memcmp(g_rom+pc,"\x36\x2a\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=99;break;}
case 0x1b774: { next=0x1b776;
if(memcmp(g_rom+pc,"\x48\xc3",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
g_cpu.D[3]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[3],4);
slot=100;break;}
case 0x1b7a8: { next=0x1b7ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x28",6))return 0;
uint32_t target=0x28e28u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b7aeu);
next=target;
slot=101;break;}
case 0x1b7ee: { next=0x1b7f2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b7feu;
slot=102;break;}
case 0x1b7f2: { next=0x1b7f4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=103;break;}
case 0x1b7f4: { next=0x1b7f8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=104;break;}
case 0x1b7f8: { next=0x1b7fe;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe5\xe2",6))return 0;
next=0x1e5e2u;
slot=105;break;}
case 0x1ba92: { next=0x1ba9a;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=106;break;}
case 0x1ba9a: { next=0x1ba9e;
if(memcmp(g_rom+pc,"\x66\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)==0)?0x1bab4u:next;
slot=107;break;}
case 0x1ba9e: { next=0x1baa2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x0e",4))return 0;
next=(1)?0x1baaeu:next;
slot=108;break;}
case 0x1baae: { next=0x1bab4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x40\x60",6))return 0;
uint32_t value=0x4060u & 0xffffffffu;
g_cpu.A[1]=value;
slot=109;break;}
case 0x1bae2: { next=0x1bae8;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xf2\x20",6))return 0;
uint32_t value=m68k_read32(0xfff220u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=110;break;}
case 0x1bae8: { next=0x1baee;
if(memcmp(g_rom+pc,"\x22\x39\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.D[1]=value;
render_nz(value,4);
slot=111;break;}
case 0x1baee: { next=0x1baf0;
if(memcmp(g_rom+pc,"\xb1\xc1",2))return 0;
uint32_t raw=g_cpu.D[1] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=112;break;}
case 0x1baf0: { next=0x1baf4;
if(memcmp(g_rom+pc,"\x67\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1bafau:next;
slot=113;break;}
case 0x1baf4: { next=0x1bafa;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xf3\x92",6))return 0;
uint32_t value=m68k_read32(0xfff392u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=114;break;}
case 0x1bafa: { next=0x1bb04;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xbb\x10\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1bb10u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=115;break;}
case 0x1bb04: { next=0x1bb0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\xba",6))return 0;
uint32_t target=0x295bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1bb0au);
next=target;
slot=116;break;}
case 0x1bb0a: { next=0x1bb10;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=117;break;}
case 0x1cfea: { next=0x1cff2;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=118;break;}
case 0x1cff2: { next=0x1cff6;
if(memcmp(g_rom+pc,"\x67\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1d016u:next;
slot=119;break;}
case 0x1cff6: { next=0x1cffc;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=120;break;}
case 0x1cffc: { next=0x1d002;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x0a",6))return 0;
uint32_t value=0x1f30au & 0xffffffffu;
g_cpu.A[3]=value;
slot=121;break;}
case 0x1d002: { next=0x1d006;
if(memcmp(g_rom+pc,"\x61\x00\x1e\xfa",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d006u);
next=target;
slot=122;break;}
case 0x1d006: { next=0x1d008;
if(memcmp(g_rom+pc,"\x64\x0e",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d016u:next;
slot=123;break;}
case 0x1d008: { next=0x1d012;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\xa6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e7a6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=124;break;}
case 0x1d012: { next=0x1d016;
if(memcmp(g_rom+pc,"\x60\x00\x1e\x6e",4))return 0;
next=(1)?0x1ee82u:next;
slot=125;break;}
case 0x1d3c8: { next=0x1d3d0;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=126;break;}
case 0x1d3d0: { next=0x1d3d4;
if(memcmp(g_rom+pc,"\x67\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1d3e4u:next;
slot=127;break;}
case 0x1d3d4: { next=0x1d3d8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x1d3f2u:next;
slot=128;break;}
case 0x1d3e4: { next=0x1d3ee;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc5\xd8\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c5d8u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=129;break;}
case 0x1d3ee: { next=0x1d3f2;
if(memcmp(g_rom+pc,"\x60\x00\x45\xb4",4))return 0;
next=(1)?0x219a4u:next;
slot=130;break;}
case 0x1d470: { next=0x1d476;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb9\xae",6))return 0;
next=0x1b9aeu;
slot=131;break;}
case 0x1d48c: { next=0x1d490;
if(memcmp(g_rom+pc,"\x60\x00\x00\x22",4))return 0;
next=(1)?0x1d4b0u:next;
slot=132;break;}
case 0x1d490: { next=0x1d498;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=133;break;}
case 0x1d498: { next=0x1d49c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x16",4))return 0;
next=((g_cpu.SR&4)==0)?0x1d4b0u:next;
slot=134;break;}
case 0x1d4b0: { next=0x1d4b4;
if(memcmp(g_rom+pc,"\x61\x00\x02\x3c",4))return 0;
uint32_t target=0x1d6eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d4b4u);
next=target;
slot=135;break;}
case 0x1d4b4: { next=0x1d4b6;
if(memcmp(g_rom+pc,"\x65\x1c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d4d2u:next;
slot=136;break;}
case 0x1d4b6: { next=0x1d4c0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc8\xc0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c8c0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=137;break;}
case 0x1d4c0: { next=0x1d4c4;
if(memcmp(g_rom+pc,"\x60\x00\x44\xe2",4))return 0;
next=(1)?0x219a4u:next;
slot=138;break;}
case 0x1d4d2: { next=0x1d4dc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf0\x7c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1f07cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=139;break;}
case 0x1d4dc: { next=0x1d4e0;
if(memcmp(g_rom+pc,"\x60\x00\x19\xa4",4))return 0;
next=(1)?0x1ee82u:next;
slot=140;break;}
case 0x1d67e: { next=0x1d684;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d684u);
next=target;
slot=141;break;}
case 0x1d684: { next=0x1d68a;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x1a",6))return 0;
uint32_t b=0x61au & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=142;break;}
case 0x1d68a: { next=0x1d68e;
if(memcmp(g_rom+pc,"\x67\x00\x18\x48",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=143;break;}
case 0x1d68e: { next=0x1d698;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x44\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e644u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=144;break;}
case 0x1d698: { next=0x1d69c;
if(memcmp(g_rom+pc,"\x60\x00\x17\xe8",4))return 0;
next=(1)?0x1ee82u:next;
slot=145;break;}
case 0x1d6b8: { next=0x1d6c2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\xf6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e6f6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=146;break;}
case 0x1d6c2: { next=0x1d6c6;
if(memcmp(g_rom+pc,"\x60\x00\x17\xbe",4))return 0;
next=(1)?0x1ee82u:next;
slot=147;break;}
case 0x1d6cc: { next=0x1d6d6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x12\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e612u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=148;break;}
case 0x1d6d6: { next=0x1d6da;
if(memcmp(g_rom+pc,"\x60\x00\x17\xaa",4))return 0;
next=(1)?0x1ee82u:next;
slot=149;break;}
case 0x1d6ee: { next=0x1d6f4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x50",6))return 0;
uint32_t value=0x2050u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=150;break;}
case 0x1d6f4: { next=0x1d6f8;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xa6",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d6f8u);
next=target;
slot=151;break;}
case 0x1d6f8: { next=0x1d6fc;
if(memcmp(g_rom+pc,"\x64\x00\x47\xba",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=152;break;}
case 0x1d6fc: { next=0x1d702;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb9\xae",6))return 0;
next=0x1b9aeu;
slot=153;break;}
case 0x1d718: { next=0x1d71c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x38",4))return 0;
next=(1)?0x1d752u:next;
slot=154;break;}
case 0x1d71c: { next=0x1d724;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=155;break;}
case 0x1d724: { next=0x1d728;
if(memcmp(g_rom+pc,"\x66\x00\x00\x2c",4))return 0;
next=((g_cpu.SR&4)==0)?0x1d752u:next;
slot=156;break;}
case 0x1d732: { next=0x1d738;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d738u);
next=target;
slot=157;break;}
case 0x1d738: { next=0x1d73e;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x06",6))return 0;
uint32_t b=0x506u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=158;break;}
case 0x1d73e: { next=0x1d742;
if(memcmp(g_rom+pc,"\x67\x00\x47\x74",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=159;break;}
case 0x1d742: { next=0x1d748;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x00",6))return 0;
uint32_t b=0x600u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=160;break;}
case 0x1d748: { next=0x1d74c;
if(memcmp(g_rom+pc,"\x67\x00\x47\x6a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=161;break;}
case 0x1d74c: { next=0x1d752;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb9\xae",6))return 0;
next=0x1b9aeu;
slot=162;break;}
case 0x1d752: { next=0x1d754;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=163;break;}
case 0x1d754: { next=0x1d758;
if(memcmp(g_rom+pc,"\x61\x00\x0e\x46",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d758u);
next=target;
slot=164;break;}
case 0x1d758: { next=0x1d75c;
if(memcmp(g_rom+pc,"\x64\x00\x47\x5a",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=165;break;}
case 0x1d75c: { next=0x1d762;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d762u);
next=target;
slot=166;break;}
case 0x1d762: { next=0x1d768;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x06",6))return 0;
uint32_t b=0x506u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=167;break;}
case 0x1d768: { next=0x1d76c;
if(memcmp(g_rom+pc,"\x67\x00\x47\x4a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=168;break;}
case 0x1d76c: { next=0x1d772;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x00",6))return 0;
uint32_t b=0x600u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=169;break;}
case 0x1d772: { next=0x1d776;
if(memcmp(g_rom+pc,"\x67\x00\x47\x40",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=170;break;}
case 0x1d776: { next=0x1d77c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb9\xae",6))return 0;
next=0x1b9aeu;
slot=171;break;}
case 0x1d7f4: { next=0x1d7fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d7fau);
next=target;
slot=172;break;}
case 0x1d7fa: { next=0x1d7fe;
if(memcmp(g_rom+pc,"\x65\x00\x16\xd8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=173;break;}
case 0x1d7fe: { next=0x1d808;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x5c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e65cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=174;break;}
case 0x1d808: { next=0x1d80c;
if(memcmp(g_rom+pc,"\x60\x00\x16\x78",4))return 0;
next=(1)?0x1ee82u:next;
slot=175;break;}
case 0x1d892: { next=0x1d898;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xee\xda",6))return 0;
uint32_t target=0x1eedau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d898u);
next=target;
slot=176;break;}
case 0x1d898: { next=0x1d89c;
if(memcmp(g_rom+pc,"\x65\x00\x16\x3a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=177;break;}
case 0x1d89c: { next=0x1d8a6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x44\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e744u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=178;break;}
case 0x1d8a6: { next=0x1d8aa;
if(memcmp(g_rom+pc,"\x60\x00\x15\xda",4))return 0;
next=(1)?0x1ee82u:next;
slot=179;break;}
case 0x1d8be: { next=0x1d8c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d8c4u);
next=target;
slot=180;break;}
case 0x1d8c4: { next=0x1d8ca;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xa0",6))return 0;
uint32_t b=0xa0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=181;break;}
case 0x1d8ca: { next=0x1d8ce;
if(memcmp(g_rom+pc,"\x65\x00\x16\x08",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=182;break;}
case 0x1d8ce: { next=0x1d8d8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x7c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e67cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=183;break;}
case 0x1d8d8: { next=0x1d8dc;
if(memcmp(g_rom+pc,"\x60\x00\x15\xbc",4))return 0;
next=(1)?0x1ee96u:next;
slot=184;break;}
case 0x1de4a: { next=0x1de50;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\xdc",6))return 0;
uint32_t value=0xfff5dcu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=185;break;}
case 0x1de50: { next=0x1de56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1de56u);
next=target;
slot=186;break;}
case 0x1de56: { next=0x1de5c;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x80",6))return 0;
uint32_t b=0x80u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=187;break;}
case 0x1de5c: { next=0x1de5e;
if(memcmp(g_rom+pc,"\x65\x0e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1de6cu:next;
slot=188;break;}
case 0x1de5e: { next=0x1de68;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x02\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e702u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=189;break;}
case 0x1de68: { next=0x1de6c;
if(memcmp(g_rom+pc,"\x60\x00\x10\x18",4))return 0;
next=(1)?0x1ee82u:next;
slot=190;break;}
case 0x1de80: { next=0x1de8a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\xfc\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e6fcu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=191;break;}
case 0x1de8a: { next=0x1de8e;
if(memcmp(g_rom+pc,"\x60\x00\x0f\xf6",4))return 0;
next=(1)?0x1ee82u:next;
slot=192;break;}
case 0x1deb0: { next=0x1deba;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x50\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e650u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=193;break;}
case 0x1deba: { next=0x1debe;
if(memcmp(g_rom+pc,"\x60\x00\x0f\xc6",4))return 0;
next=(1)?0x1ee82u:next;
slot=194;break;}
case 0x1df88: { next=0x1df90;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=195;break;}
case 0x1df90: { next=0x1df94;
if(memcmp(g_rom+pc,"\x67\x00\x00\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1dfa4u:next;
slot=196;break;}
case 0x1df94: { next=0x1df98;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x1dfb2u:next;
slot=197;break;}
case 0x1dfa4: { next=0x1dfae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x05\x54\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20554u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=198;break;}
case 0x1dfae: { next=0x1dfb2;
if(memcmp(g_rom+pc,"\x60\x00\x39\xf4",4))return 0;
next=(1)?0x219a4u:next;
slot=199;break;}
case 0x1e0dc: { next=0x1e0e6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x0e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e70eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=200;break;}
case 0x1e0e6: { next=0x1e0e8;
if(memcmp(g_rom+pc,"\x60\x3c",2))return 0;
next=(1)?0x1e124u:next;
slot=201;break;}
case 0x1e0fa: { next=0x1e104;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x14\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e714u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=202;break;}
case 0x1e104: { next=0x1e106;
if(memcmp(g_rom+pc,"\x60\x1e",2))return 0;
next=(1)?0x1e124u:next;
slot=203;break;}
case 0x1e11a: { next=0x1e124;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x1a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e71au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=204;break;}
case 0x1e124: { next=0x1e12a;
if(memcmp(g_rom+pc,"\x20\x3c\x02\x04\x02\x05",6))return 0;
uint32_t value=0x2040205u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=205;break;}
case 0x1e12a: { next=0x1e130;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e130u);
next=target;
slot=206;break;}
case 0x1e130: { next=0x1e132;
if(memcmp(g_rom+pc,"\x72\xff",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xff;
render_nz(g_cpu.D[1],4);
slot=207;break;}
case 0x1e132: { next=0x1e138;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e138u);
next=target;
slot=208;break;}
case 0x1e138: { next=0x1e13c;
if(memcmp(g_rom+pc,"\x67\x00\x0d\x48",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1ee82u:next;
slot=209;break;}
case 0x1e13c: { next=0x1e140;
if(memcmp(g_rom+pc,"\x60\x00\x0d\x96",4))return 0;
next=(1)?0x1eed4u:next;
slot=210;break;}
case 0x1e172: { next=0x1e176;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2e",4))return 0;
next=(1)?0x1e1a2u:next;
slot=211;break;}
case 0x1e176: { next=0x1e17e;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=212;break;}
case 0x1e17e: { next=0x1e182;
if(memcmp(g_rom+pc,"\x66\x00\x00\x22",4))return 0;
next=((g_cpu.SR&4)==0)?0x1e1a2u:next;
slot=213;break;}
case 0x1e18c: { next=0x1e18e;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=214;break;}
case 0x1e18e: { next=0x1e192;
if(memcmp(g_rom+pc,"\x61\x00\x04\x0c",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e192u);
next=target;
slot=215;break;}
case 0x1e192: { next=0x1e194;
if(memcmp(g_rom+pc,"\x65\x32",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1e1c6u:next;
slot=216;break;}
case 0x1e194: { next=0x1e196;
if(memcmp(g_rom+pc,"\x70\x60",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[0],4);
slot=217;break;}
case 0x1e196: { next=0x1e19a;
if(memcmp(g_rom+pc,"\x61\x00\x04\x04",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e19au);
next=target;
slot=218;break;}
case 0x1e19a: { next=0x1e19e;
if(memcmp(g_rom+pc,"\x64\x00\x3d\x1c",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb8u:next;
slot=219;break;}
case 0x1e19e: { next=0x1e1a2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x26",4))return 0;
next=(1)?0x1e1c6u:next;
slot=220;break;}
case 0x1e1a2: { next=0x1e1a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x76",6))return 0;
uint32_t target=0x1b976u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e1a8u);
next=target;
slot=221;break;}
case 0x1e1a8: { next=0x1e1ac;
if(memcmp(g_rom+pc,"\x64\x00\x3d\x0e",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb8u:next;
slot=222;break;}
case 0x1e1ac: { next=0x1e1ae;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=223;break;}
case 0x1e1ae: { next=0x1e1b2;
if(memcmp(g_rom+pc,"\x61\x00\x03\xec",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e1b2u);
next=target;
slot=224;break;}
case 0x1e1b2: { next=0x1e1b4;
if(memcmp(g_rom+pc,"\x65\x12",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1e1c6u:next;
slot=225;break;}
case 0x1e1b4: { next=0x1e1b6;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=226;break;}
case 0x1e1b6: { next=0x1e1ba;
if(memcmp(g_rom+pc,"\x61\x00\x03\xe4",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e1bau);
next=target;
slot=227;break;}
case 0x1e1ba: { next=0x1e1bc;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1e1c6u:next;
slot=228;break;}
case 0x1e1bc: { next=0x1e1be;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=229;break;}
case 0x1e1be: { next=0x1e1c2;
if(memcmp(g_rom+pc,"\x61\x00\x03\xdc",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e1c2u);
next=target;
slot=230;break;}
case 0x1e1c2: { next=0x1e1c6;
if(memcmp(g_rom+pc,"\x64\x00\x3c\xf4",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb8u:next;
slot=231;break;}
case 0x1e1c6: { next=0x1e1ca;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=232;break;}
case 0x1e1ca: { next=0x1e1d4;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x9c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e69cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=233;break;}
case 0x1e1d4: { next=0x1e1d8;
if(memcmp(g_rom+pc,"\x60\x00\x0c\xac",4))return 0;
next=(1)?0x1ee82u:next;
slot=234;break;}
case 0x1e284: { next=0x1e28a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x66",6))return 0;
uint32_t target=0x1b766u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e28au);
next=target;
slot=235;break;}
case 0x1e28a: { next=0x1e290;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x30",6))return 0;
uint32_t b=0x30u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=236;break;}
case 0x1e290: { next=0x1e294;
if(memcmp(g_rom+pc,"\x62\x00\x0c\x42",4))return 0;
next=((g_cpu.SR&5)==0)?0x1eed4u:next;
slot=237;break;}
case 0x1e294: { next=0x1e29a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e29au);
next=target;
slot=238;break;}
case 0x1e29a: { next=0x1e2a0;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x50",6))return 0;
uint32_t b=0x50u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=239;break;}
case 0x1e2a0: { next=0x1e2a4;
if(memcmp(g_rom+pc,"\x62\x00\x0c\x32",4))return 0;
next=((g_cpu.SR&5)==0)?0x1eed4u:next;
slot=240;break;}
case 0x1e2a4: { next=0x1e2ae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x07\x84\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x30784u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=241;break;}
case 0x1e2ae: { next=0x1e2b2;
if(memcmp(g_rom+pc,"\x60\x00\x0b\xf4",4))return 0;
next=(1)?0x1eea4u:next;
slot=242;break;}
case 0x1e33c: { next=0x1e340;
if(memcmp(g_rom+pc,"\x60\x00\x00\x68",4))return 0;
next=(1)?0x1e3a6u:next;
slot=243;break;}
case 0x1e340: { next=0x1e348;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x58",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0158u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=244;break;}
case 0x1e348: { next=0x1e34c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x5c",4))return 0;
next=((g_cpu.SR&4)==0)?0x1e3a6u:next;
slot=245;break;}
case 0x1e3a4: { next=0x1e3a6;
if(memcmp(g_rom+pc,"\x60\x58",2))return 0;
next=(1)?0x1e3feu:next;
slot=246;break;}
case 0x1e3a6: { next=0x1e3ac;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x20",6))return 0;
uint32_t value=0x1020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=247;break;}
case 0x1e3ac: { next=0x1e3b0;
if(memcmp(g_rom+pc,"\x61\x00\x01\xee",4))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e3b0u);
next=target;
slot=248;break;}
case 0x1e3b0: { next=0x1e3b4;
if(memcmp(g_rom+pc,"\x64\x00\x0b\x22",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=249;break;}
case 0x1e3b4: { next=0x1e3ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e3bau);
next=target;
slot=250;break;}
case 0x1e3ba: { next=0x1e3c0;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x07",6))return 0;
uint32_t b=0x607u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=251;break;}
case 0x1e3c0: { next=0x1e3c4;
if(memcmp(g_rom+pc,"\x67\x00\x0b\x12",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=252;break;}
case 0x1e3c4: { next=0x1e3ce;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x4a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1e74au & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=253;break;}
case 0x1e3ce: { next=0x1e3d4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x20",6))return 0;
uint32_t value=0x1020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=254;break;}
case 0x1e3d4: { next=0x1e3da;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\xaa",6))return 0;
uint32_t value=0x1f3aau & 0xffffffffu;
g_cpu.A[3]=value;
slot=255;break;}
case 0x1e3da: { next=0x1e3de;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x22",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e3deu);
next=target;
slot=256;break;}
case 0x1e3de: { next=0x1e3e0;
if(memcmp(g_rom+pc,"\x65\x1e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1e3feu:next;
slot=257;break;}
case 0x1e3e0: { next=0x1e3ea;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x50\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1e750u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=258;break;}
case 0x1e3ea: { next=0x1e3f0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x20",6))return 0;
uint32_t value=0x1020u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=259;break;}
case 0x1e3f0: { next=0x1e3f6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x90",6))return 0;
uint32_t value=0x1f390u & 0xffffffffu;
g_cpu.A[3]=value;
slot=260;break;}
case 0x1e3f6: { next=0x1e3fa;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x06",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e3fau);
next=target;
slot=261;break;}
case 0x1e3fa: { next=0x1e3fe;
if(memcmp(g_rom+pc,"\x64\x00\x0a\xd8",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=262;break;}
case 0x1e3fe: { next=0x1e400;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=263;break;}
case 0x1e400: { next=0x1e40a;
if(memcmp(g_rom+pc,"\x23\xf9\x00\xff\xc4\xa4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=264;break;}
case 0x1e40a: { next=0x1e40e;
if(memcmp(g_rom+pc,"\x4e\xba\x01\x56",4))return 0;
uint32_t target=0x1e562u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e40eu);
next=target;
slot=265;break;}
case 0x1e426: { next=0x1e42c;
if(memcmp(g_rom+pc,"\x20\x3c\x08\x05\x07\x05",6))return 0;
uint32_t value=0x8050705u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=266;break;}
case 0x1e42c: { next=0x1e432;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e432u);
next=target;
slot=267;break;}
case 0x1e432: { next=0x1e434;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=268;break;}
case 0x1e434: { next=0x1e436;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=269;break;}
case 0x1e436: { next=0x1e43c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e43cu);
next=target;
slot=270;break;}
case 0x1e43c: { next=0x1e440;
if(memcmp(g_rom+pc,"\x66\x00\x0a\x96",4))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=271;break;}
case 0x1e440: { next=0x1e44a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x26\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e726u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=272;break;}
case 0x1e44a: { next=0x1e44e;
if(memcmp(g_rom+pc,"\x60\x00\x0a\x36",4))return 0;
next=(1)?0x1ee82u:next;
slot=273;break;}
case 0x1e47c: { next=0x1e482;
if(memcmp(g_rom+pc,"\x20\x3c\x08\x04\x07\x04",6))return 0;
uint32_t value=0x8040704u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=274;break;}
case 0x1e482: { next=0x1e488;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e488u);
next=target;
slot=275;break;}
case 0x1e488: { next=0x1e48a;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=276;break;}
case 0x1e48a: { next=0x1e48c;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=277;break;}
case 0x1e48c: { next=0x1e492;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e492u);
next=target;
slot=278;break;}
case 0x1e492: { next=0x1e496;
if(memcmp(g_rom+pc,"\x66\x00\x0a\x40",4))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=279;break;}
case 0x1e496: { next=0x1e49c;
if(memcmp(g_rom+pc,"\x20\x3c\x08\x05\x07\x05",6))return 0;
uint32_t value=0x8050705u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=280;break;}
case 0x1e49c: { next=0x1e4a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e4a2u);
next=target;
slot=281;break;}
case 0x1e4a2: { next=0x1e4a4;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=282;break;}
case 0x1e4a4: { next=0x1e4a6;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=283;break;}
case 0x1e4a6: { next=0x1e4ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xca\xde",6))return 0;
uint32_t target=0x2cadeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e4acu);
next=target;
slot=284;break;}
case 0x1e4ac: { next=0x1e4b0;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=285;break;}
case 0x1e4b0: { next=0x1e4b4;
if(memcmp(g_rom+pc,"\x6c\x00\x0a\x22",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x1eed4u:next;
slot=286;break;}
case 0x1e4b4: { next=0x1e4be;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x2c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e72cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=287;break;}
case 0x1e4be: { next=0x1e4c2;
if(memcmp(g_rom+pc,"\x60\x00\x09\xc2",4))return 0;
next=(1)?0x1ee82u:next;
slot=288;break;}
case 0x1e562: { next=0x1e566;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x20",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=289;break;}
case 0x1e566: { next=0x1e56a;
if(memcmp(g_rom+pc,"\x20\x36\x58\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=290;break;}
case 0x1e56a: { next=0x1e56c;
if(memcmp(g_rom+pc,"\x58\x85",2))return 0;
uint32_t b=0x4u & 0xffffffffu;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[5]=value;
slot=291;break;}
case 0x1e56c: { next=0x1e570;
if(memcmp(g_rom+pc,"\x36\x36\x58\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (0)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=292;break;}
case 0x1e570: { next=0x1e572;
if(memcmp(g_rom+pc,"\x48\xc3",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
g_cpu.D[3]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[3],4);
slot=293;break;}
case 0x1e572: { next=0x1e574;
if(memcmp(g_rom+pc,"\x54\x85",2))return 0;
uint32_t b=0x2u & 0xffffffffu;
uint32_t a=g_cpu.D[5] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[5]=value;
slot=294;break;}
case 0x1e574: { next=0x1e57a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e57au);
next=target;
slot=295;break;}
case 0x1e57a: { next=0x1e57c;
if(memcmp(g_rom+pc,"\xb2\x83",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=296;break;}
case 0x1e57c: { next=0x1e57e;
if(memcmp(g_rom+pc,"\x62\x04",2))return 0;
next=((g_cpu.SR&5)==0)?0x1e582u:next;
slot=297;break;}
case 0x1e57e: { next=0x1e582;
if(memcmp(g_rom+pc,"\x4e\xf6\x58\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (0));
slot=298;break;}
case 0x1e582: { next=0x1e588;
if(memcmp(g_rom+pc,"\x0c\x86\x00\x00\x00\x07",6))return 0;
uint32_t b=0x7u & 0xffffffffu;
uint32_t a=g_cpu.D[6] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=299;break;}
case 0x1e588: { next=0x1e58a;
if(memcmp(g_rom+pc,"\x63\x02",2))return 0;
next=((g_cpu.SR&5)!=0)?0x1e58cu:next;
slot=300;break;}
case 0x1e58a: { next=0x1e58c;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=301;break;}
case 0x1e58c: { next=0x1e58e;
if(memcmp(g_rom+pc,"\xe5\x86",2))return 0;
uint32_t a=g_cpu.D[6] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[6]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=302;break;}
case 0x1e58e: { next=0x1e594;
if(memcmp(g_rom+pc,"\x06\x86\x00\x02\x1a\x4c",6))return 0;
uint32_t b=0x21a4cu & 0xffffffffu;
uint32_t a=g_cpu.D[6] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[6]=value;
slot=303;break;}
case 0x1e594: { next=0x1e598;
if(memcmp(g_rom+pc,"\x2c\x36\x68\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[6] + (0)));
g_cpu.D[6]=value;
render_nz(value,4);
slot=304;break;}
case 0x1e598: { next=0x1e59c;
if(memcmp(g_rom+pc,"\x4e\xf6\x68\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[6] + (0));
slot=305;break;}
case 0x1e5e2: { next=0x1e5e4;
if(memcmp(g_rom+pc,"\x70\x17",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x17;
render_nz(g_cpu.D[0],4);
slot=306;break;}
case 0x1e5e4: { next=0x1e5e6;
if(memcmp(g_rom+pc,"\x60\x52",2))return 0;
next=(1)?0x1e638u:next;
slot=307;break;}
case 0x1ee82: { next=0x1ee86;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x04",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
g_cpu.A[7]=base;
slot=308;break;}
case 0x1ee86: { next=0x1ee8a;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.A[5]=value;
slot=309;break;}
case 0x1ee8a: { next=0x1ee90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ee90u);
next=target;
slot=310;break;}
case 0x1ee90: { next=0x1ee94;
if(memcmp(g_rom+pc,"\x4c\xdf\x20\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=311;break;}
case 0x1ee94: { next=0x1ee96;
if(memcmp(g_rom+pc,"\x65\x3e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=312;break;}
case 0x1ee96: { next=0x1ee9a;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=313;break;}
case 0x1ee9a: { next=0x1ee9e;
if(memcmp(g_rom+pc,"\x38\x36\x08\x42",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (66)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=314;break;}
case 0x1ee9e: { next=0x1eea2;
if(memcmp(g_rom+pc,"\x02\x44\x00\x1c",4))return 0;
uint32_t b=0x1cu & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=315;break;}
case 0x1eea2: { next=0x1eea4;
if(memcmp(g_rom+pc,"\x66\x30",2))return 0;
next=((g_cpu.SR&4)==0)?0x1eed4u:next;
slot=316;break;}
case 0x1eea4: { next=0x1eeaa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x3a",6))return 0;
uint32_t target=0x2923au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eeaau);
next=target;
slot=317;break;}
case 0x1eeaa: { next=0x1eeac;
if(memcmp(g_rom+pc,"\x4a\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
render_nz(value,4);
slot=318;break;}
case 0x1eeac: { next=0x1eeae;
if(memcmp(g_rom+pc,"\x67\x26",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=319;break;}
case 0x1eeae: { next=0x1eeb2;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x52",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (82)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=320;break;}
case 0x1eeb2: { next=0x1eeb8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\xba",6))return 0;
uint32_t target=0x295bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eeb8u);
next=target;
slot=321;break;}
case 0x1eeb8: { next=0x1eec2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xca\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1ca08u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=322;break;}
case 0x1eec2: { next=0x1eec6;
if(memcmp(g_rom+pc,"\x22\x36\x08\x18",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (24)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=323;break;}
case 0x1eec6: { next=0x1eec8;
if(memcmp(g_rom+pc,"\x59\x81",2))return 0;
uint32_t b=0x4u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[1]=value;
slot=324;break;}
case 0x1eec8: { next=0x1eed0;
if(memcmp(g_rom+pc,"\x2d\xb9\x00\xff\xc4\xa0\x18\x00",8))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=325;break;}
case 0x1eed0: { next=0x1eed4;
if(memcmp(g_rom+pc,"\x2d\x81\x08\x18",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=326;break;}
case 0x1eeda: { next=0x1eee0;
if(memcmp(g_rom+pc,"\x20\x3c\x07\x00\x08\x00",6))return 0;
uint32_t value=0x7000800u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=327;break;}
case 0x1eee0: { next=0x1eee6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eee6u);
next=target;
slot=328;break;}
case 0x1eee6: { next=0x1eee8;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=329;break;}
case 0x1eee8: { next=0x1eeea;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=330;break;}
case 0x1eeea: { next=0x1eef0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eef0u);
next=target;
slot=331;break;}
case 0x1eef0: { next=0x1eef2;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x1eef8u:next;
slot=332;break;}
case 0x1eef2: { next=0x1eef6;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=333;break;}
case 0x1eef6: { next=0x1eef8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=334;break;}
case 0x1eef8: { next=0x1eefc;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=335;break;}
case 0x1eefc: { next=0x1eefe;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=336;break;}
case 0x1ef3a: { next=0x1ef40;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[3]+=value;
slot=337;break;}
case 0x1ef6a: { next=0x1ef6c;
if(memcmp(g_rom+pc,"\x94\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[2]-=(uint32_t)(int32_t)(int16_t)value;
slot=338;break;}
case 0x1ef6c: { next=0x1ef6e;
if(memcmp(g_rom+pc,"\xb4\xc9",2))return 0;
uint32_t raw=g_cpu.A[1] & 0xffffu;
uint32_t b=(uint32_t)(int32_t)(int16_t)raw;
uint32_t a=g_cpu.A[2];
render_arith(a,b,a-b,4,0,1);
slot=339;break;}
case 0x1ef6e: { next=0x1ef72;
if(memcmp(g_rom+pc,"\x62\x00\xff\xf0",4))return 0;
next=((g_cpu.SR&5)==0)?0x1ef60u:next;
slot=340;break;}
case 0x1efb8: { next=0x1efc2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\xff\xf3\xa8\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0xfff3a8u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=341;break;}
case 0x1efc2: { next=0x1efc4;
if(memcmp(g_rom+pc,"\x60\x1e",2))return 0;
next=(1)?0x1efe2u:next;
slot=342;break;}
case 0x1efd8: { next=0x1efe2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\xff\xf3\xfc\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0xfff3fcu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=343;break;}
case 0x200fa: { next=0x200fc;
if(memcmp(g_rom+pc,"\x70\x70",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[0],4);
slot=344;break;}
case 0x200fc: { next=0x200fe;
if(memcmp(g_rom+pc,"\x72\x70",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x70;
render_nz(g_cpu.D[1],4);
slot=345;break;}
case 0x200fe: { next=0x20102;
if(memcmp(g_rom+pc,"\x60\x00\xe4\x9c",4))return 0;
next=(1)?0x1e59cu:next;
slot=346;break;}
case 0x20280: { next=0x20284;
if(memcmp(g_rom+pc,"\x60\x00\x1c\x2c",4))return 0;
next=(1)?0x21eaeu:next;
slot=347;break;}
case 0x219ce: { next=0x219d2;
if(memcmp(g_rom+pc,"\xbe\xab\xff\xfc",4))return 0;
uint32_t b=m68k_read32((uint32_t)(g_cpu.A[3] + (-4)));
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=348;break;}
case 0x219d2: { next=0x219d4;
if(memcmp(g_rom+pc,"\x67\x0e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x219e2u:next;
slot=349;break;}
case 0x21a02: { next=0x21a08;
if(memcmp(g_rom+pc,"\x2c\x79\x00\xff\xc4\xa4",6))return 0;
uint32_t value=m68k_read32(0xffc4a4u);
g_cpu.A[6]=value;
slot=350;break;}
case 0x21a08: { next=0x21a10;
if(memcmp(g_rom+pc,"\x23\xee\x00\x0a\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (10)));
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=351;break;}
case 0x21a10: { next=0x21a12;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=352;break;}
case 0x21a12: { next=0x21a16;
if(memcmp(g_rom+pc,"\x30\x2e\x00\x04",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (4)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=353;break;}
case 0x21a16: { next=0x21a18;
if(memcmp(g_rom+pc,"\xe5\x80",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=354;break;}
case 0x21a18: { next=0x21a1e;
if(memcmp(g_rom+pc,"\x06\x80\x00\x02\x1a\x4c",6))return 0;
uint32_t b=0x21a4cu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=355;break;}
case 0x21a1e: { next=0x21a22;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=356;break;}
case 0x21a22: { next=0x21a26;
if(memcmp(g_rom+pc,"\x20\x36\x08\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=357;break;}
case 0x21a26: { next=0x21a2a;
if(memcmp(g_rom+pc,"\x4e\xf6\x08\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0));
slot=358;break;}
case 0x2876e: { next=0x28774;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xff\xc0\x00",6))return 0;
uint32_t value=0xffffc000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=359;break;}
case 0x28774: { next=0x28778;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=360;break;}
case 0x28778: { next=0x2877a;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=361;break;}
case 0x2877a: { next=0x28780;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28780u);
next=target;
slot=362;break;}
case 0x28780: { next=0x28786;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x20\x00",6))return 0;
uint32_t value=0x2000u & 0xffffffffu;
g_cpu.A[2]=value;
slot=363;break;}
case 0x28786: { next=0x2878a;
if(memcmp(g_rom+pc,"\x21\x4a\x00\x04",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=364;break;}
case 0x2878a: { next=0x2878c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=365;break;}
case 0x2878c: { next=0x28792;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x28792u);
next=target;
slot=366;break;}
case 0x28792: { next=0x28796;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=367;break;}
case 0x28796: { next=0x2879a;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xf2",4))return 0;
next=((g_cpu.SR&8)!=0)?0x2878au:next;
slot=368;break;}
case 0x2879a: { next=0x2879c;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=369;break;}
case 0x2879c: { next=0x287a2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x287a2u);
next=target;
slot=370;break;}
case 0x287a2: { next=0x287a4;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=371;break;}
case 0x287a4: { next=0x287a6;
if(memcmp(g_rom+pc,"\x44\x87",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[7]=value;
slot=372;break;}
case 0x287a6: { next=0x287a8;
if(memcmp(g_rom+pc,"\x24\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[2]=value;
slot=373;break;}
case 0x287a8: { next=0x287ac;
if(memcmp(g_rom+pc,"\x21\x4a\x00\x04",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=374;break;}
case 0x287ac: { next=0x287ae;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=375;break;}
case 0x287ae: { next=0x287b4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x287b4u);
next=target;
slot=376;break;}
case 0x287b4: { next=0x287b8;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=377;break;}
case 0x287b8: { next=0x287bc;
if(memcmp(g_rom+pc,"\x6a\x00\xff\xf2",4))return 0;
next=((g_cpu.SR&8)==0)?0x287acu:next;
slot=378;break;}
case 0x287bc: { next=0x287be;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=379;break;}
case 0x287be: { next=0x287c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x287c4u);
next=target;
slot=380;break;}
case 0x287c4: { next=0x287ca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x87\x80",6))return 0;
next=0x28780u;
slot=381;break;}
case 0x29b08: { next=0x29b0a;
if(memcmp(g_rom+pc,"\x70\x2e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2e;
render_nz(g_cpu.D[0],4);
slot=382;break;}
case 0x2cade: { next=0x2cae2;
if(memcmp(g_rom+pc,"\x48\xe7\x78\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=383;break;}
case 0x2cae2: { next=0x2cae4;
if(memcmp(g_rom+pc,"\x48\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[0]=(uint32_t)(int32_t)(int16_t)value;
render_nz(g_cpu.D[0],4);
slot=384;break;}
case 0x2cae4: { next=0x2cae6;
if(memcmp(g_rom+pc,"\xc0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=385;break;}
case 0x2cae6: { next=0x2caec;
if(memcmp(g_rom+pc,"\x24\x3c\x00\xff\xa0\x3e",6))return 0;
uint32_t value=0xffa03eu & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=386;break;}
case 0x2caec: { next=0x2caee;
if(memcmp(g_rom+pc,"\x76\x00",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[3],4);
slot=387;break;}
case 0x2caee: { next=0x2caf2;
if(memcmp(g_rom+pc,"\x24\x36\x28\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[2] + (0)));
g_cpu.D[2]=value;
render_nz(value,4);
slot=388;break;}
case 0x2caf2: { next=0x2caf4;
if(memcmp(g_rom+pc,"\x67\x14",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2cb08u:next;
slot=389;break;}
case 0x2caf4: { next=0x2caf6;
if(memcmp(g_rom+pc,"\x78\x00",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[4],4);
slot=390;break;}
case 0x2caf6: { next=0x2cafa;
if(memcmp(g_rom+pc,"\x38\x36\x28\x04",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[2] + (4)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=391;break;}
case 0x2cafa: { next=0x2cafc;
if(memcmp(g_rom+pc,"\xc8\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[4]=value;
render_nz(value,4);
slot=392;break;}
case 0x2cafc: { next=0x2cafe;
if(memcmp(g_rom+pc,"\xb8\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=g_cpu.D[4] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=393;break;}
case 0x2cafe: { next=0x2cb02;
if(memcmp(g_rom+pc,"\x66\x00\xff\xee",4))return 0;
next=((g_cpu.SR&4)==0)?0x2caeeu:next;
slot=394;break;}
case 0x2cb02: { next=0x2cb04;
if(memcmp(g_rom+pc,"\x52\x43",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=395;break;}
case 0x2cb04: { next=0x2cb08;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe8",4))return 0;
next=(1)?0x2caeeu:next;
slot=396;break;}
case 0x2cb08: { next=0x2cb0a;
if(memcmp(g_rom+pc,"\x30\x03",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=397;break;}
case 0x2cb0a: { next=0x2cb0e;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x1e",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.D[4]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=398;break;}
case 0x2cb0e: { next=0x2cb10;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=399;break;}
case 0x4189c: { next=0x4189e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=400;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_cfg51_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_cfg51_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("cfg51_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
