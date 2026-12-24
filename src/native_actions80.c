/* AUTO-GENERATED static C. See generate_actions80.py and ACTION80_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions80_instructions;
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

static const unsigned pcs[]={0x17cea,0x17cee,0x17cf0,0x17cf4,0x17d20,0x17d26,0x17d2c,0x17d30,0x18428,0x1842c,0x18430,0x18436,0x1843a,0x18440,0x18444,0x18448,0x1844c,0x185e8,0x18cc2,0x18cc4,0x18cc8,0x18cca,0x18cce,0x18d5a,0x18d60,0x18d66,0x18d68,0x18d6a,0x19cec,0x19cee,0x1a1a0,0x1a1a2,0x1a1ee,0x1a25c,0x1a262,0x1a268,0x1a26e,0x1a270,0x1a276,0x1a27a,0x1a27c,0x1a280,0x1a5e8,0x1a5ea,0x1a5f0,0x1a5f6,0x1a5fc,0x1a602,0x1a604,0x1a60a,0x1a60e,0x1a610,0x1a614,0x2387e,0x23880,0x23882,0x23888,0x2388e,0x23892,0x23896,0x23898,0x2389c,0x29abe,0x29ac0,0x29ac2,0x29ac8,0x29d64,0x29d6a,0x29d6c,0x29d72,0x29d78,0x29d7e,0x29d84,0x29d8a,0x29d8c,0x29d92,0x29d94,0x29d98,0x29d9a,0x29d9e,0x2a2fc,0x2a382,0x2a8a0,0x2a8a2,0x2a8a4,0x2a8aa,0x2a8ac,0x2a934,0x2a950,0x2a98c,0x2a990,0x2a9de,0x2aa1e,0x2b37a,0x2b37e,0x2b3bc,0x2b400,0x2e016,0x2e01c,0x2e01e,0x2e020,0x2e024,0x2e07a,0x2e080,0x2e084,0x2e08a,0x2e08c,0x2e08e,0x2e094,0x2e09a,0x2e09e,0x2e0a4,0x2e0aa,0x2e0ac,0x2e0b2,0x2e0b6,0x2e0bc,0x2e0c0,0x2e0c2,0x2e0c8,0x2e0ce,0x2e0d4,0x2e0d6,0x2e0dc,0x2e0e2,0x2e0e6,0x2e0ea,0x2e0ec,0x2e0f0,0x2e0f2,0x2e0f4,0x2e0f6,0x2e0f8,0x2e0fc,0x2e0fe,0x2e102,0x2e608,0x2e60e,0x2ead0,0x2eb20,0x2eb62,0x2eb68,0x2eb6e,0x2eb74,0x2eb7a,0x2eb7e,0x2eb80,0x2f8be,0x30104,0x3010a,0x3010e,0x30112,0x30116,0x30120,0x30126,0x30128,0x3012c,0x3012e,0x30132,0x301f8,0x301fc,0x30202,0x30206,0x33414,0x33438,0x335a6,0x335ae,0x34134,0x358f2,0x3c6f8,0x3c6fe,0x4cc18,0x4cc8e,0x4cc92,0x4ec12,0x55878,0x5587a,0x568d0,0x568d2,0x568d4,0x568d8,0x568de,0x568e0,0x568e6,0x56a6e,0x56a74,0x56a78,0x56a7e,0x56a80,0x56b08,0x56dac,0x6685c,0x6685e,0x66864,0x6686a,0x6686e,0x66872,0x66876,0x66894,0x6689a,0x6689c,0x668a2,0x668a8,0x668ac,0x668b0,0x668b4,0x668b8,0x668ba,0x668bc,0x668c0,0x668c4,0x668c8,0x668ca,0x668ce,0x668d2,0x668d4,0x668d8,0x668de,0x668e0,0x668e6,0x668ea,0x668ec,0x668f2,0x668f8,0x66910,0x66914,0x66918,0x6691a,0x6691e,0x66922,0x66924,0x66928,0x6692c,0x6692e,0x66932,0x66934,0x6693a,0x66940,0x66946,0x6694a,0x669aa,0x669ac,0x669b0,0x669b2,0x669b4,0x669ba,0x669bc,0x669be,0x669c6,0x669c8,0x669cc,0x669ce,0x669d0,0x669d6,0x669d8,0x669e0,0x669e6,0x66a8e,0x66a94,0x66a98,0x66a9e,0x66aa0,0x66aa4,0x66aa6,0x66aa8,0x66aac,0x66aae,0x66ab0,0x66ab2,0x66ab4,0x66ab6,0x66aba,0x66abc,0x66abe,0x66ac4,0x66aca,0x66ad0,0x66ad6,0x66adc,0x66ae0,0x66ae4,0x66ae6,0x66ae8,0x66aee,0x66af0,0x66af6,0x66af8,0x66afc,0x66b00,0x67522,0x67528,0x6752a,0x67530,0x67534,0x6753a,0x6753c,0x67542,0x67544,0x6754a,0x6754c,0x67552,0x67554,0x67556,0x67558,0x6755c,0x6755e,0x67560,0x67564,0x67566,0x67568,0x6756a,0x67570,0x67576,0x6757a,0x6757c,0x67580,0x67586,0x67588,0x67590,0x67598,0x6759a,0x6759e,0x675a2,0x675a4,0x675aa,0x675ac,0x675b2,0x675b6,0x675ba,0x675c0,0x675c2,0x675c8,0x675ca,0x675d0,0x675d2,0x675d4,0x675d6,0x675d8,0x675da,0x675dc,0x675e0,0x675e2,0x675e4,0x675e6,0x675ec,0x675f2,0x675f6,0x675f8,0x675fc,0x67602,0x67604,0x6760c,0x67614,0x67616,0x6761a,0x6761e,0x6772c,0x67736,0x67738,0x6775e,0x67768,0x6776e,0x67772,0x67774,0x6777a,0x6777e,0x67782,0x67784,0x6778a,0x6778e,0x67790,0x67796,0x6779a,0x6779e,0x677bc,0x677c0,0x677c4,0x677c8};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions80_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x17d20:return 2;case 0x18430:return 2;case 0x1843a:return 2;case 0x18444:return 2;case 0x18d5a:return 2;case 0x18d60:return 2;case 0x18d6a:return 2;case 0x1a5ea:return 2;case 0x29ac2:return 2;case 0x29ac8:return 3;case 0x29d72:return 2;case 0x29d7e:return 2;case 0x29d84:return 2;case 0x29d8c:return 2;case 0x2a990:return 3;case 0x2e084:return 2;case 0x2e08e:return 2;case 0x2e094:return 2;case 0x2e0a4:return 2;case 0x2e0c2:return 2;case 0x2e0ce:return 2;case 0x2e0d6:return 2;case 0x2e0dc:return 2;case 0x2eb62:return 2;case 0x2eb68:return 2;case 0x2eb6e:return 2;case 0x2eb80:return 2;case 0x3010a:return 2;case 0x30112:return 2;case 0x30120:return 2;case 0x30206:return 3;case 0x33438:return 2;case 0x3c6fe:return 3;case 0x4cc18:return 2;case 0x4cc8e:return 2;case 0x4ec12:return 2;case 0x5587a:return 2;case 0x568e0:return 2;case 0x66876:return 2;case 0x668b8:return 2;case 0x668ba:return 3;case 0x668d8:return 2;case 0x668f8:return 3;case 0x6692e:return 2;case 0x66b00:return 3;case 0x67598:return 3;case 0x675a2:return 3;case 0x67614:return 3;case 0x6761e:return 3;case 0x6776e:return 2;case 0x67772:return 3;case 0x6777e:return 2;case 0x67782:return 3;case 0x6778a:return 2;case 0x6778e:return 3;case 0x6779a:return 2;case 0x6779e:return 3;case 0x677bc:return 2;case 0x677c0:return 2;case 0x677c4:return 2;case 0x677c8:return 2;default:return 0;}}
int umk3_native_actions80_step(unsigned pc){if(pc<0x17cea||pc>0x677c8)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x17cea: { next=0x17cee;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x17cfau;
slot=0;break;}
case 0x17cee: { next=0x17cf0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=1;break;}
case 0x17cf0: { next=0x17cf4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=2;break;}
case 0x17cf4: { next=0x17cfa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x56\x7a",6))return 0;
next=0x1567au;
slot=3;break;}
case 0x17d20: { next=0x17d26;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xbe",6))return 0;
uint32_t target=0x298beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x17d26u);
next=target;
slot=4;break;}
case 0x17d26: { next=0x17d2c;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x10",6))return 0;
uint32_t b=0x10u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=5;break;}
case 0x17d2c: { next=0x17d30;
if(memcmp(g_rom+pc,"\x65\x00\xde\x94",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15bc2u:next;
slot=6;break;}
case 0x17d30: { next=0x17d36;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5b\x60",6))return 0;
next=0x15b60u;
slot=7;break;}
case 0x18428: { next=0x1842c;
if(memcmp(g_rom+pc,"\x00\x01\x5f\xca",4))return 0;
uint32_t b=0xcau & 0xffu;
uint32_t a=g_cpu.D[1] & 0xffu;
uint32_t value=a|b;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=8;break;}
case 0x1842c: { next=0x18430;
if(memcmp(g_rom+pc,"\x00\x01\x5f\xca",4))return 0;
uint32_t b=0xcau & 0xffu;
uint32_t a=g_cpu.D[1] & 0xffu;
uint32_t value=a|b;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=9;break;}
case 0x18430: { next=0x18436;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x2a",6))return 0;
uint32_t target=0x1632au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18436u);
next=target;
slot=10;break;}
case 0x18436: { next=0x1843a;
if(memcmp(g_rom+pc,"\x64\x00\x02\xfc",4))return 0;
next=((g_cpu.SR&1)==0)?0x18734u:next;
slot=11;break;}
case 0x1843a: { next=0x18440;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x5c",6))return 0;
uint32_t target=0x1635cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18440u);
next=target;
slot=12;break;}
case 0x18440: { next=0x18444;
if(memcmp(g_rom+pc,"\x65\x00\xd6\x9e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x15ae0u:next;
slot=13;break;}
case 0x18444: { next=0x18448;
if(memcmp(g_rom+pc,"\x4e\xba\x03\xc8",4))return 0;
uint32_t target=0x1880eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18448u);
next=target;
slot=14;break;}
case 0x18448: { next=0x1844c;
if(memcmp(g_rom+pc,"\x00\x01\x60\x70",4))return 0;
uint32_t b=0x70u & 0xffu;
uint32_t a=g_cpu.D[1] & 0xffu;
uint32_t value=a|b;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=15;break;}
case 0x1844c: { next=0x18450;
if(memcmp(g_rom+pc,"\x00\x01\x5a\xe0",4))return 0;
uint32_t b=0xe0u & 0xffu;
uint32_t a=g_cpu.D[1] & 0xffu;
uint32_t value=a|b;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=16;break;}
case 0x185e8: { next=0x185ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x55\x54",6))return 0;
next=0x15554u;
slot=17;break;}
case 0x18cc2: { next=0x18cc4;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=18;break;}
case 0x18cc4: { next=0x18cc8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18cd4u;
slot=19;break;}
case 0x18cc8: { next=0x18cca;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=20;break;}
case 0x18cca: { next=0x18cce;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=21;break;}
case 0x18cce: { next=0x18cd4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x9b\x10",6))return 0;
next=0x29b10u;
slot=22;break;}
case 0x18d5a: { next=0x18d60;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d60u);
next=target;
slot=23;break;}
case 0x18d60: { next=0x18d66;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d66u);
next=target;
slot=24;break;}
case 0x18d66: { next=0x18d68;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=25;break;}
case 0x18d68: { next=0x18d6a;
if(memcmp(g_rom+pc,"\x70\x90",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x90;
render_nz(g_cpu.D[0],4);
slot=26;break;}
case 0x18d6a: { next=0x18d70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18d70u);
next=target;
slot=27;break;}
case 0x19cec: { next=0x19cee;
if(memcmp(g_rom+pc,"\x70\x4b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4b;
render_nz(g_cpu.D[0],4);
slot=28;break;}
case 0x19cee: { next=0x19cf0;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x19d00u:next;
slot=29;break;}
case 0x1a1a0: { next=0x1a1a2;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=30;break;}
case 0x1a1a2: { next=0x1a1a8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x89\xae",6))return 0;
next=0x289aeu;
slot=31;break;}
case 0x1a1ee: { next=0x1a1f2;
if(memcmp(g_rom+pc,"\x60\x00\x05\x12",4))return 0;
next=(1)?0x1a702u:next;
slot=32;break;}
case 0x1a25c: { next=0x1a262;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=33;break;}
case 0x1a262: { next=0x1a268;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfc\x00\x00",6))return 0;
uint32_t value=0xfffc0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=34;break;}
case 0x1a268: { next=0x1a26e;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=35;break;}
case 0x1a26e: { next=0x1a270;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=36;break;}
case 0x1a270: { next=0x1a276;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=37;break;}
case 0x1a276: { next=0x1a27a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a286u;
slot=38;break;}
case 0x1a27a: { next=0x1a27c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=39;break;}
case 0x1a27c: { next=0x1a280;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x1a280: { next=0x1a286;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=41;break;}
case 0x1a5e8: { next=0x1a5ea;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x1a5ea: { next=0x1a5f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1a5f0u);
next=target;
slot=43;break;}
case 0x1a5f0: { next=0x1a5f6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=44;break;}
case 0x1a5f6: { next=0x1a5fc;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfd\x00\x00",6))return 0;
uint32_t value=0xfffd0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=45;break;}
case 0x1a5fc: { next=0x1a602;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x50\x00",6))return 0;
uint32_t value=0x5000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=46;break;}
case 0x1a602: { next=0x1a604;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=47;break;}
case 0x1a604: { next=0x1a60a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=48;break;}
case 0x1a60a: { next=0x1a60e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1a61au;
slot=49;break;}
case 0x1a60e: { next=0x1a610;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=50;break;}
case 0x1a610: { next=0x1a614;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=51;break;}
case 0x1a614: { next=0x1a61a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=52;break;}
case 0x2387e: { next=0x23880;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=53;break;}
case 0x23880: { next=0x23882;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=54;break;}
case 0x23882: { next=0x23888;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=55;break;}
case 0x23888: { next=0x2388e;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=56;break;}
case 0x2388e: { next=0x23892;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=57;break;}
case 0x23892: { next=0x23896;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x238a2u;
slot=58;break;}
case 0x23896: { next=0x23898;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=59;break;}
case 0x23898: { next=0x2389c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=60;break;}
case 0x2389c: { next=0x238a2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=61;break;}
case 0x29abe: { next=0x29ac0;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=62;break;}
case 0x29ac0: { next=0x29ac2;
if(memcmp(g_rom+pc,"\x72\xff",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xff;
render_nz(g_cpu.D[1],4);
slot=63;break;}
case 0x29ac2: { next=0x29ac8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x22",6))return 0;
uint32_t target=0x14522u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29ac8u);
next=target;
slot=64;break;}
case 0x29ac8: { next=0x29aca;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=65;break;}
case 0x29d64: { next=0x29d6a;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x04\x00\x2c",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (4)));
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=66;break;}
case 0x29d6a: { next=0x29d6c;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=67;break;}
case 0x29d6c: { next=0x29d72;
if(memcmp(g_rom+pc,"\x3b\x7c\x00\x25\x00\x3e",6))return 0;
uint32_t value=0x25u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=68;break;}
case 0x29d72: { next=0x29d78;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x0e",6))return 0;
uint32_t target=0x2bb0eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d78u);
next=target;
slot=69;break;}
case 0x29d78: { next=0x29d7e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[1]=value;
slot=70;break;}
case 0x29d7e: { next=0x29d84;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d84u);
next=target;
slot=71;break;}
case 0x29d84: { next=0x29d8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d8au);
next=target;
slot=72;break;}
case 0x29d8a: { next=0x29d8c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=73;break;}
case 0x29d8c: { next=0x29d92;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29d92u);
next=target;
slot=74;break;}
case 0x29d92: { next=0x29d94;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=75;break;}
case 0x29d94: { next=0x29d98;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29da4u;
slot=76;break;}
case 0x29d98: { next=0x29d9a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=77;break;}
case 0x29d9a: { next=0x29d9e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=78;break;}
case 0x29d9e: { next=0x29da4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=79;break;}
case 0x2a2fc: { next=0x2a302;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x03",6))return 0;
uint32_t value=0x20003u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=80;break;}
case 0x2a382: { next=0x2a388;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0d\x00\x00",6))return 0;
uint32_t value=0xd0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=81;break;}
case 0x2a8a0: { next=0x2a8a2;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=82;break;}
case 0x2a8a2: { next=0x2a8a4;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=83;break;}
case 0x2a8a4: { next=0x2a8aa;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=84;break;}
case 0x2a8aa: { next=0x2a8ac;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=85;break;}
case 0x2a8ac: { next=0x2a8b0;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=86;break;}
case 0x2a934: { next=0x2a93c;
if(memcmp(g_rom+pc,"\x06\xaa\x00\x02\x80\x00\x00\x14",8))return 0;
uint32_t b=0x28000u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[2] + (20)),(uint32_t)(value));
slot=87;break;}
case 0x2a950: { next=0x2a958;
if(memcmp(g_rom+pc,"\x06\xaa\xff\xfd\x80\x00\x00\x14",8))return 0;
uint32_t b=0xfffd8000u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[2] + (20)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[2] + (20)),(uint32_t)(value));
slot=88;break;}
case 0x2a98c: { next=0x2a990;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=89;break;}
case 0x2a990: { next=0x2a992;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=90;break;}
case 0x2a9de: { next=0x2a9e0;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=91;break;}
case 0x2aa1e: { next=0x2aa22;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=92;break;}
case 0x2b37a: { next=0x2b37e;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=93;break;}
case 0x2b37e: { next=0x2b384;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x01\x00\x24",6))return 0;
uint32_t value=0x10024u & 0xffffffffu;
g_cpu.A[1]=value;
slot=94;break;}
case 0x2b3bc: { next=0x2b3c2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x0a\x00\x00",6))return 0;
uint32_t value=0xa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=95;break;}
case 0x2b400: { next=0x2b406;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x01",6))return 0;
uint32_t value=0x10001u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=96;break;}
case 0x2e016: { next=0x2e01c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x01",6))return 0;
uint32_t value=0x1u & 0xffffffffu;
g_cpu.A[3]=value;
slot=97;break;}
case 0x2e01c: { next=0x2e01e;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=98;break;}
case 0x2e01e: { next=0x2e020;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=99;break;}
case 0x2e020: { next=0x2e024;
if(memcmp(g_rom+pc,"\x66\x00\xff\xca",4))return 0;
next=((g_cpu.SR&4)==0)?0x2dfecu:next;
slot=100;break;}
case 0x2e024: { next=0x2e028;
if(memcmp(g_rom+pc,"\x60\x00\x00\x30",4))return 0;
next=(1)?0x2e056u:next;
slot=101;break;}
case 0x2e07a: { next=0x2e080;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x1e\x00\x3e",6))return 0;
uint32_t value=0x61eu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=102;break;}
case 0x2e080: { next=0x2e084;
if(memcmp(g_rom+pc,"\x36\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=103;break;}
case 0x2e084: { next=0x2e08a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e08au);
next=target;
slot=104;break;}
case 0x2e08a: { next=0x2e08c;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=105;break;}
case 0x2e08c: { next=0x2e08e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=106;break;}
case 0x2e08e: { next=0x2e094;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e094u);
next=target;
slot=107;break;}
case 0x2e094: { next=0x2e09a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e09au);
next=target;
slot=108;break;}
case 0x2e09a: { next=0x2e09e;
if(memcmp(g_rom+pc,"\x31\x4b\x00\x14",4))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=109;break;}
case 0x2e09e: { next=0x2e0a4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1a",6))return 0;
uint32_t value=0x1au & 0xffffffffu;
g_cpu.A[1]=value;
slot=110;break;}
case 0x2e0a4: { next=0x2e0aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e0aau);
next=target;
slot=111;break;}
case 0x2e0aa: { next=0x2e0ac;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=112;break;}
case 0x2e0ac: { next=0x2e0b2;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf5\x00\x00",6))return 0;
uint32_t value=0xfff50000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=113;break;}
case 0x2e0b2: { next=0x2e0b6;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=114;break;}
case 0x2e0b6: { next=0x2e0bc;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=115;break;}
case 0x2e0bc: { next=0x2e0c0;
if(memcmp(g_rom+pc,"\x21\x42\x00\x04",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=116;break;}
case 0x2e0c0: { next=0x2e0c2;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=117;break;}
case 0x2e0c2: { next=0x2e0c8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e0c8u);
next=target;
slot=118;break;}
case 0x2e0c8: { next=0x2e0ce;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=119;break;}
case 0x2e0ce: { next=0x2e0d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xed\xde",6))return 0;
uint32_t target=0x1eddeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e0d4u);
next=target;
slot=120;break;}
case 0x2e0d4: { next=0x2e0d6;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=121;break;}
case 0x2e0d6: { next=0x2e0dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e0dcu);
next=target;
slot=122;break;}
case 0x2e0dc: { next=0x2e0e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e0e2u);
next=target;
slot=123;break;}
case 0x2e0e2: { next=0x2e0e6;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=124;break;}
case 0x2e0e6: { next=0x2e0ea;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=125;break;}
case 0x2e0ea: { next=0x2e0ec;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=126;break;}
case 0x2e0ec: { next=0x2e0f0;
if(memcmp(g_rom+pc,"\x62\x00\xff\xe6",4))return 0;
next=((g_cpu.SR&5)==0)?0x2e0d4u:next;
slot=127;break;}
case 0x2e0f0: { next=0x2e0f2;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=128;break;}
case 0x2e0f2: { next=0x2e0f4;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=129;break;}
case 0x2e0f4: { next=0x2e0f6;
if(memcmp(g_rom+pc,"\x24\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=130;break;}
case 0x2e0f6: { next=0x2e0f8;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=131;break;}
case 0x2e0f8: { next=0x2e0fc;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e108u;
slot=132;break;}
case 0x2e0fc: { next=0x2e0fe;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=133;break;}
case 0x2e0fe: { next=0x2e102;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=134;break;}
case 0x2e102: { next=0x2e108;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=135;break;}
case 0x2e608: { next=0x2e60e;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[2]=value;
slot=136;break;}
case 0x2e60e: { next=0x2e614;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\xc0\x00",6))return 0;
uint32_t value=0xc000u & 0xffffffffu;
g_cpu.A[3]=value;
slot=137;break;}
case 0x2ead0: { next=0x2ead6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0b\x00\x00",6))return 0;
uint32_t value=0xb0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=138;break;}
case 0x2eb20: { next=0x2eb22;
if(memcmp(g_rom+pc,"\x60\x40",2))return 0;
next=(1)?0x2eb62u:next;
slot=139;break;}
case 0x2eb62: { next=0x2eb68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb68u);
next=target;
slot=140;break;}
case 0x2eb68: { next=0x2eb6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x90",6))return 0;
uint32_t target=0x28b90u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb6eu);
next=target;
slot=141;break;}
case 0x2eb6e: { next=0x2eb74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb74u);
next=target;
slot=142;break;}
case 0x2eb74: { next=0x2eb7a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x13",6))return 0;
uint32_t value=0x613u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=143;break;}
case 0x2eb7a: { next=0x2eb7e;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=144;break;}
case 0x2eb7e: { next=0x2eb80;
if(memcmp(g_rom+pc,"\x70\x16",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[0],4);
slot=145;break;}
case 0x2eb80: { next=0x2eb86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eb86u);
next=target;
slot=146;break;}
case 0x2f8be: { next=0x2f8c4;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\xb0\x00",6))return 0;
uint32_t value=0xb000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=147;break;}
case 0x30104: { next=0x3010a;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x06\x1a",6))return 0;
uint32_t value=0x61au & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=148;break;}
case 0x3010a: { next=0x3010e;
if(memcmp(g_rom+pc,"\x61\x00\x00\xec",4))return 0;
uint32_t target=0x301f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3010eu);
next=target;
slot=149;break;}
case 0x3010e: { next=0x30112;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=150;break;}
case 0x30112: { next=0x30116;
if(memcmp(g_rom+pc,"\x61\x00\x06\x40",4))return 0;
uint32_t target=0x30754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30116u);
next=target;
slot=151;break;}
case 0x30116: { next=0x30120;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=152;break;}
case 0x30120: { next=0x30126;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xe8",6))return 0;
uint32_t target=0x1bce8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30126u);
next=target;
slot=153;break;}
case 0x30126: { next=0x30128;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=154;break;}
case 0x30128: { next=0x3012c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x30138u;
slot=155;break;}
case 0x3012c: { next=0x3012e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=156;break;}
case 0x3012e: { next=0x30132;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=157;break;}
case 0x30132: { next=0x30138;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=158;break;}
case 0x301f8: { next=0x301fc;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=159;break;}
case 0x301fc: { next=0x30202;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x06\x1a",6))return 0;
uint32_t value=0x61au & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=160;break;}
case 0x30202: { next=0x30206;
if(memcmp(g_rom+pc,"\x3d\x81\x08\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=161;break;}
case 0x30206: { next=0x30208;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=162;break;}
case 0x33414: { next=0x33418;
if(memcmp(g_rom+pc,"\x21\x40\x00\x08",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=163;break;}
case 0x33438: { next=0x3343e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3343eu);
next=target;
slot=164;break;}
case 0x335a6: { next=0x335ae;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\xb3\x76\x00\x32",8))return 0;
uint32_t value=0xb376u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (50)),(uint32_t)(value));
render_nz(value,4);
slot=165;break;}
case 0x335ae: { next=0x335b4;
if(memcmp(g_rom+pc,"\x31\x6b\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=166;break;}
case 0x34134: { next=0x34136;
if(memcmp(g_rom+pc,"\x54\x43",2))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=167;break;}
case 0x358f2: { next=0x358f4;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=168;break;}
case 0x3c6f8: { next=0x3c6fe;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x01\x00\x46",6))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=169;break;}
case 0x3c6fe: { next=0x3c700;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=170;break;}
case 0x4cc18: { next=0x4cc1e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc1eu);
next=target;
slot=171;break;}
case 0x4cc8e: { next=0x4cc92;
if(memcmp(g_rom+pc,"\x61\x00\x20\x1a",4))return 0;
uint32_t target=0x4ecaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4cc92u);
next=target;
slot=172;break;}
case 0x4cc92: { next=0x4cc96;
if(memcmp(g_rom+pc,"\x60\x00\x20\x70",4))return 0;
next=(1)?0x4ed04u:next;
slot=173;break;}
case 0x4ec12: { next=0x4ec18;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x9a\xbe",6))return 0;
uint32_t target=0x29abeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4ec18u);
next=target;
slot=174;break;}
case 0x55878: { next=0x5587a;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=175;break;}
case 0x5587a: { next=0x55880;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x55880u);
next=target;
slot=176;break;}
case 0x568d0: { next=0x568d2;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=177;break;}
case 0x568d2: { next=0x568d4;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=178;break;}
case 0x568d4: { next=0x568d8;
if(memcmp(g_rom+pc,"\x66\x00\xff\xdc",4))return 0;
next=((g_cpu.SR&4)==0)?0x568b2u:next;
slot=179;break;}
case 0x568d8: { next=0x568de;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x2a\x00\x3e",6))return 0;
uint32_t value=0x62au & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=180;break;}
case 0x568de: { next=0x568e0;
if(memcmp(g_rom+pc,"\x70\x30",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x30;
render_nz(g_cpu.D[0],4);
slot=181;break;}
case 0x568e0: { next=0x568e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x568e6u);
next=target;
slot=182;break;}
case 0x568e6: { next=0x568ea;
if(memcmp(g_rom+pc,"\x60\x00\x00\x20",4))return 0;
next=(1)?0x56908u:next;
slot=183;break;}
case 0x56a6e: { next=0x56a74;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xf8",6))return 0;
uint32_t value=m68k_read16(0xff01f8u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=184;break;}
case 0x56a74: { next=0x56a78;
if(memcmp(g_rom+pc,"\x04\x41\x00\xfa",4))return 0;
uint32_t b=0xfau & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=185;break;}
case 0x56a78: { next=0x56a7e;
if(memcmp(g_rom+pc,"\xb2\x79\x00\xff\x01\x32",6))return 0;
uint32_t b=m68k_read16(0xff0132u);
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=186;break;}
case 0x56a7e: { next=0x56a80;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x56a86u:next;
slot=187;break;}
case 0x56a80: { next=0x56a86;
if(memcmp(g_rom+pc,"\x04\x68\x00\xa0\x00\x10",6))return 0;
uint32_t b=0xa0u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
slot=188;break;}
case 0x56b08: { next=0x56b0c;
if(memcmp(g_rom+pc,"\x3e\x3c\x00\xa0",4))return 0;
uint32_t value=0xa0u & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=189;break;}
case 0x56dac: { next=0x56db2;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x01\x28",6))return 0;
g_cpu.A[1]=0xff0128u;
slot=190;break;}
case 0x6685c: { next=0x6685e;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=191;break;}
case 0x6685e: { next=0x66864;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\x02\x2a",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff022au);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff022au,(uint16_t)(value));
slot=192;break;}
case 0x66864: { next=0x6686a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=193;break;}
case 0x6686a: { next=0x6686e;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x40",4))return 0;
uint32_t value=0x40u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=194;break;}
case 0x6686e: { next=0x66872;
if(memcmp(g_rom+pc,"\x38\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=195;break;}
case 0x66872: { next=0x66876;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=196;break;}
case 0x66876: { next=0x66878;
if(memcmp(g_rom+pc,"\x61\x44",2))return 0;
uint32_t target=0x668bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x66878u);
next=target;
slot=197;break;}
case 0x66894: { next=0x6689a;
if(memcmp(g_rom+pc,"\x15\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[2] + (13)),(uint8_t)(value));
render_nz(value,1);
slot=198;break;}
case 0x6689a: { next=0x6689c;
if(memcmp(g_rom+pc,"\x26\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[3]=value;
slot=199;break;}
case 0x6689c: { next=0x668a2;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\x02\x2e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff022eu);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff022eu,(uint16_t)(value));
slot=200;break;}
case 0x668a2: { next=0x668a8;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=201;break;}
case 0x668a8: { next=0x668ac;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x40",4))return 0;
uint32_t value=0x40u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=202;break;}
case 0x668ac: { next=0x668b0;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x50",4))return 0;
uint32_t value=0x50u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=203;break;}
case 0x668b0: { next=0x668b4;
if(memcmp(g_rom+pc,"\x38\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=204;break;}
case 0x668b4: { next=0x668b8;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=205;break;}
case 0x668b8: { next=0x668ba;
if(memcmp(g_rom+pc,"\x61\x02",2))return 0;
uint32_t target=0x668bcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x668bau);
next=target;
slot=206;break;}
case 0x668ba: { next=0x668bc;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=207;break;}
case 0x668bc: { next=0x668c0;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=208;break;}
case 0x668c0: { next=0x668c4;
if(memcmp(g_rom+pc,"\x36\x29\x00\x06",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (6)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=209;break;}
case 0x668c4: { next=0x668c8;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x00",4))return 0;
uint32_t b=0x0u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=210;break;}
case 0x668c8: { next=0x668ca;
if(memcmp(g_rom+pc,"\x67\x0a",2))return 0;
next=((g_cpu.SR&4)!=0)?0x668d4u:next;
slot=211;break;}
case 0x668ca: { next=0x668ce;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x14",4))return 0;
uint32_t value=0x14u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=212;break;}
case 0x668ce: { next=0x668d2;
if(memcmp(g_rom+pc,"\x51\xc9\xff\xf0",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[1]-1);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x668c0u;
slot=213;break;}
case 0x668d2: { next=0x668d4;
if(memcmp(g_rom+pc,"\x60\x24",2))return 0;
next=(1)?0x668f8u:next;
slot=214;break;}
case 0x668d4: { next=0x668d8;
if(memcmp(g_rom+pc,"\x3f\x3c\x00\x37",4))return 0;
uint32_t value=0x37u & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=215;break;}
case 0x668d8: { next=0x668de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x0b\x2c",6))return 0;
uint32_t target=0x10b2cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x668deu);
next=target;
slot=216;break;}
case 0x668de: { next=0x668e0;
if(memcmp(g_rom+pc,"\x54\x4f",2))return 0;
g_cpu.A[7]+=2;
slot=217;break;}
case 0x668e0: { next=0x668e6;
if(memcmp(g_rom+pc,"\x17\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[3] + (13)),(uint8_t)(value));
render_nz(value,1);
slot=218;break;}
case 0x668e6: { next=0x668ea;
if(memcmp(g_rom+pc,"\xd8\x6b\x00\x12",4))return 0;
uint32_t b=m68k_read16((uint32_t)(g_cpu.A[3] + (18)));
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=219;break;}
case 0x668ea: { next=0x668ec;
if(memcmp(g_rom+pc,"\x32\x84",2))return 0;
uint32_t value=g_cpu.D[4] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=220;break;}
case 0x668ec: { next=0x668f2;
if(memcmp(g_rom+pc,"\x33\x7c\x00\xc8\x00\x02",6))return 0;
uint32_t value=0xc8u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (2)),(uint16_t)(value));
render_nz(value,2);
slot=221;break;}
case 0x668f2: { next=0x668f8;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x01\x00\x06",6))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (6)),(uint16_t)(value));
render_nz(value,2);
slot=222;break;}
case 0x668f8: { next=0x668fa;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=223;break;}
case 0x66910: { next=0x66914;
if(memcmp(g_rom+pc,"\x20\x6a\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (12)));
g_cpu.A[0]=value;
slot=224;break;}
case 0x66914: { next=0x66918;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x02",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (2)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=225;break;}
case 0x66918: { next=0x6691a;
if(memcmp(g_rom+pc,"\x5b\x40",2))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=226;break;}
case 0x6691a: { next=0x6691e;
if(memcmp(g_rom+pc,"\x31\x40\x00\x30",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=227;break;}
case 0x6691e: { next=0x66922;
if(memcmp(g_rom+pc,"\x35\x40\x00\x02",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (2)),(uint16_t)(value));
render_nz(value,2);
slot=228;break;}
case 0x66922: { next=0x66924;
if(memcmp(g_rom+pc,"\x32\x12",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=229;break;}
case 0x66924: { next=0x66928;
if(memcmp(g_rom+pc,"\x31\x41\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=230;break;}
case 0x66928: { next=0x6692c;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=231;break;}
case 0x6692c: { next=0x6692e;
if(memcmp(g_rom+pc,"\x6f\x06",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x66934u:next;
slot=232;break;}
case 0x6692e: { next=0x66932;
if(memcmp(g_rom+pc,"\x61\x00\x01\x5e",4))return 0;
uint32_t target=0x66a8eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x66932u);
next=target;
slot=233;break;}
case 0x66932: { next=0x66934;
if(memcmp(g_rom+pc,"\x60\x1c",2))return 0;
next=(1)?0x66950u:next;
slot=234;break;}
case 0x66934: { next=0x6693a;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=235;break;}
case 0x6693a: { next=0x66940;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (2)),(uint16_t)(value));
render_nz(value,2);
slot=236;break;}
case 0x66940: { next=0x66946;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x58\x00\x2e",6))return 0;
uint32_t value=0x158u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=237;break;}
case 0x66946: { next=0x6694a;
if(memcmp(g_rom+pc,"\x34\xbc\x01\x58",4))return 0;
uint32_t value=0x158u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=238;break;}
case 0x6694a: { next=0x66950;
if(memcmp(g_rom+pc,"\x35\x7c\x00\x00\x00\x06",6))return 0;
uint32_t value=0x0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (6)),(uint16_t)(value));
render_nz(value,2);
slot=239;break;}
case 0x669aa: { next=0x669ac;
if(memcmp(g_rom+pc,"\x32\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=240;break;}
case 0x669ac: { next=0x669b0;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x0a",4))return 0;
uint32_t b=0xau & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=241;break;}
case 0x669b0: { next=0x669b2;
if(memcmp(g_rom+pc,"\x6f\x28",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x669dau:next;
slot=242;break;}
case 0x669b2: { next=0x669b4;
if(memcmp(g_rom+pc,"\x22\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=243;break;}
case 0x669b4: { next=0x669ba;
if(memcmp(g_rom+pc,"\x04\x81\x00\x01\x80\x00",6))return 0;
uint32_t b=0x18000u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[1]=value;
slot=244;break;}
case 0x669ba: { next=0x669bc;
if(memcmp(g_rom+pc,"\x22\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=245;break;}
case 0x669bc: { next=0x669be;
if(memcmp(g_rom+pc,"\x24\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=246;break;}
case 0x669be: { next=0x669c0;
if(memcmp(g_rom+pc,"\x60\x1a",2))return 0;
next=(1)?0x669dau:next;
slot=247;break;}
case 0x669c6: { next=0x669c8;
if(memcmp(g_rom+pc,"\x32\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=248;break;}
case 0x669c8: { next=0x669cc;
if(memcmp(g_rom+pc,"\x0c\x41\x00\xe1",4))return 0;
uint32_t b=0xe1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=249;break;}
case 0x669cc: { next=0x669ce;
if(memcmp(g_rom+pc,"\x6c\x0c",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x669dau:next;
slot=250;break;}
case 0x669ce: { next=0x669d0;
if(memcmp(g_rom+pc,"\x22\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=251;break;}
case 0x669d0: { next=0x669d6;
if(memcmp(g_rom+pc,"\x06\x81\x00\x01\x80\x00",6))return 0;
uint32_t b=0x18000u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[1]=value;
slot=252;break;}
case 0x669d6: { next=0x669d8;
if(memcmp(g_rom+pc,"\x22\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=253;break;}
case 0x669d8: { next=0x669da;
if(memcmp(g_rom+pc,"\x24\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=254;break;}
case 0x669e0: { next=0x669e6;
if(memcmp(g_rom+pc,"\x13\x7c\x00\x01\x00\x0d",6))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (13)),(uint8_t)(value));
render_nz(value,1);
slot=255;break;}
case 0x669e6: { next=0x669ea;
if(memcmp(g_rom+pc,"\x33\x51\x00\x12",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
m68k_write16((uint32_t)(g_cpu.A[1] + (18)),(uint16_t)(value));
render_nz(value,2);
slot=256;break;}
case 0x66a8e: { next=0x66a94;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x8c\xa8",6))return 0;
g_cpu.A[1]=0xff8ca8u;
slot=257;break;}
case 0x66a94: { next=0x66a98;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x25",4))return 0;
uint32_t value=0x25u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=258;break;}
case 0x66a98: { next=0x66a9e;
if(memcmp(g_rom+pc,"\x0c\x29\x00\x01\x00\x15",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[1] + (21)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=259;break;}
case 0x66a9e: { next=0x66aa0;
if(memcmp(g_rom+pc,"\x67\x58",2))return 0;
next=((g_cpu.SR&4)!=0)?0x66af8u:next;
slot=260;break;}
case 0x66aa0: { next=0x66aa4;
if(memcmp(g_rom+pc,"\x36\x29\x00\x04",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (4)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=261;break;}
case 0x66aa4: { next=0x66aa6;
if(memcmp(g_rom+pc,"\xb0\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=262;break;}
case 0x66aa6: { next=0x66aa8;
if(memcmp(g_rom+pc,"\x6d\x50",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x66af8u:next;
slot=263;break;}
case 0x66aa8: { next=0x66aac;
if(memcmp(g_rom+pc,"\x06\x43\x00\x0b",4))return 0;
uint32_t b=0xbu & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=264;break;}
case 0x66aac: { next=0x66aae;
if(memcmp(g_rom+pc,"\xb0\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=265;break;}
case 0x66aae: { next=0x66ab0;
if(memcmp(g_rom+pc,"\x6e\x48",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x66af8u:next;
slot=266;break;}
case 0x66ab0: { next=0x66ab2;
if(memcmp(g_rom+pc,"\x36\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=267;break;}
case 0x66ab2: { next=0x66ab4;
if(memcmp(g_rom+pc,"\xb2\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=268;break;}
case 0x66ab4: { next=0x66ab6;
if(memcmp(g_rom+pc,"\x6d\x42",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x66af8u:next;
slot=269;break;}
case 0x66ab6: { next=0x66aba;
if(memcmp(g_rom+pc,"\x06\x43\x00\x0b",4))return 0;
uint32_t b=0xbu & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
slot=270;break;}
case 0x66aba: { next=0x66abc;
if(memcmp(g_rom+pc,"\xb2\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=271;break;}
case 0x66abc: { next=0x66abe;
if(memcmp(g_rom+pc,"\x6e\x3a",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x66af8u:next;
slot=272;break;}
case 0x66abe: { next=0x66ac4;
if(memcmp(g_rom+pc,"\x31\x7c\xff\xfb\x00\x30",6))return 0;
uint32_t value=0xfffbu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=273;break;}
case 0x66ac4: { next=0x66aca;
if(memcmp(g_rom+pc,"\x35\x7c\xff\xfb\x00\x02",6))return 0;
uint32_t value=0xfffbu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (2)),(uint16_t)(value));
render_nz(value,2);
slot=274;break;}
case 0x66aca: { next=0x66ad0;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x50\x00\x2e",6))return 0;
uint32_t value=0x150u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=275;break;}
case 0x66ad0: { next=0x66ad6;
if(memcmp(g_rom+pc,"\x13\x7c\x00\x01\x00\x15",6))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (21)),(uint8_t)(value));
render_nz(value,1);
slot=276;break;}
case 0x66ad6: { next=0x66adc;
if(memcmp(g_rom+pc,"\x47\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[3]=0xff97a8u;
slot=277;break;}
case 0x66adc: { next=0x66ae0;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x40",4))return 0;
uint32_t value=0x40u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=278;break;}
case 0x66ae0: { next=0x66ae4;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x50",4))return 0;
uint32_t value=0x50u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=279;break;}
case 0x66ae4: { next=0x66ae6;
if(memcmp(g_rom+pc,"\xb5\xcb",2))return 0;
uint32_t raw=g_cpu.A[3] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[2];
render_arith(a,b,a-b,4,0,1);
slot=280;break;}
case 0x66ae6: { next=0x66ae8;
if(memcmp(g_rom+pc,"\x6d\x08",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x66af0u:next;
slot=281;break;}
case 0x66ae8: { next=0x66aee;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\x02\x32",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0232u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff0232u,(uint16_t)(value));
slot=282;break;}
case 0x66aee: { next=0x66af0;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x66b00u:next;
slot=283;break;}
case 0x66af0: { next=0x66af6;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\x02\x2c",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff022cu);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xff022cu,(uint16_t)(value));
slot=284;break;}
case 0x66af6: { next=0x66af8;
if(memcmp(g_rom+pc,"\x60\x08",2))return 0;
next=(1)?0x66b00u:next;
slot=285;break;}
case 0x66af8: { next=0x66afc;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x26",4))return 0;
uint32_t value=0x26u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=286;break;}
case 0x66afc: { next=0x66b00;
if(memcmp(g_rom+pc,"\x51\xca\xff\x9a",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[2]-1);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x66a98u;
slot=287;break;}
case 0x66b00: { next=0x66b02;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=288;break;}
case 0x67522: { next=0x67528;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x01\x00\x0e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (14)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=289;break;}
case 0x67528: { next=0x6752a;
if(memcmp(g_rom+pc,"\x67\x78",2))return 0;
next=((g_cpu.SR&4)!=0)?0x675a2u:next;
slot=290;break;}
case 0x6752a: { next=0x67530;
if(memcmp(g_rom+pc,"\x47\xf9\x00\xff\x8c\xa8",6))return 0;
g_cpu.A[3]=0xff8ca8u;
slot=291;break;}
case 0x67530: { next=0x67534;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x25",4))return 0;
uint32_t value=0x25u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=292;break;}
case 0x67534: { next=0x6753a;
if(memcmp(g_rom+pc,"\x0c\x2b\x00\x01\x00\x15",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[3] + (21)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=293;break;}
case 0x6753a: { next=0x6753c;
if(memcmp(g_rom+pc,"\x67\x5e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x6759au:next;
slot=294;break;}
case 0x6753c: { next=0x67542;
if(memcmp(g_rom+pc,"\x0c\x2b\x00\x01\x00\x16",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[3] + (22)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=295;break;}
case 0x67542: { next=0x67544;
if(memcmp(g_rom+pc,"\x66\x56",2))return 0;
next=((g_cpu.SR&4)==0)?0x6759au:next;
slot=296;break;}
case 0x67544: { next=0x6754a;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\xbc\x00\x04",6))return 0;
uint32_t b=0xbcu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (4)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=297;break;}
case 0x6754a: { next=0x6754c;
if(memcmp(g_rom+pc,"\x6d\x4e",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x6759au:next;
slot=298;break;}
case 0x6754c: { next=0x67552;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\xd6\x00\x04",6))return 0;
uint32_t b=0xd6u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (4)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=299;break;}
case 0x67552: { next=0x67554;
if(memcmp(g_rom+pc,"\x6e\x46",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x6759au:next;
slot=300;break;}
case 0x67554: { next=0x67556;
if(memcmp(g_rom+pc,"\x30\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=301;break;}
case 0x67556: { next=0x67558;
if(memcmp(g_rom+pc,"\x38\x13",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=302;break;}
case 0x67558: { next=0x6755c;
if(memcmp(g_rom+pc,"\x06\x44\x00\x0b",4))return 0;
uint32_t b=0xbu & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=303;break;}
case 0x6755c: { next=0x6755e;
if(memcmp(g_rom+pc,"\xb0\x44",2))return 0;
uint32_t b=g_cpu.D[4] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=304;break;}
case 0x6755e: { next=0x67560;
if(memcmp(g_rom+pc,"\x6e\x3a",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x6759au:next;
slot=305;break;}
case 0x67560: { next=0x67564;
if(memcmp(g_rom+pc,"\x38\x3c\x00\x0f",4))return 0;
uint32_t value=0xfu & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=306;break;}
case 0x67564: { next=0x67566;
if(memcmp(g_rom+pc,"\xd8\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=307;break;}
case 0x67566: { next=0x67568;
if(memcmp(g_rom+pc,"\xb8\x53",2))return 0;
uint32_t b=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=308;break;}
case 0x67568: { next=0x6756a;
if(memcmp(g_rom+pc,"\x6d\x30",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x6759au:next;
slot=309;break;}
case 0x6756a: { next=0x67570;
if(memcmp(g_rom+pc,"\x17\x7c\x00\x01\x00\x15",6))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[3] + (21)),(uint8_t)(value));
render_nz(value,1);
slot=310;break;}
case 0x67570: { next=0x67576;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x01\x00\x0e",6))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (14)),(uint16_t)(value));
render_nz(value,2);
slot=311;break;}
case 0x67576: { next=0x6757a;
if(memcmp(g_rom+pc,"\x38\x29\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (16)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=312;break;}
case 0x6757a: { next=0x6757c;
if(memcmp(g_rom+pc,"\x53\x44",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=313;break;}
case 0x6757c: { next=0x67580;
if(memcmp(g_rom+pc,"\x33\x44\x00\x10",4))return 0;
uint32_t value=g_cpu.D[4] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=314;break;}
case 0x67580: { next=0x67586;
if(memcmp(g_rom+pc,"\x53\x79\x00\xff\x02\x36",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0236u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16(0xff0236u,(uint16_t)(value));
slot=315;break;}
case 0x67586: { next=0x67588;
if(memcmp(g_rom+pc,"\x66\x10",2))return 0;
next=((g_cpu.SR&4)==0)?0x67598u:next;
slot=316;break;}
case 0x67588: { next=0x67590;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xd6\x48",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xffd648u,(uint16_t)(value));
render_nz(value,2);
slot=317;break;}
case 0x67590: { next=0x67598;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x55",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd655u,(uint8_t)(value));
render_nz(value,1);
slot=318;break;}
case 0x67598: { next=0x6759a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=319;break;}
case 0x6759a: { next=0x6759e;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x26",4))return 0;
uint32_t value=0x26u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=320;break;}
case 0x6759e: { next=0x675a2;
if(memcmp(g_rom+pc,"\x51\xc9\xff\x94",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[1]-1);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x67534u;
slot=321;break;}
case 0x675a2: { next=0x675a4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=322;break;}
case 0x675a4: { next=0x675aa;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x01\x00\x0e",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (14)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=323;break;}
case 0x675aa: { next=0x675ac;
if(memcmp(g_rom+pc,"\x67\x72",2))return 0;
next=((g_cpu.SR&4)!=0)?0x6761eu:next;
slot=324;break;}
case 0x675ac: { next=0x675b2;
if(memcmp(g_rom+pc,"\x47\xf9\x00\xff\x91\xe8",6))return 0;
g_cpu.A[3]=0xff91e8u;
slot=325;break;}
case 0x675b2: { next=0x675b6;
if(memcmp(g_rom+pc,"\xd6\xfc\x01\x90",4))return 0;
uint32_t value=0x190u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=326;break;}
case 0x675b6: { next=0x675ba;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x06",4))return 0;
uint32_t value=0x6u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=327;break;}
case 0x675ba: { next=0x675c0;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\x00\x00\x06",6))return 0;
uint32_t b=0x0u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (6)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=328;break;}
case 0x675c0: { next=0x675c2;
if(memcmp(g_rom+pc,"\x67\x54",2))return 0;
next=((g_cpu.SR&4)!=0)?0x67616u:next;
slot=329;break;}
case 0x675c2: { next=0x675c8;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\xc1\x00\x02",6))return 0;
uint32_t b=0xc1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (2)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=330;break;}
case 0x675c8: { next=0x675ca;
if(memcmp(g_rom+pc,"\x6d\x4c",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x67616u:next;
slot=331;break;}
case 0x675ca: { next=0x675d0;
if(memcmp(g_rom+pc,"\x0c\x6b\x00\xd6\x00\x02",6))return 0;
uint32_t b=0xd6u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[3] + (2)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=332;break;}
case 0x675d0: { next=0x675d2;
if(memcmp(g_rom+pc,"\x6e\x44",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x67616u:next;
slot=333;break;}
case 0x675d2: { next=0x675d4;
if(memcmp(g_rom+pc,"\x30\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=334;break;}
case 0x675d4: { next=0x675d6;
if(memcmp(g_rom+pc,"\x38\x13",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=335;break;}
case 0x675d6: { next=0x675d8;
if(memcmp(g_rom+pc,"\x54\x44",2))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=336;break;}
case 0x675d8: { next=0x675da;
if(memcmp(g_rom+pc,"\xb0\x44",2))return 0;
uint32_t b=g_cpu.D[4] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=337;break;}
case 0x675da: { next=0x675dc;
if(memcmp(g_rom+pc,"\x6e\x3a",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x67616u:next;
slot=338;break;}
case 0x675dc: { next=0x675e0;
if(memcmp(g_rom+pc,"\x38\x3c\x00\x0f",4))return 0;
uint32_t value=0xfu & 0xffffu;
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=339;break;}
case 0x675e0: { next=0x675e2;
if(memcmp(g_rom+pc,"\xd8\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=340;break;}
case 0x675e2: { next=0x675e4;
if(memcmp(g_rom+pc,"\xb8\x53",2))return 0;
uint32_t b=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=341;break;}
case 0x675e4: { next=0x675e6;
if(memcmp(g_rom+pc,"\x6d\x30",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x67616u:next;
slot=342;break;}
case 0x675e6: { next=0x675ec;
if(memcmp(g_rom+pc,"\x37\x7c\x00\xe1\x00\x02",6))return 0;
uint32_t value=0xe1u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[3] + (2)),(uint16_t)(value));
render_nz(value,2);
slot=343;break;}
case 0x675ec: { next=0x675f2;
if(memcmp(g_rom+pc,"\x33\x7c\x00\x01\x00\x0e",6))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (14)),(uint16_t)(value));
render_nz(value,2);
slot=344;break;}
case 0x675f2: { next=0x675f6;
if(memcmp(g_rom+pc,"\x38\x29\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (16)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=345;break;}
case 0x675f6: { next=0x675f8;
if(memcmp(g_rom+pc,"\x53\x44",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[4] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
slot=346;break;}
case 0x675f8: { next=0x675fc;
if(memcmp(g_rom+pc,"\x33\x44\x00\x10",4))return 0;
uint32_t value=g_cpu.D[4] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=347;break;}
case 0x675fc: { next=0x67602;
if(memcmp(g_rom+pc,"\x53\x79\x00\xff\x02\x36",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0236u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16(0xff0236u,(uint16_t)(value));
slot=348;break;}
case 0x67602: { next=0x67604;
if(memcmp(g_rom+pc,"\x66\x10",2))return 0;
next=((g_cpu.SR&4)==0)?0x67614u:next;
slot=349;break;}
case 0x67604: { next=0x6760c;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xd6\x48",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xffd648u,(uint16_t)(value));
render_nz(value,2);
slot=350;break;}
case 0x6760c: { next=0x67614;
if(memcmp(g_rom+pc,"\x13\xfc\x00\x01\x00\xff\xd6\x55",8))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8(0xffd655u,(uint8_t)(value));
render_nz(value,1);
slot=351;break;}
case 0x67614: { next=0x67616;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=352;break;}
case 0x67616: { next=0x6761a;
if(memcmp(g_rom+pc,"\xd6\xfc\x00\x14",4))return 0;
uint32_t value=0x14u & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=353;break;}
case 0x6761a: { next=0x6761e;
if(memcmp(g_rom+pc,"\x51\xc9\xff\x9e",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[1]-1);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0x675bau;
slot=354;break;}
case 0x6761e: { next=0x67620;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=355;break;}
case 0x6772c: { next=0x67736;
if(memcmp(g_rom+pc,"\x23\xfc\xff\xff\x80\x00\x00\xff\xd6\x26",10))return 0;
uint32_t value=0xffff8000u & 0xffffffffu;
m68k_write32(0xffd626u,(uint32_t)(value));
render_nz(value,4);
slot=356;break;}
case 0x67736: { next=0x67738;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x67742u:next;
slot=357;break;}
case 0x67738: { next=0x67742;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x80\x00\x00\xff\xd6\x26",10))return 0;
uint32_t value=0x8000u & 0xffffffffu;
m68k_write32(0xffd626u,(uint32_t)(value));
render_nz(value,4);
slot=358;break;}
case 0x6775e: { next=0x67766;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xd6\x46",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xffd646u,(uint16_t)(value));
render_nz(value,2);
slot=359;break;}
case 0x67768: { next=0x6776e;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=360;break;}
case 0x6776e: { next=0x67772;
if(memcmp(g_rom+pc,"\x61\x00\xfd\xb2",4))return 0;
uint32_t target=0x67522u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67772u);
next=target;
slot=361;break;}
case 0x67772: { next=0x67774;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=362;break;}
case 0x67774: { next=0x6777a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=363;break;}
case 0x6777a: { next=0x6777e;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=364;break;}
case 0x6777e: { next=0x67782;
if(memcmp(g_rom+pc,"\x61\x00\xfd\xa2",4))return 0;
uint32_t target=0x67522u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67782u);
next=target;
slot=365;break;}
case 0x67782: { next=0x67784;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=366;break;}
case 0x67784: { next=0x6778a;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=367;break;}
case 0x6778a: { next=0x6778e;
if(memcmp(g_rom+pc,"\x61\x00\xfe\x18",4))return 0;
uint32_t target=0x675a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6778eu);
next=target;
slot=368;break;}
case 0x6778e: { next=0x67790;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=369;break;}
case 0x67790: { next=0x67796;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\x97\xa8",6))return 0;
g_cpu.A[1]=0xff97a8u;
slot=370;break;}
case 0x67796: { next=0x6779a;
if(memcmp(g_rom+pc,"\xd2\xfc\x00\x20",4))return 0;
uint32_t value=0x20u & 0xffffu;
g_cpu.A[1]+=(uint32_t)(int32_t)(int16_t)value;
slot=371;break;}
case 0x6779a: { next=0x6779e;
if(memcmp(g_rom+pc,"\x61\x00\xfe\x08",4))return 0;
uint32_t target=0x675a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6779eu);
next=target;
slot=372;break;}
case 0x6779e: { next=0x677a0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=373;break;}
case 0x677bc: { next=0x677c0;
if(memcmp(g_rom+pc,"\x61\x00\xff\xaa",4))return 0;
uint32_t target=0x67768u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677c0u);
next=target;
slot=374;break;}
case 0x677c0: { next=0x677c4;
if(memcmp(g_rom+pc,"\x61\x00\xff\xb2",4))return 0;
uint32_t target=0x67774u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677c4u);
next=target;
slot=375;break;}
case 0x677c4: { next=0x677c8;
if(memcmp(g_rom+pc,"\x61\x00\xff\xbe",4))return 0;
uint32_t target=0x67784u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677c8u);
next=target;
slot=376;break;}
case 0x677c8: { next=0x677cc;
if(memcmp(g_rom+pc,"\x61\x00\xff\xc6",4))return 0;
uint32_t target=0x67790u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x677ccu);
next=target;
slot=377;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions80_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions80_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions80_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
