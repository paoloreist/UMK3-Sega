/* AUTO-GENERATED static C. See generate_actions88.py and ACTION88_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions88_instructions;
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

static const unsigned pcs[]={0x17b92,0x17b98,0x17b9e,0x17ba2,0x17ba4,0x17ba8,0x17bae,0x17bb4,0x17bba,0x17bbe,0x17bc0,0x17bc4,0x17bca,0x293c8,0x293ca,0x3c6c2,0x3c6c8,0x3c6cc,0x3c6d0,0x56458,0x5645e,0x56462,0x56464,0x5646a,0x5646c,0x56470,0x56472,0x56476,0x5647c,0x56482,0x56488,0x5648c,0x5648e,0x56492,0x56494,0x5649a,0x5649c,0x564a0,0x564a2,0x564a8,0x564ae,0x564b2,0x564b4,0x564b8,0x564ba,0x564c0,0x564c6,0x564ca,0x564cc,0x564ce,0x564d0,0x564d4,0x564d6,0x564da,0x564de,0x564e0,0x564e2,0x564e8,0x564ea,0x564ec,0x564f0,0x564f2,0x564f6,0x564fc,0x564fe,0x56500,0x56502,0x56506,0x5650c,0x56516,0x5651c,0x56520,0x56522,0x56526,0x56528,0x5652e,0x56534,0x5653a,0x56540,0x56542,0x56548,0x5654a,0x56550,0x56554,0x5655a,0x5655e,0x56560,0x56564,0x5656c,0x56572,0x56578,0x5657c,0x56580,0x56584,0x56588,0x5658c,0x56590,0x56592,0x56594,0x5659a,0x5659e,0x565a4,0x565aa,0x565ac,0x565b0,0x565b2,0x565b6,0x565bc};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions88_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x5645e:return 2;case 0x56464:return 2;case 0x5647c:return 2;case 0x56494:return 2;case 0x564a8:return 2;case 0x564ba:return 2;case 0x564c0:return 2;case 0x564d0:return 2;case 0x564e2:return 2;case 0x564f6:return 2;case 0x56516:return 2;case 0x56528:return 2;case 0x5652e:return 2;case 0x56534:return 2;case 0x5653a:return 2;case 0x56554:return 2;case 0x56594:return 2;case 0x565a4:return 2;default:return 0;}}
int umk3_native_actions88_step(unsigned pc){if(pc<0x17b92||pc>0x565bc)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x17b92: { next=0x17b98;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[2]=value;
slot=0;break;}
case 0x17b98: { next=0x17b9e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x45",6))return 0;
uint32_t value=0x45u & 0xffffffffu;
g_cpu.A[3]=value;
slot=1;break;}
case 0x17b9e: { next=0x17ba2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x17baeu;
slot=2;break;}
case 0x17ba2: { next=0x17ba4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=3;break;}
case 0x17ba4: { next=0x17ba8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=4;break;}
case 0x17ba8: { next=0x17bae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x52\x96",6))return 0;
next=0x15296u;
slot=5;break;}
case 0x17bae: { next=0x17bb4;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[2]=value;
slot=6;break;}
case 0x17bb4: { next=0x17bba;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\x62\x82",6))return 0;
uint32_t value=0x16282u & 0xffffffffu;
g_cpu.A[3]=value;
slot=7;break;}
case 0x17bba: { next=0x17bbe;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x17bcau;
slot=8;break;}
case 0x17bbe: { next=0x17bc0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=9;break;}
case 0x17bc0: { next=0x17bc4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=10;break;}
case 0x17bc4: { next=0x17bca;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x58\x82",6))return 0;
next=0x15882u;
slot=11;break;}
case 0x17bca: { next=0x17bd0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5a\x64",6))return 0;
next=0x15a64u;
slot=12;break;}
case 0x293c8: { next=0x293ca;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=13;break;}
case 0x293ca: { next=0x293ce;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=14;break;}
case 0x3c6c2: { next=0x3c6c8;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x04\x00\x46",6))return 0;
uint32_t value=0x4u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=15;break;}
case 0x3c6c8: { next=0x3c6cc;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=16;break;}
case 0x3c6cc: { next=0x3c6d0;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=17;break;}
case 0x3c6d0: { next=0x3c6d2;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x3c6d8u:next;
slot=18;break;}
case 0x56458: { next=0x5645e;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x0f",6))return 0;
uint32_t value=0x10fu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=19;break;}
case 0x5645e: { next=0x56462;
if(memcmp(g_rom+pc,"\x61\x00\x02\xe2",4))return 0;
uint32_t target=0x56742u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56462u);
next=target;
slot=20;break;}
case 0x56462: { next=0x56464;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=21;break;}
case 0x56464: { next=0x5646a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5646au);
next=target;
slot=22;break;}
case 0x5646a: { next=0x5646c;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=23;break;}
case 0x5646c: { next=0x56470;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x5647cu;
slot=24;break;}
case 0x56470: { next=0x56472;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=25;break;}
case 0x56472: { next=0x56476;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=26;break;}
case 0x56476: { next=0x5647c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=27;break;}
case 0x5647c: { next=0x56482;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56482u);
next=target;
slot=28;break;}
case 0x56482: { next=0x56488;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x15",6))return 0;
uint32_t b=0x615u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=29;break;}
case 0x56488: { next=0x5648c;
if(memcmp(g_rom+pc,"\x67\x00\x02\xbe",4))return 0;
next=((g_cpu.SR&4)!=0)?0x56748u:next;
slot=30;break;}
case 0x5648c: { next=0x5648e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=31;break;}
case 0x5648e: { next=0x56492;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=32;break;}
case 0x56492: { next=0x56494;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=33;break;}
case 0x56494: { next=0x5649a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5649au);
next=target;
slot=34;break;}
case 0x5649a: { next=0x5649c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=35;break;}
case 0x5649c: { next=0x564a0;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(value));
render_nz(value,2);
slot=36;break;}
case 0x564a0: { next=0x564a2;
if(memcmp(g_rom+pc,"\x24\x4d",2))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
g_cpu.A[2]=value;
slot=37;break;}
case 0x564a2: { next=0x564a8;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x09\x00\x0e",6))return 0;
uint32_t value=0x9000eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=38;break;}
case 0x564a8: { next=0x564ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x564aeu);
next=target;
slot=39;break;}
case 0x564ae: { next=0x564b2;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x564b2: { next=0x564b4;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=41;break;}
case 0x564b4: { next=0x564b8;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=42;break;}
case 0x564b8: { next=0x564ba;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=43;break;}
case 0x564ba: { next=0x564c0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x564c0u);
next=target;
slot=44;break;}
case 0x564c0: { next=0x564c6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x564c6u);
next=target;
slot=45;break;}
case 0x564c6: { next=0x564ca;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (78)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=46;break;}
case 0x564ca: { next=0x564cc;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=47;break;}
case 0x564cc: { next=0x564ce;
if(memcmp(g_rom+pc,"\x66\x08",2))return 0;
next=((g_cpu.SR&4)==0)?0x564d6u:next;
slot=48;break;}
case 0x564ce: { next=0x564d0;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=49;break;}
case 0x564d0: { next=0x564d4;
if(memcmp(g_rom+pc,"\x61\x00\x02\x56",4))return 0;
uint32_t target=0x56728u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x564d4u);
next=target;
slot=50;break;}
case 0x564d4: { next=0x564d6;
if(memcmp(g_rom+pc,"\x70\x58",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x58;
render_nz(g_cpu.D[0],4);
slot=51;break;}
case 0x564d6: { next=0x564da;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(value));
render_nz(value,2);
slot=52;break;}
case 0x564da: { next=0x564de;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (74)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=53;break;}
case 0x564de: { next=0x564e0;
if(memcmp(g_rom+pc,"\x66\x1c",2))return 0;
next=((g_cpu.SR&4)==0)?0x564fcu:next;
slot=54;break;}
case 0x564e0: { next=0x564e2;
if(memcmp(g_rom+pc,"\x70\x11",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x11;
render_nz(g_cpu.D[0],4);
slot=55;break;}
case 0x564e2: { next=0x564e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x564e8u);
next=target;
slot=56;break;}
case 0x564e8: { next=0x564ea;
if(memcmp(g_rom+pc,"\x64\x12",2))return 0;
next=((g_cpu.SR&1)==0)?0x564fcu:next;
slot=57;break;}
case 0x564ea: { next=0x564ec;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=58;break;}
case 0x564ec: { next=0x564f0;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (74)),(uint16_t)(value));
render_nz(value,2);
slot=59;break;}
case 0x564f0: { next=0x564f2;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=60;break;}
case 0x564f2: { next=0x564f6;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x46",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=61;break;}
case 0x564f6: { next=0x564fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xc8",6))return 0;
uint32_t target=0x293c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x564fcu);
next=target;
slot=62;break;}
case 0x564fc: { next=0x564fe;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=63;break;}
case 0x564fe: { next=0x56500;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=64;break;}
case 0x56500: { next=0x56502;
if(memcmp(g_rom+pc,"\x66\x1a",2))return 0;
next=((g_cpu.SR&4)==0)?0x5651cu:next;
slot=65;break;}
case 0x56502: { next=0x56506;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=66;break;}
case 0x56506: { next=0x5650c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x01\x05",6))return 0;
uint32_t value=0x105u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=67;break;}
case 0x5650c: { next=0x56516;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x65\x48\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x56548u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=68;break;}
case 0x56516: { next=0x5651c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5651cu);
next=target;
slot=69;break;}
case 0x5651c: { next=0x56520;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=70;break;}
case 0x56520: { next=0x56522;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=71;break;}
case 0x56522: { next=0x56526;
if(memcmp(g_rom+pc,"\x66\x00\xff\x90",4))return 0;
next=((g_cpu.SR&4)==0)?0x564b4u:next;
slot=72;break;}
case 0x56526: { next=0x56528;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=73;break;}
case 0x56528: { next=0x5652e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5652eu);
next=target;
slot=74;break;}
case 0x5652e: { next=0x56534;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56534u);
next=target;
slot=75;break;}
case 0x56534: { next=0x5653a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5653au);
next=target;
slot=76;break;}
case 0x5653a: { next=0x56540;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x54",6))return 0;
uint32_t target=0x29554u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56540u);
next=target;
slot=77;break;}
case 0x56540: { next=0x56542;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=78;break;}
case 0x56542: { next=0x56548;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=79;break;}
case 0x56548: { next=0x5654a;
if(memcmp(g_rom+pc,"\x24\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=80;break;}
case 0x5654a: { next=0x56550;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\xb7\xf4",6))return 0;
uint32_t value=0x3b7f4u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=81;break;}
case 0x56550: { next=0x56554;
if(memcmp(g_rom+pc,"\x22\x76\x08\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (4)));
g_cpu.A[1]=value;
slot=82;break;}
case 0x56554: { next=0x5655a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x90\x12",6))return 0;
uint32_t target=0x29012u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5655au);
next=target;
slot=83;break;}
case 0x5655a: { next=0x5655e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=84;break;}
case 0x5655e: { next=0x56560;
if(memcmp(g_rom+pc,"\x70\x51",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x51;
render_nz(g_cpu.D[0],4);
slot=85;break;}
case 0x56560: { next=0x56564;
if(memcmp(g_rom+pc,"\x31\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=86;break;}
case 0x56564: { next=0x5656c;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x78\x00\x40",8))return 0;
uint32_t value=0x11e78u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=87;break;}
case 0x5656c: { next=0x56572;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x0f\x00\x48",6))return 0;
uint32_t value=0xfu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=88;break;}
case 0x56572: { next=0x56578;
if(memcmp(g_rom+pc,"\x31\x6a\x00\x22\x00\x22",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (34)));
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=89;break;}
case 0x56578: { next=0x5657c;
if(memcmp(g_rom+pc,"\x42\x68\x00\x2e",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=90;break;}
case 0x5657c: { next=0x56580;
if(memcmp(g_rom+pc,"\x42\x68\x00\x30",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=91;break;}
case 0x56580: { next=0x56584;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=92;break;}
case 0x56584: { next=0x56588;
if(memcmp(g_rom+pc,"\x08\xc0\x00\x09",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&(1u<<9))?0:4);
g_cpu.D[0]|=(1u<<9);
slot=93;break;}
case 0x56588: { next=0x5658c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=94;break;}
case 0x5658c: { next=0x56590;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=95;break;}
case 0x56590: { next=0x56592;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=96;break;}
case 0x56592: { next=0x56594;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=97;break;}
case 0x56594: { next=0x5659a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x86",6))return 0;
uint32_t target=0x1c386u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5659au);
next=target;
slot=98;break;}
case 0x5659a: { next=0x5659e;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=99;break;}
case 0x5659e: { next=0x565a4;
if(memcmp(g_rom+pc,"\x04\x68\x00\x1e\x00\x14",6))return 0;
uint32_t b=0x1eu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
slot=100;break;}
case 0x565a4: { next=0x565aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x565aau);
next=target;
slot=101;break;}
case 0x565aa: { next=0x565ac;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=102;break;}
case 0x565ac: { next=0x565b0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x565bcu;
slot=103;break;}
case 0x565b0: { next=0x565b2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=104;break;}
case 0x565b2: { next=0x565b6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=105;break;}
case 0x565b6: { next=0x565bc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=106;break;}
case 0x565bc: { next=0x565c2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd8\x70",6))return 0;
next=0x2d870u;
slot=107;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions88_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions88_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions88_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
