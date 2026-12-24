/* AUTO-GENERATED static C. See generate_actions75.py and ACTION75_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions75_instructions;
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

static const unsigned pcs[]={0x1b588,0x1b58c,0x1b590,0x1b592,0x1b596,0x1b59c,0x1e92c,0x1e932,0x1e938,0x1e93a,0x1e940,0x1e946,0x1e948,0x1e94c,0x1e94e,0x1e950,0x1e954,0x22f1c,0x22f22,0x22f24,0x22f2a,0x22f30,0x22f32,0x22f38,0x22f3e,0x2b350,0x2b352,0x2b354,0x2b358,0x2b35e,0x2b360,0x2b364,0x2b366,0x2b36c,0x2b372,0x2b378,0x2b384,0x2b388,0x2b38a,0x2b38e,0x2b394,0x2b398,0x2b39e,0x2b3a0,0x2b3a4,0x2b3ae,0x2b3b2,0x2b3b8,0x2b3ba,0x2b3c2,0x2b3c6,0x2b3cc,0x2b3ce,0x2b3d4,0x2b3d8,0x2b3da,0x2b3e0,0x2b3e2,0x2b3e4,0x2b3ea,0x2b3f0,0x2b3f6,0x2b3f8,0x2b3fe,0x2b406,0x2b40a,0x2b40c,0x2b410,0x2b416,0x2b41c,0x2b422,0x2b424,0x2b428,0x2b42a,0x2b42c,0x2b432,0x2b434,0x2b438,0x2b43c,0x2b440,0x2b442,0x2b446,0x2b44c,0x2b44e,0x2b452,0x2b456,0x2b458,0x2b45e,0x2b464,0x2b466,0x2b468,0x2b46e,0x2b474,0x2b478,0x2b47c,0x2b482,0x2b488,0x2b48e,0x2b492,0x2b498,0x2b49e,0x2b4a0,0x2b4a4,0x2b4a6,0x2b4aa,0x2b4b0,0x320c6,0x320c8,0x320ce,0x320d0,0x320d6,0x320dc,0x320e2,0x320ea,0x320f0,0x320f4,0x320fc,0x320fe,0x32102,0x32106,0x32108,0x3210c,0x32112,0x32118,0x3211e,0x32124,0x3212a,0x3212c,0x32132,0x32134,0x3213a,0x32140,0x32148,0x3214a,0x32150,0x32152,0x32158,0x3215c,0x32160,0x32278,0x3227a,0x32280,0x32286,0x3228a,0x3228c,0x32290,0x32296,0x3229c,0x322a6,0x322ac,0x322ae,0x322b4,0x322b8,0x322ba,0x322be,0x322c4,0x322c6,0x322cc,0x322d0,0x322d2,0x322d6,0x322dc,0x322de,0x322e4,0x322ea,0x322ec,0x322f2,0x3c6d8,0x3c6dc,0x3c6e0,0x3c6e4,0x3c6e6,0x3c6ec,0x3c6f0,0x3c6f4};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions75_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b588:return 2;case 0x1e932:return 2;case 0x1e93a:return 2;case 0x1e940:return 2;case 0x22f1c:return 2;case 0x22f24:return 2;case 0x22f2a:return 2;case 0x22f32:return 2;case 0x22f38:return 2;case 0x2b354:return 2;case 0x2b358:return 2;case 0x2b360:return 2;case 0x2b36c:return 2;case 0x2b398:return 2;case 0x2b3a0:return 2;case 0x2b3ae:return 2;case 0x2b3ce:return 2;case 0x2b3e4:return 2;case 0x2b3ea:return 2;case 0x2b424:return 2;case 0x2b42c:return 2;case 0x2b434:return 2;case 0x2b44e:return 2;case 0x2b458:return 2;case 0x2b45e:return 2;case 0x2b468:return 2;case 0x2b482:return 2;case 0x2b488:return 2;case 0x2b492:return 2;case 0x320c8:return 2;case 0x320d0:return 2;case 0x320dc:return 2;case 0x3210c:return 2;case 0x32124:return 2;case 0x3212c:return 2;case 0x32134:return 2;case 0x32152:return 2;case 0x3227a:return 2;case 0x32286:return 2;case 0x32290:return 2;case 0x322a6:return 2;case 0x322c6:return 2;case 0x322de:return 2;case 0x322ec:return 2;case 0x3c6e4:return 3;default:return 0;}}
int umk3_native_actions75_step(unsigned pc){if(pc<0x1b588||pc>0x3c6f4)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1b588: { next=0x1b58c;
if(memcmp(g_rom+pc,"\x61\x00\x03\x26",4))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b58cu);
next=target;
slot=0;break;}
case 0x1b58c: { next=0x1b590;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b59cu;
slot=1;break;}
case 0x1b590: { next=0x1b592;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=2;break;}
case 0x1b592: { next=0x1b596;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=3;break;}
case 0x1b596: { next=0x1b59c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xe9\x2c",6))return 0;
next=0x1e92cu;
slot=4;break;}
case 0x1b59c: { next=0x1b5a0;
if(memcmp(g_rom+pc,"\x60\x00\x01\x04",4))return 0;
next=(1)?0x1b6a2u:next;
slot=5;break;}
case 0x1e92c: { next=0x1e932;
if(memcmp(g_rom+pc,"\x3b\x7c\x01\x0c\x00\x3e",6))return 0;
uint32_t value=0x10cu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=6;break;}
case 0x1e932: { next=0x1e938;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e938u);
next=target;
slot=7;break;}
case 0x1e938: { next=0x1e93a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=8;break;}
case 0x1e93a: { next=0x1e940;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e940u);
next=target;
slot=9;break;}
case 0x1e940: { next=0x1e946;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xf6",6))return 0;
uint32_t target=0x280f6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e946u);
next=target;
slot=10;break;}
case 0x1e946: { next=0x1e948;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=11;break;}
case 0x1e948: { next=0x1e94c;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x6a",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (106)),(uint16_t)(value));
render_nz(value,2);
slot=12;break;}
case 0x1e94c: { next=0x1e94e;
if(memcmp(g_rom+pc,"\x72\x0f",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[1],4);
slot=13;break;}
case 0x1e94e: { next=0x1e950;
if(memcmp(g_rom+pc,"\x74\x03",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[2],4);
slot=14;break;}
case 0x1e950: { next=0x1e954;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x18",4))return 0;
uint32_t value=0x18u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=15;break;}
case 0x1e954: { next=0x1e956;
if(memcmp(g_rom+pc,"\x60\x28",2))return 0;
next=(1)?0x1e97eu:next;
slot=16;break;}
case 0x22f1c: { next=0x22f22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xaa",6))return 0;
uint32_t target=0x28baau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22f22u);
next=target;
slot=17;break;}
case 0x22f22: { next=0x22f24;
if(memcmp(g_rom+pc,"\x70\x35",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x35;
render_nz(g_cpu.D[0],4);
slot=18;break;}
case 0x22f24: { next=0x22f2a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22f2au);
next=target;
slot=19;break;}
case 0x22f2a: { next=0x22f30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\xf6",6))return 0;
uint32_t target=0x28bf6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22f30u);
next=target;
slot=20;break;}
case 0x22f30: { next=0x22f32;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=21;break;}
case 0x22f32: { next=0x22f38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22f38u);
next=target;
slot=22;break;}
case 0x22f38: { next=0x22f3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x22f3eu);
next=target;
slot=23;break;}
case 0x22f3e: { next=0x22f44;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x97\x4e",6))return 0;
next=0x2974eu;
slot=24;break;}
case 0x2b350: { next=0x2b352;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=25;break;}
case 0x2b352: { next=0x2b354;
if(memcmp(g_rom+pc,"\x72\x1b",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[1],4);
slot=26;break;}
case 0x2b354: { next=0x2b358;
if(memcmp(g_rom+pc,"\x61\x00\x07\xc0",4))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b358u);
next=target;
slot=27;break;}
case 0x2b358: { next=0x2b35e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\xc6\xe6",6))return 0;
uint32_t target=0x3c6e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b35eu);
next=target;
slot=28;break;}
case 0x2b35e: { next=0x2b360;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=29;break;}
case 0x2b360: { next=0x2b364;
if(memcmp(g_rom+pc,"\x61\x00\x27\x26",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b364u);
next=target;
slot=30;break;}
case 0x2b364: { next=0x2b366;
if(memcmp(g_rom+pc,"\x26\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[3]=value;
slot=31;break;}
case 0x2b366: { next=0x2b36c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x24",6))return 0;
uint32_t value=0x30024u & 0xffffffffu;
g_cpu.A[1]=value;
slot=32;break;}
case 0x2b36c: { next=0x2b372;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b372u);
next=target;
slot=33;break;}
case 0x2b372: { next=0x2b378;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x07",6))return 0;
uint32_t b=0x507u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=34;break;}
case 0x2b378: { next=0x2b37a;
if(memcmp(g_rom+pc,"\x66\x0a",2))return 0;
next=((g_cpu.SR&4)==0)?0x2b384u:next;
slot=35;break;}
case 0x2b384: { next=0x2b388;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b394u;
slot=36;break;}
case 0x2b388: { next=0x2b38a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=37;break;}
case 0x2b38a: { next=0x2b38e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=38;break;}
case 0x2b38e: { next=0x2b394;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=39;break;}
case 0x2b394: { next=0x2b398;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x2b398: { next=0x2b39e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b39eu);
next=target;
slot=41;break;}
case 0x2b39e: { next=0x2b3a0;
if(memcmp(g_rom+pc,"\x70\x28",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x2b3a0: { next=0x2b3a4;
if(memcmp(g_rom+pc,"\x61\x00\x22\xec",4))return 0;
uint32_t target=0x2d68eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b3a4u);
next=target;
slot=43;break;}
case 0x2b3a4: { next=0x2b3ae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xb3\xe0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2b3e0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=44;break;}
case 0x2b3ae: { next=0x2b3b2;
if(memcmp(g_rom+pc,"\x61\x00\x25\x54",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b3b2u);
next=target;
slot=45;break;}
case 0x2b3b2: { next=0x2b3b8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=46;break;}
case 0x2b3b8: { next=0x2b3ba;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=47;break;}
case 0x2b3ba: { next=0x2b3bc;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2b3c2u:next;
slot=48;break;}
case 0x2b3c2: { next=0x2b3c6;
if(memcmp(g_rom+pc,"\x2d\x81\x08\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=49;break;}
case 0x2b3c6: { next=0x2b3cc;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x04\x00\x3e",6))return 0;
uint32_t value=0x604u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=50;break;}
case 0x2b3cc: { next=0x2b3ce;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=51;break;}
case 0x2b3ce: { next=0x2b3d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b3d4u);
next=target;
slot=52;break;}
case 0x2b3d4: { next=0x2b3d8;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x24",4))return 0;
uint32_t value=0x24u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=53;break;}
case 0x2b3d8: { next=0x2b3da;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=54;break;}
case 0x2b3da: { next=0x2b3e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x3a",6))return 0;
next=0x1c03au;
slot=55;break;}
case 0x2b3e0: { next=0x2b3e2;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=56;break;}
case 0x2b3e2: { next=0x2b3e4;
if(memcmp(g_rom+pc,"\x72\x20",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[1],4);
slot=57;break;}
case 0x2b3e4: { next=0x2b3ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b3eau);
next=target;
slot=58;break;}
case 0x2b3ea: { next=0x2b3f0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b3f0u);
next=target;
slot=59;break;}
case 0x2b3f0: { next=0x2b3f6;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x01",6))return 0;
uint32_t value=0x30001u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=60;break;}
case 0x2b3f6: { next=0x2b3f8;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=61;break;}
case 0x2b3f8: { next=0x2b3fe;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x08\x00\x00",6))return 0;
uint32_t b=0x80000u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=62;break;}
case 0x2b3fe: { next=0x2b400;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2b406u:next;
slot=63;break;}
case 0x2b406: { next=0x2b40a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b416u;
slot=64;break;}
case 0x2b40a: { next=0x2b40c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=65;break;}
case 0x2b40c: { next=0x2b410;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=66;break;}
case 0x2b410: { next=0x2b416;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=67;break;}
case 0x2b416: { next=0x2b41c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x06\x00\x4b",6))return 0;
uint32_t value=0x6004bu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=68;break;}
case 0x2b41c: { next=0x2b422;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x13\x00\x28",6))return 0;
uint32_t value=0x130028u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=69;break;}
case 0x2b422: { next=0x2b424;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=70;break;}
case 0x2b424: { next=0x2b428;
if(memcmp(g_rom+pc,"\x61\x00\x26\x40",4))return 0;
uint32_t target=0x2da66u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b428u);
next=target;
slot=71;break;}
case 0x2b428: { next=0x2b42a;
if(memcmp(g_rom+pc,"\x65\x22",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2b44cu:next;
slot=72;break;}
case 0x2b42a: { next=0x2b42c;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=73;break;}
case 0x2b42c: { next=0x2b432;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b432u);
next=target;
slot=74;break;}
case 0x2b432: { next=0x2b434;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=75;break;}
case 0x2b434: { next=0x2b438;
if(memcmp(g_rom+pc,"\x61\x00\x24\x90",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b438u);
next=target;
slot=76;break;}
case 0x2b438: { next=0x2b43c;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x15",4))return 0;
uint32_t value=0x15u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=77;break;}
case 0x2b43c: { next=0x2b440;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b44cu;
slot=78;break;}
case 0x2b440: { next=0x2b442;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=79;break;}
case 0x2b442: { next=0x2b446;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=80;break;}
case 0x2b446: { next=0x2b44c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=81;break;}
case 0x2b44c: { next=0x2b44e;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=82;break;}
case 0x2b44e: { next=0x2b452;
if(memcmp(g_rom+pc,"\x61\x00\x26\x38",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b452u);
next=target;
slot=83;break;}
case 0x2b452: { next=0x2b456;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=84;break;}
case 0x2b456: { next=0x2b458;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=85;break;}
case 0x2b458: { next=0x2b45e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x78",6))return 0;
uint32_t target=0x1c378u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b45eu);
next=target;
slot=86;break;}
case 0x2b45e: { next=0x2b464;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b464u);
next=target;
slot=87;break;}
case 0x2b464: { next=0x2b466;
if(memcmp(g_rom+pc,"\x70\x80",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x80;
render_nz(g_cpu.D[0],4);
slot=88;break;}
case 0x2b466: { next=0x2b468;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=89;break;}
case 0x2b468: { next=0x2b46e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b46eu);
next=target;
slot=90;break;}
case 0x2b46e: { next=0x2b474;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=91;break;}
case 0x2b474: { next=0x2b478;
if(memcmp(g_rom+pc,"\x04\x40\x00\xe0",4))return 0;
uint32_t b=0xe0u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=92;break;}
case 0x2b478: { next=0x2b47c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=93;break;}
case 0x2b47c: { next=0x2b482;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x04\x00\x08",6))return 0;
uint32_t value=0x40008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=94;break;}
case 0x2b482: { next=0x2b488;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b488u);
next=target;
slot=95;break;}
case 0x2b488: { next=0x2b48e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b48eu);
next=target;
slot=96;break;}
case 0x2b48e: { next=0x2b492;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=97;break;}
case 0x2b492: { next=0x2b498;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b498u);
next=target;
slot=98;break;}
case 0x2b498: { next=0x2b49e;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[1]+=value;
slot=99;break;}
case 0x2b49e: { next=0x2b4a0;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=100;break;}
case 0x2b4a0: { next=0x2b4a4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2b4b0u;
slot=101;break;}
case 0x2b4a4: { next=0x2b4a6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=102;break;}
case 0x2b4a6: { next=0x2b4aa;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=103;break;}
case 0x2b4aa: { next=0x2b4b0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=104;break;}
case 0x2b4b0: { next=0x2b4b4;
if(memcmp(g_rom+pc,"\x60\x00\x23\xbe",4))return 0;
next=(1)?0x2d870u:next;
slot=105;break;}
case 0x320c6: { next=0x320c8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=106;break;}
case 0x320c8: { next=0x320ce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x320ceu);
next=target;
slot=107;break;}
case 0x320ce: { next=0x320d0;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=108;break;}
case 0x320d0: { next=0x320d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x320d6u);
next=target;
slot=109;break;}
case 0x320d6: { next=0x320dc;
if(memcmp(g_rom+pc,"\x2a\x3c\x80\x17\x00\xd3",6))return 0;
uint32_t value=0x801700d3u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=110;break;}
case 0x320dc: { next=0x320e2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x320e2u);
next=target;
slot=111;break;}
case 0x320e2: { next=0x320ea;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\xfa\x00\x40",8))return 0;
uint32_t value=0x11efau & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=112;break;}
case 0x320ea: { next=0x320f0;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x3c\x00\x48",6))return 0;
uint32_t value=0x3cu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=113;break;}
case 0x320f0: { next=0x320f4;
if(memcmp(g_rom+pc,"\x32\x3c\x00\xa0",4))return 0;
uint32_t value=0xa0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=114;break;}
case 0x320f4: { next=0x320fc;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x02\x00\xff\xf2\x2e",8))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=m68k_read16(0xfff22eu);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=115;break;}
case 0x320fc: { next=0x320fe;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0x32102u:next;
slot=116;break;}
case 0x320fe: { next=0x32102;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x80",4))return 0;
uint32_t value=0x80u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=117;break;}
case 0x32102: { next=0x32106;
if(memcmp(g_rom+pc,"\x31\x41\x00\x22",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=118;break;}
case 0x32106: { next=0x32108;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=119;break;}
case 0x32108: { next=0x3210c;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=120;break;}
case 0x3210c: { next=0x32112;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32112u);
next=target;
slot=121;break;}
case 0x32112: { next=0x32118;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xd5\x00\x10",6))return 0;
uint32_t value=0xd5u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=122;break;}
case 0x32118: { next=0x3211e;
if(memcmp(g_rom+pc,"\x31\x7c\x00\x72\x00\x14",6))return 0;
uint32_t value=0x72u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=123;break;}
case 0x3211e: { next=0x32124;
if(memcmp(g_rom+pc,"\x31\x7c\x40\x00\x00\x18",6))return 0;
uint32_t value=0x4000u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (24)),(uint16_t)(value));
render_nz(value,2);
slot=124;break;}
case 0x32124: { next=0x3212a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\x9a",6))return 0;
uint32_t target=0x2959au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3212au);
next=target;
slot=125;break;}
case 0x3212a: { next=0x3212c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=126;break;}
case 0x3212c: { next=0x32132;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32132u);
next=target;
slot=127;break;}
case 0x32132: { next=0x32134;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=128;break;}
case 0x32134: { next=0x3213a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3213au);
next=target;
slot=129;break;}
case 0x3213a: { next=0x32140;
if(memcmp(g_rom+pc,"\x26\x79\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.A[3]=value;
slot=130;break;}
case 0x32140: { next=0x32148;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x02\x00\xff\xf2\x2e",8))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=m68k_read16(0xfff22eu);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=131;break;}
case 0x32148: { next=0x3214a;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0x32150u:next;
slot=132;break;}
case 0x3214a: { next=0x32150;
if(memcmp(g_rom+pc,"\x26\x79\x00\xff\xf3\x8a",6))return 0;
uint32_t value=m68k_read32(0xfff38au);
g_cpu.A[3]=value;
slot=133;break;}
case 0x32150: { next=0x32152;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=134;break;}
case 0x32152: { next=0x32158;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\x64",6))return 0;
uint32_t target=0x28964u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32158u);
next=target;
slot=135;break;}
case 0x32158: { next=0x3215c;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=136;break;}
case 0x3215c: { next=0x32160;
if(memcmp(g_rom+pc,"\x67\x00\x05\x60",4))return 0;
next=((g_cpu.SR&4)!=0)?0x326beu:next;
slot=137;break;}
case 0x32160: { next=0x32166;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=138;break;}
case 0x32278: { next=0x3227a;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=139;break;}
case 0x3227a: { next=0x32280;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x20",6))return 0;
uint32_t target=0x28120u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32280u);
next=target;
slot=140;break;}
case 0x32280: { next=0x32286;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x0c\x00\x12",6))return 0;
uint32_t value=0xc0012u & 0xffffffffu;
g_cpu.A[3]=value;
slot=141;break;}
case 0x32286: { next=0x3228a;
if(memcmp(g_rom+pc,"\x61\x00\x17\x00",4))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3228au);
next=target;
slot=142;break;}
case 0x3228a: { next=0x3228c;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=143;break;}
case 0x3228c: { next=0x32290;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=144;break;}
case 0x32290: { next=0x32296;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xae\x2a",6))return 0;
uint32_t target=0xae2au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32296u);
next=target;
slot=145;break;}
case 0x32296: { next=0x3229c;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x01",6))return 0;
uint32_t value=0x201u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=146;break;}
case 0x3229c: { next=0x322a6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x39\xae\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x339aeu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=147;break;}
case 0x322a6: { next=0x322ac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x322acu);
next=target;
slot=148;break;}
case 0x322ac: { next=0x322ae;
if(memcmp(g_rom+pc,"\x22\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=149;break;}
case 0x322ae: { next=0x322b4;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x23\x4a",6))return 0;
uint32_t value=0x3234au & 0xffffffffu;
g_cpu.A[3]=value;
slot=150;break;}
case 0x322b4: { next=0x322b8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x322c4u;
slot=151;break;}
case 0x322b8: { next=0x322ba;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=152;break;}
case 0x322ba: { next=0x322be;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=153;break;}
case 0x322be: { next=0x322c4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x30\xc8",6))return 0;
next=0x330c8u;
slot=154;break;}
case 0x322c4: { next=0x322c6;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=155;break;}
case 0x322c6: { next=0x322cc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x322ccu);
next=target;
slot=156;break;}
case 0x322cc: { next=0x322d0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x322dcu;
slot=157;break;}
case 0x322d0: { next=0x322d2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=158;break;}
case 0x322d2: { next=0x322d6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=159;break;}
case 0x322d6: { next=0x322dc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x38\x88",6))return 0;
next=0x33888u;
slot=160;break;}
case 0x322dc: { next=0x322de;
if(memcmp(g_rom+pc,"\x70\x50",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[0],4);
slot=161;break;}
case 0x322de: { next=0x322e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x322e4u);
next=target;
slot=162;break;}
case 0x322e4: { next=0x322ea;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x01\x11",6))return 0;
uint32_t value=0x111u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=163;break;}
case 0x322ea: { next=0x322ec;
if(memcmp(g_rom+pc,"\x72\xff",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xff;
render_nz(g_cpu.D[1],4);
slot=164;break;}
case 0x322ec: { next=0x322f2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x9a\xca",6))return 0;
uint32_t target=0x29acau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x322f2u);
next=target;
slot=165;break;}
case 0x322f2: { next=0x322f8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=166;break;}
case 0x3c6d8: { next=0x3c6dc;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x42",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (66)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=167;break;}
case 0x3c6dc: { next=0x3c6e0;
if(memcmp(g_rom+pc,"\x02\x40\xff\xdf",4))return 0;
uint32_t b=0xffdfu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=168;break;}
case 0x3c6e0: { next=0x3c6e4;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x42",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (66)),(uint16_t)(value));
render_nz(value,2);
slot=169;break;}
case 0x3c6e4: { next=0x3c6e6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=170;break;}
case 0x3c6e6: { next=0x3c6ec;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x00\x00\x46",6))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (70)),(uint8_t)(value));
render_nz(value,1);
slot=171;break;}
case 0x3c6ec: { next=0x3c6f0;
if(memcmp(g_rom+pc,"\x32\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=172;break;}
case 0x3c6f0: { next=0x3c6f4;
if(memcmp(g_rom+pc,"\x08\x01\x00\x06",4))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<6))?0:4);
slot=173;break;}
case 0x3c6f4: { next=0x3c6f8;
if(memcmp(g_rom+pc,"\x67\x00\xff\xe2",4))return 0;
next=((g_cpu.SR&4)!=0)?0x3c6d8u:next;
slot=174;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions75_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions75_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions75_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
