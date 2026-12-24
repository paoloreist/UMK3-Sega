/* AUTO-GENERATED static C. See generate_cfg56.py and CFG56_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_cfg56_instructions;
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

static const unsigned pcs[]={0x14e0e,0x14e16,0x14e18,0x14e20,0x14e22,0x15dbc,0x15dc2,0x15dc6,0x15dc8,0x15dcc,0x1ab82,0x1abc0,0x1b322,0x1b328,0x1b32a,0x1b32e,0x1b334,0x1b33a,0x1b340,0x1b370,0x1b376,0x1b37c,0x1b382,0x1b388,0x1b38e,0x1b394,0x1b5d0,0x1b5d4,0x1b5d8,0x1b5da,0x1b5de,0x1bf96,0x1bf98,0x1bf9a,0x1bf9c,0x1bfa0,0x1bfa2,0x1bfa4,0x1bfa6,0x1d7b6,0x1d7bc,0x1d7c2,0x1d7c6,0x1d7c8,0x1d7d2,0x1d874,0x1d87e,0x1e016,0x1e020,0x1e4ee,0x1e4f4,0x1e4fa,0x1e4fe,0x1e504,0x1e508,0x1e50c,0x1e516,0x1e52a,0x1e52e,0x1e534,0x1e538,0x1e53e,0x1e544,0x1e548,0x1e54a,0x1e554,0x1e998,0x1e99a,0x1e99e,0x1e9a0,0x1e9a4,0x1eb20,0x1eb26,0x1eb2a,0x1eb2c,0x1eb32,0x1eb38,0x1eb3a,0x1eb3e,0x1eb40,0x1eb46,0x1eb4c,0x1eb50,0x1eb56,0x1eb5a,0x1eb5c,0x1eb62,0x1eb68,0x1eb6e,0x1eb70,0x1eb74,0x1eb76,0x1eb78,0x1eb7c,0x1eb7e,0x1eb82,0x1eb84,0x1eb88,0x1eb8a,0x1eb90,0x1eb92,0x1eb96,0x1eb98,0x1eb9c,0x1eba0,0x1eba2,0x1eba6,0x1ebaa,0x1ebb0,0x1ebb2,0x1ebb6,0x1ebb8,0x1ebbc,0x1ebc8,0x1ebce,0x1ebd0,0x1ebd4,0x1ebd6,0x1ebda,0x1ebe6,0x1ebe8,0x1ebec,0x1ebf0,0x1ebf2,0x1ebf8,0x1ebfa,0x1ebfc,0x1ec02,0x1ec04,0x1ec08,0x1ec0c,0x1ec10,0x1ec16,0x1ec1c,0x1ec22,0x1ec28,0x1ec2e,0x1ec30,0x1ec32,0x1ec38,0x1f18c,0x1f192,0x200c0,0x200c8,0x200cc,0x200e6,0x200ec,0x23948,0x2394a,0x2394e,0x23950,0x23984,0x2398a,0x23990,0x23996,0x23998,0x2399e,0x239a2,0x239a4,0x239a8,0x239e4,0x239ee,0x239f4,0x239fa,0x23a00,0x23a08,0x23a0e,0x23a14,0x23a18,0x23a1e,0x23a24,0x23a2a,0x24368,0x2436a,0x2436c,0x24a7c,0x2645c,0x26460,0x26466,0x26468,0x2646c,0x264aa,0x264b0,0x264b6,0x264ba,0x264bc,0x264c2,0x264c8,0x264ca,0x264d0,0x264d4,0x264d6,0x264da,0x264e4,0x264ee,0x264f4,0x26ba4,0x26ba6,0x26ba8,0x26bae,0x26bb0,0x26e46,0x28ca4,0x2b772,0x2b77c,0x2bb0e,0x2bb14,0x2bd94,0x2bd96,0x2bd9c,0x2bda2,0x2bda6,0x2bda8,0x2bdac,0x2bed8,0x2c13c,0x2c13e,0x2c144,0x2c146,0x2c14a,0x2c14c,0x2c150,0x2c152,0x2c158,0x2c15a,0x2c15e,0x2c160,0x2c164,0x2d512,0x2d514,0x2d516,0x2d9d4,0x2d9d8,0x2dc58,0x2dc5c,0x2dc60,0x2dc62,0x2dc66,0x2e878,0x2e87e,0x2e884,0x2e89e,0x2e992,0x2e998,0x2e99e,0x2e9a0,0x2e9a2,0x2e9a8,0x2e9aa,0x2e9b0,0x2e9b6,0x2e9ba,0x2e9be,0x2e9c2,0x2e9c4,0x2e9c8,0x2e9cc,0x2e9ce,0x2e9d0,0x2e9d6,0x2e9dc,0x2e9e0,0x2e9e6,0x2e9e8,0x2e9ee,0x2e9f4,0x2e9fa,0x2e9fc,0x2ea00,0x2ea02,0x2ea06,0x2eaa0,0x2eaa4,0x2eaa8,0x2eaaa,0x2eaae,0x2eee8,0x2eef6,0x2ef12,0x2ef5c,0x2ef5e,0x2ef60,0x2ef66,0x2ef6c,0x2ef6e,0x2ef72,0x2ef74,0x2ef78,0x2efc2,0x2efc8,0x2efcc,0x2efd0,0x2efd2,0x2efd6,0x2fb1e,0x30358,0x3035e,0x30362,0x30364,0x3036a,0x3036e,0x30370,0x30374,0x30376,0x30378,0x3037a,0x3037c,0x3037e,0x30380,0x30382,0x30384,0x30386,0x3038c,0x3038e,0x30394,0x30396,0x30398,0x3039e,0x303a0,0x303a2,0x303a4,0x303a8,0x30402,0x30408,0x3040a,0x30410,0x3372c,0x33774,0x33778,0x3377e,0x369ca,0x3a264,0x563c2};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_cfg56_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b334:return 2;case 0x1b33a:return 2;case 0x1b376:return 2;case 0x1b37c:return 2;case 0x1b382:return 2;case 0x1b388:return 2;case 0x1b38e:return 2;case 0x1bfa6:return 2;case 0x1d7b6:return 2;case 0x1d7d2:return 2;case 0x1e4ee:return 2;case 0x1e4fe:return 2;case 0x1e52a:return 2;case 0x1e538:return 2;case 0x1e554:return 2;case 0x1eb2c:return 2;case 0x1eb32:return 2;case 0x1eb40:return 2;case 0x1eb46:return 2;case 0x1eb50:return 2;case 0x1eb8a:return 2;case 0x1ebaa:return 2;case 0x1ebc8:return 2;case 0x1ebf2:return 2;case 0x1ec16:return 2;case 0x1ec1c:return 2;case 0x1ec22:return 2;case 0x1ec28:return 2;case 0x1ec32:return 2;case 0x1ec38:return 3;case 0x1f18c:return 2;case 0x239ee:return 2;case 0x239f4:return 2;case 0x23a0e:return 2;case 0x23a1e:return 2;case 0x23a24:return 2;case 0x2646c:return 2;case 0x264aa:return 2;case 0x264b0:return 2;case 0x264ee:return 2;case 0x2b77c:return 2;case 0x2bb0e:return 2;case 0x2bd96:return 2;case 0x2c13e:return 2;case 0x2c14c:return 2;case 0x2c152:return 2;case 0x2e878:return 2;case 0x2e87e:return 2;case 0x2e89e:return 2;case 0x2e998:return 2;case 0x2e9a2:return 2;case 0x2e9b0:return 2;case 0x2e9d0:return 2;case 0x2e9d6:return 2;case 0x2e9e0:return 2;case 0x30364:return 2;case 0x30386:return 2;case 0x30398:return 2;case 0x30402:return 2;case 0x3040a:return 2;case 0x33778:return 2;case 0x3377e:return 3;default:return 0;}}
int umk3_native_cfg56_step(unsigned pc){if(pc<0x14e0e||pc>0x563c2)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x14e0e: { next=0x14e16;
if(memcmp(g_rom+pc,"\x0c\xa8\x80\x01\x00\x16\x00\x36",8))return 0;
uint32_t b=0x80010016u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (54)));
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=0;break;}
case 0x14e16: { next=0x14e18;
if(memcmp(g_rom+pc,"\x65\x0c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x14e24u:next;
slot=1;break;}
case 0x14e18: { next=0x14e20;
if(memcmp(g_rom+pc,"\x0c\xa8\x80\x01\x00\x19\x00\x36",8))return 0;
uint32_t b=0x80010019u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (54)));
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=2;break;}
case 0x14e20: { next=0x14e22;
if(memcmp(g_rom+pc,"\x62\x02",2))return 0;
next=((g_cpu.SR&5)==0)?0x14e24u:next;
slot=3;break;}
case 0x14e22: { next=0x14e24;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=4;break;}
case 0x15dbc: { next=0x15dc2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x80",6))return 0;
uint32_t value=0x80u & 0xffffffffu;
g_cpu.A[2]=value;
slot=5;break;}
case 0x15dc2: { next=0x15dc6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x15dd2u;
slot=6;break;}
case 0x15dc6: { next=0x15dc8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=7;break;}
case 0x15dc8: { next=0x15dcc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=8;break;}
case 0x15dcc: { next=0x15dd2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5d\xe8",6))return 0;
next=0x15de8u;
slot=9;break;}
case 0x1ab82: { next=0x1ab8c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x0a\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0xau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=10;break;}
case 0x1abc0: { next=0x1abc4;
if(memcmp(g_rom+pc,"\x60\x00\xfe\x02",4))return 0;
next=(1)?0x1a9c4u:next;
slot=11;break;}
case 0x1b322: { next=0x1b328;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x00",6))return 0;
uint32_t b=0x0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=12;break;}
case 0x1b328: { next=0x1b32a;
if(memcmp(g_rom+pc,"\x66\x04",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b32eu:next;
slot=13;break;}
case 0x1b32a: { next=0x1b32e;
if(memcmp(g_rom+pc,"\x60\x00\xff\x12",4))return 0;
next=(1)?0x1b23eu:next;
slot=14;break;}
case 0x1b32e: { next=0x1b334;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=15;break;}
case 0x1b334: { next=0x1b33a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b33au);
next=target;
slot=16;break;}
case 0x1b33a: { next=0x1b340;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b340u);
next=target;
slot=17;break;}
case 0x1b340: { next=0x1b342;
if(memcmp(g_rom+pc,"\x60\x0c",2))return 0;
next=(1)?0x1b34eu:next;
slot=18;break;}
case 0x1b370: { next=0x1b376;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=19;break;}
case 0x1b376: { next=0x1b37c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b37cu);
next=target;
slot=20;break;}
case 0x1b37c: { next=0x1b382;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b382u);
next=target;
slot=21;break;}
case 0x1b382: { next=0x1b388;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b388u);
next=target;
slot=22;break;}
case 0x1b388: { next=0x1b38e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b38eu);
next=target;
slot=23;break;}
case 0x1b38e: { next=0x1b394;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b394u);
next=target;
slot=24;break;}
case 0x1b394: { next=0x1b398;
if(memcmp(g_rom+pc,"\x60\x00\x00\xf2",4))return 0;
next=(1)?0x1b488u:next;
slot=25;break;}
case 0x1b5d0: { next=0x1b5d4;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=26;break;}
case 0x1b5d4: { next=0x1b5d8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b5e4u;
slot=27;break;}
case 0x1b5d8: { next=0x1b5da;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=28;break;}
case 0x1b5da: { next=0x1b5de;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=29;break;}
case 0x1b5de: { next=0x1b5e4;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1f\x9e",6))return 0;
next=0x21f9eu;
slot=30;break;}
case 0x1bf96: { next=0x1bf98;
if(memcmp(g_rom+pc,"\x20\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=31;break;}
case 0x1bf98: { next=0x1bf9a;
if(memcmp(g_rom+pc,"\x7e\x0e",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0xe;
render_nz(g_cpu.D[7],4);
slot=32;break;}
case 0x1bf9a: { next=0x1bf9c;
if(memcmp(g_rom+pc,"\xee\xa8",2))return 0;
uint32_t count=g_cpu.D[7]&63u;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a,carry=0;
for(unsigned step=0;step<count;step++){carry=value&1u;value>>=1;}
g_cpu.D[0]=value;
render_nz(value,4);
if(count)g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=33;break;}
case 0x1bf9c: { next=0x1bfa0;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=34;break;}
case 0x1bfa0: { next=0x1bfa2;
if(memcmp(g_rom+pc,"\x7e\x00",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[7],4);
slot=35;break;}
case 0x1bfa2: { next=0x1bfa4;
if(memcmp(g_rom+pc,"\x3e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=36;break;}
case 0x1bfa4: { next=0x1bfa6;
if(memcmp(g_rom+pc,"\x22\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[1]=value;
slot=37;break;}
case 0x1bfa6: { next=0x1bfac;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1bfacu);
next=target;
slot=38;break;}
case 0x1d7b6: { next=0x1d7bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d7bcu);
next=target;
slot=39;break;}
case 0x1d7bc: { next=0x1d7c2;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xb0",6))return 0;
uint32_t b=0xb0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=40;break;}
case 0x1d7c2: { next=0x1d7c6;
if(memcmp(g_rom+pc,"\x65\x00\x17\x10",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=41;break;}
case 0x1d7c6: { next=0x1d7c8;
if(memcmp(g_rom+pc,"\x7c\x01",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[6],4);
slot=42;break;}
case 0x1d7c8: { next=0x1d7d2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x3e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e73eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=43;break;}
case 0x1d7d2: { next=0x1d7d6;
if(memcmp(g_rom+pc,"\x4e\xba\x0d\x8e",4))return 0;
uint32_t target=0x1e562u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d7d6u);
next=target;
slot=44;break;}
case 0x1d874: { next=0x1d87e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x62\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e662u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=45;break;}
case 0x1d87e: { next=0x1d882;
if(memcmp(g_rom+pc,"\x60\x00\x16\x02",4))return 0;
next=(1)?0x1ee82u:next;
slot=46;break;}
case 0x1e016: { next=0x1e020;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x4a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e64au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=47;break;}
case 0x1e020: { next=0x1e024;
if(memcmp(g_rom+pc,"\x60\x00\x0e\x60",4))return 0;
next=(1)?0x1ee82u:next;
slot=48;break;}
case 0x1e4ee: { next=0x1e4f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1a\x6c",6))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e4f4u);
next=target;
slot=49;break;}
case 0x1e4f4: { next=0x1e4fa;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x02",6))return 0;
uint32_t b=0x2u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=50;break;}
case 0x1e4fa: { next=0x1e4fe;
if(memcmp(g_rom+pc,"\x6a\x00\x09\xd8",4))return 0;
next=((g_cpu.SR&8)==0)?0x1eed4u:next;
slot=51;break;}
case 0x1e4fe: { next=0x1e504;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e504u);
next=target;
slot=52;break;}
case 0x1e504: { next=0x1e508;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x22",4))return 0;
uint32_t b=0x622u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=53;break;}
case 0x1e508: { next=0x1e50c;
if(memcmp(g_rom+pc,"\x67\x00\x09\xca",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=54;break;}
case 0x1e50c: { next=0x1e516;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x80\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e680u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=55;break;}
case 0x1e516: { next=0x1e51a;
if(memcmp(g_rom+pc,"\x60\x00\x09\x7e",4))return 0;
next=(1)?0x1ee96u:next;
slot=56;break;}
case 0x1e52a: { next=0x1e52e;
if(memcmp(g_rom+pc,"\x61\x00\x35\x40",4))return 0;
uint32_t target=0x21a6cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e52eu);
next=target;
slot=57;break;}
case 0x1e52e: { next=0x1e534;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x03",6))return 0;
uint32_t b=0x3u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=58;break;}
case 0x1e534: { next=0x1e538;
if(memcmp(g_rom+pc,"\x6a\x00\x09\x9e",4))return 0;
next=((g_cpu.SR&8)==0)?0x1eed4u:next;
slot=59;break;}
case 0x1e538: { next=0x1e53e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e53eu);
next=target;
slot=60;break;}
case 0x1e53e: { next=0x1e544;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x06\x07",6))return 0;
uint32_t b=0x607u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=61;break;}
case 0x1e544: { next=0x1e548;
if(memcmp(g_rom+pc,"\x67\x00\x09\x8e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=62;break;}
case 0x1e548: { next=0x1e54a;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=63;break;}
case 0x1e54a: { next=0x1e554;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe7\x32\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e732u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=64;break;}
case 0x1e554: { next=0x1e558;
if(memcmp(g_rom+pc,"\x4e\xba\x00\x0c",4))return 0;
uint32_t target=0x1e562u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e558u);
next=target;
slot=65;break;}
case 0x1e998: { next=0x1e99a;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=66;break;}
case 0x1e99a: { next=0x1e99e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1e9aau;
slot=67;break;}
case 0x1e99e: { next=0x1e9a0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=68;break;}
case 0x1e9a0: { next=0x1e9a4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=69;break;}
case 0x1e9a4: { next=0x1e9aa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xeb\x20",6))return 0;
next=0x1eb20u;
slot=70;break;}
case 0x1eb20: { next=0x1eb26;
if(memcmp(g_rom+pc,"\x22\x39\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
g_cpu.D[1]=value;
render_nz(value,4);
slot=71;break;}
case 0x1eb26: { next=0x1eb2a;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x46",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (70)),(uint16_t)(value));
render_nz(value,2);
slot=72;break;}
case 0x1eb2a: { next=0x1eb2c;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=73;break;}
case 0x1eb2c: { next=0x1eb32;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb32u);
next=target;
slot=74;break;}
case 0x1eb32: { next=0x1eb38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x2c\x0c",6))return 0;
uint32_t target=0x22c0cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb38u);
next=target;
slot=75;break;}
case 0x1eb38: { next=0x1eb3a;
if(memcmp(g_rom+pc,"\x24\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[2]=value;
slot=76;break;}
case 0x1eb3a: { next=0x1eb3e;
if(memcmp(g_rom+pc,"\x3b\x4a\x00\x3c",4))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (60)),(uint16_t)(value));
render_nz(value,2);
slot=77;break;}
case 0x1eb3e: { next=0x1eb40;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=78;break;}
case 0x1eb40: { next=0x1eb46;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb46u);
next=target;
slot=79;break;}
case 0x1eb46: { next=0x1eb4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb4cu);
next=target;
slot=80;break;}
case 0x1eb4c: { next=0x1eb50;
if(memcmp(g_rom+pc,"\x65\x00\x00\x98",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1ebe6u:next;
slot=81;break;}
case 0x1eb50: { next=0x1eb56;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb56u);
next=target;
slot=82;break;}
case 0x1eb56: { next=0x1eb5a;
if(memcmp(g_rom+pc,"\x64\x00\x00\x52",4))return 0;
next=((g_cpu.SR&1)==0)?0x1ebaau:next;
slot=83;break;}
case 0x1eb5a: { next=0x1eb5c;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=84;break;}
case 0x1eb5c: { next=0x1eb62;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\xf5\x74",6))return 0;
uint32_t value=0xfff574u & 0xffffffffu;
g_cpu.A[3]=value;
slot=85;break;}
case 0x1eb62: { next=0x1eb68;
if(memcmp(g_rom+pc,"\x24\x7c\x00\xff\xf5\x80",6))return 0;
uint32_t value=0xfff580u & 0xffffffffu;
g_cpu.A[2]=value;
slot=86;break;}
case 0x1eb68: { next=0x1eb6e;
if(memcmp(g_rom+pc,"\x20\x39\x00\xff\xf2\x18",6))return 0;
uint32_t value=m68k_read32(0xfff218u);
g_cpu.D[0]=value;
render_nz(value,4);
slot=87;break;}
case 0x1eb6e: { next=0x1eb70;
if(memcmp(g_rom+pc,"\xb1\xc0",2))return 0;
uint32_t raw=g_cpu.D[0] & 0xffffffffu;
uint32_t b=raw;
uint32_t a=g_cpu.A[0];
render_arith(a,b,a-b,4,0,1);
slot=88;break;}
case 0x1eb70: { next=0x1eb74;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eb78u:next;
slot=89;break;}
case 0x1eb74: { next=0x1eb76;
if(memcmp(g_rom+pc,"\xd5\xc3",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
g_cpu.A[2]+=value;
slot=90;break;}
case 0x1eb76: { next=0x1eb78;
if(memcmp(g_rom+pc,"\xd7\xc3",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
g_cpu.A[3]+=value;
slot=91;break;}
case 0x1eb78: { next=0x1eb7c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (60)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=92;break;}
case 0x1eb7c: { next=0x1eb7e;
if(memcmp(g_rom+pc,"\x59\x40",2))return 0;
uint32_t b=0x4u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=93;break;}
case 0x1eb7e: { next=0x1eb82;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x1eb84u:next;
slot=94;break;}
case 0x1eb82: { next=0x1eb84;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=95;break;}
case 0x1eb84: { next=0x1eb88;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (60)),(uint16_t)(value));
render_nz(value,2);
slot=96;break;}
case 0x1eb88: { next=0x1eb8a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=97;break;}
case 0x1eb8a: { next=0x1eb90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1eb90u);
next=target;
slot=98;break;}
case 0x1eb90: { next=0x1eb92;
if(memcmp(g_rom+pc,"\x30\x13",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=99;break;}
case 0x1eb92: { next=0x1eb96;
if(memcmp(g_rom+pc,"\x66\x00\x00\x16",4))return 0;
next=((g_cpu.SR&4)==0)?0x1ebaau:next;
slot=100;break;}
case 0x1eb96: { next=0x1eb98;
if(memcmp(g_rom+pc,"\x30\x12",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=101;break;}
case 0x1eb98: { next=0x1eb9c;
if(memcmp(g_rom+pc,"\x66\x00\x00\x2e",4))return 0;
next=((g_cpu.SR&4)==0)?0x1ebc8u:next;
slot=102;break;}
case 0x1eb9c: { next=0x1eba0;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x3c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (60)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=103;break;}
case 0x1eba0: { next=0x1eba2;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=104;break;}
case 0x1eba2: { next=0x1eba6;
if(memcmp(g_rom+pc,"\x66\x00\xff\xe0",4))return 0;
next=((g_cpu.SR&4)==0)?0x1eb84u:next;
slot=105;break;}
case 0x1eba6: { next=0x1ebaa;
if(memcmp(g_rom+pc,"\x60\x00\x00\x50",4))return 0;
next=(1)?0x1ebf8u:next;
slot=106;break;}
case 0x1ebaa: { next=0x1ebb0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xec\x08",6))return 0;
uint32_t target=0x1ec08u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ebb0u);
next=target;
slot=107;break;}
case 0x1ebb0: { next=0x1ebb2;
if(memcmp(g_rom+pc,"\x20\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=108;break;}
case 0x1ebb2: { next=0x1ebb6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1ebc2u;
slot=109;break;}
case 0x1ebb6: { next=0x1ebb8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=110;break;}
case 0x1ebb8: { next=0x1ebbc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=111;break;}
case 0x1ebbc: { next=0x1ebc2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1f\x9e",6))return 0;
next=0x21f9eu;
slot=112;break;}
case 0x1ebc8: { next=0x1ebce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xec\x08",6))return 0;
uint32_t target=0x1ec08u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ebceu);
next=target;
slot=113;break;}
case 0x1ebce: { next=0x1ebd0;
if(memcmp(g_rom+pc,"\x20\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=114;break;}
case 0x1ebd0: { next=0x1ebd4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1ebe0u;
slot=115;break;}
case 0x1ebd4: { next=0x1ebd6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=116;break;}
case 0x1ebd6: { next=0x1ebda;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=117;break;}
case 0x1ebda: { next=0x1ebe0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1f\x1c",6))return 0;
next=0x21f1cu;
slot=118;break;}
case 0x1ebe6: { next=0x1ebe8;
if(memcmp(g_rom+pc,"\x59\x4a",2))return 0;
g_cpu.A[2]-=4;
slot=119;break;}
case 0x1ebe8: { next=0x1ebec;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x06",4))return 0;
next=((g_cpu.SR&8)==0)?0x1ebf0u:next;
slot=120;break;}
case 0x1ebec: { next=0x1ebf0;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=121;break;}
case 0x1ebf0: { next=0x1ebf2;
if(memcmp(g_rom+pc,"\x20\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=122;break;}
case 0x1ebf2: { next=0x1ebf8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ebf8u);
next=target;
slot=123;break;}
case 0x1ebf8: { next=0x1ebfa;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=124;break;}
case 0x1ebfa: { next=0x1ebfc;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=125;break;}
case 0x1ebfc: { next=0x1ec02;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=126;break;}
case 0x1ec02: { next=0x1ec04;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=127;break;}
case 0x1ec04: { next=0x1ec08;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=128;break;}
case 0x1ec08: { next=0x1ec0c;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=129;break;}
case 0x1ec0c: { next=0x1ec10;
if(memcmp(g_rom+pc,"\x66\x00\x00\x0e",4))return 0;
next=((g_cpu.SR&4)==0)?0x1ec1cu:next;
slot=130;break;}
case 0x1ec10: { next=0x1ec16;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x8b\x54",6))return 0;
uint32_t value=0x28b54u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=131;break;}
case 0x1ec16: { next=0x1ec1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\xd4",6))return 0;
uint32_t target=0x298d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ec1cu);
next=target;
slot=132;break;}
case 0x1ec1c: { next=0x1ec22;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ec22u);
next=target;
slot=133;break;}
case 0x1ec22: { next=0x1ec28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ec28u);
next=target;
slot=134;break;}
case 0x1ec28: { next=0x1ec2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xd8",6))return 0;
uint32_t target=0x1c2d8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ec2eu);
next=target;
slot=135;break;}
case 0x1ec2e: { next=0x1ec30;
if(memcmp(g_rom+pc,"\x70\xc0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc0;
render_nz(g_cpu.D[0],4);
slot=136;break;}
case 0x1ec30: { next=0x1ec32;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=137;break;}
case 0x1ec32: { next=0x1ec38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ec38u);
next=target;
slot=138;break;}
case 0x1ec38: { next=0x1ec3a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=139;break;}
case 0x1f18c: { next=0x1f192;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f192u);
next=target;
slot=140;break;}
case 0x1f192: { next=0x1f194;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x1f1a4u:next;
slot=141;break;}
case 0x200c0: { next=0x200c8;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\x01\x56",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0156u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=142;break;}
case 0x200c8: { next=0x200cc;
if(memcmp(g_rom+pc,"\x67\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x200e6u:next;
slot=143;break;}
case 0x200cc: { next=0x200d0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x0e",4))return 0;
next=(1)?0x200dcu:next;
slot=144;break;}
case 0x200e6: { next=0x200ec;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=145;break;}
case 0x200ec: { next=0x200f0;
if(memcmp(g_rom+pc,"\x60\x00\xe4\xae",4))return 0;
next=(1)?0x1e59cu:next;
slot=146;break;}
case 0x23948: { next=0x2394a;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=147;break;}
case 0x2394a: { next=0x2394e;
if(memcmp(g_rom+pc,"\x6e\x00\x00\x04",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x23950u:next;
slot=148;break;}
case 0x2394e: { next=0x23950;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=149;break;}
case 0x23950: { next=0x23952;
if(memcmp(g_rom+pc,"\x34\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=150;break;}
case 0x23984: { next=0x2398a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x80\x00",6))return 0;
uint32_t value=0x38000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=151;break;}
case 0x2398a: { next=0x23990;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xfa\x00\x00",6))return 0;
uint32_t value=0xfffa0000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=152;break;}
case 0x23990: { next=0x23996;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=153;break;}
case 0x23996: { next=0x23998;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=154;break;}
case 0x23998: { next=0x2399e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=155;break;}
case 0x2399e: { next=0x239a2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x239aeu;
slot=156;break;}
case 0x239a2: { next=0x239a4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=157;break;}
case 0x239a4: { next=0x239a8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=158;break;}
case 0x239a8: { next=0x239ae;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=159;break;}
case 0x239e4: { next=0x239ee;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x3a\x2e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x23a2eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=160;break;}
case 0x239ee: { next=0x239f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x239f4u);
next=target;
slot=161;break;}
case 0x239f4: { next=0x239fa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xde",6))return 0;
uint32_t target=0x292deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x239fau);
next=target;
slot=162;break;}
case 0x239fa: { next=0x23a00;
if(memcmp(g_rom+pc,"\x11\x7c\x00\xff\x00\x47",6))return 0;
uint32_t value=0xffu & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (71)),(uint8_t)(value));
render_nz(value,1);
slot=163;break;}
case 0x23a00: { next=0x23a08;
if(memcmp(g_rom+pc,"\x0a\xa8\x80\x00\x00\x00\x00\x3a",8))return 0;
uint32_t b=0x80000000u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (58)));
uint32_t value=a^b;
m68k_write32((uint32_t)(g_cpu.A[0] + (58)),(uint32_t)(value));
render_nz(value,4);
slot=164;break;}
case 0x23a08: { next=0x23a0e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\x9f\x3c",6))return 0;
uint32_t value=0xff9f3cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=165;break;}
case 0x23a0e: { next=0x23a14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23a14u);
next=target;
slot=166;break;}
case 0x23a14: { next=0x23a18;
if(memcmp(g_rom+pc,"\x42\x76\x08\x00",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (0)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=167;break;}
case 0x23a18: { next=0x23a1e;
if(memcmp(g_rom+pc,"\x20\x3c\x07\x08\x08\x08",6))return 0;
uint32_t value=0x7080808u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=168;break;}
case 0x23a1e: { next=0x23a24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\xfc",6))return 0;
uint32_t target=0x296fcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23a24u);
next=target;
slot=169;break;}
case 0x23a24: { next=0x23a2a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x96\x1a",6))return 0;
uint32_t target=0x2961au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x23a2au);
next=target;
slot=170;break;}
case 0x23a2a: { next=0x23a2e;
if(memcmp(g_rom+pc,"\x60\x00\x34\x00",4))return 0;
next=(1)?0x26e2cu:next;
slot=171;break;}
case 0x24368: { next=0x2436a;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=172;break;}
case 0x2436a: { next=0x2436c;
if(memcmp(g_rom+pc,"\xe4\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=173;break;}
case 0x2436c: { next=0x2436e;
if(memcmp(g_rom+pc,"\x24\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[2]=value;
slot=174;break;}
case 0x24a7c: { next=0x24a82;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x07",6))return 0;
uint32_t value=0x30007u & 0xffffffffu;
g_cpu.A[1]=value;
slot=175;break;}
case 0x2645c: { next=0x26460;
if(memcmp(g_rom+pc,"\x20\x28\x00\x36",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (54)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=176;break;}
case 0x26460: { next=0x26466;
if(memcmp(g_rom+pc,"\x0c\x80\x80\x09\x00\xbf",6))return 0;
uint32_t b=0x800900bfu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=177;break;}
case 0x26466: { next=0x26468;
if(memcmp(g_rom+pc,"\x66\x0a",2))return 0;
next=((g_cpu.SR&4)==0)?0x26472u:next;
slot=178;break;}
case 0x26468: { next=0x2646c;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x01",4))return 0;
uint32_t value=0x1u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=179;break;}
case 0x2646c: { next=0x26472;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x96",6))return 0;
uint32_t target=0x1bf96u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x26472u);
next=target;
slot=180;break;}
case 0x264aa: { next=0x264b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x4b\x00",6))return 0;
uint32_t target=0x14b00u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x264b0u);
next=target;
slot=181;break;}
case 0x264b0: { next=0x264b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x264b6u);
next=target;
slot=182;break;}
case 0x264b6: { next=0x264ba;
if(memcmp(g_rom+pc,"\x64\x00\x09\x74",4))return 0;
next=((g_cpu.SR&1)==0)?0x26e2cu:next;
slot=183;break;}
case 0x264ba: { next=0x264bc;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=184;break;}
case 0x264bc: { next=0x264c2;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=185;break;}
case 0x264c2: { next=0x264c8;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=186;break;}
case 0x264c8: { next=0x264ca;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=187;break;}
case 0x264ca: { next=0x264d0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x1e",6))return 0;
uint32_t value=0x1eu & 0xffffffffu;
g_cpu.A[1]=value;
slot=188;break;}
case 0x264d0: { next=0x264d4;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x264e0u;
slot=189;break;}
case 0x264d4: { next=0x264d6;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=190;break;}
case 0x264d6: { next=0x264da;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=191;break;}
case 0x264da: { next=0x264e0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=192;break;}
case 0x264e4: { next=0x264ee;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x63\xf8\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x263f8u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=193;break;}
case 0x264ee: { next=0x264f4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x264f4u);
next=target;
slot=194;break;}
case 0x264f4: { next=0x264fa;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x64\xaa",6))return 0;
next=0x264aau;
slot=195;break;}
case 0x26ba4: { next=0x26ba6;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=196;break;}
case 0x26ba6: { next=0x26ba8;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=197;break;}
case 0x26ba8: { next=0x26bae;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=198;break;}
case 0x26bae: { next=0x26bb0;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=199;break;}
case 0x26bb0: { next=0x26bb4;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=200;break;}
case 0x26e46: { next=0x26e4c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x5d\xbc",6))return 0;
next=0x15dbcu;
slot=201;break;}
case 0x28ca4: { next=0x28ca6;
if(memcmp(g_rom+pc,"\x3a\x06",2))return 0;
uint32_t value=g_cpu.D[6] & 0xffffu;
g_cpu.D[5]=(g_cpu.D[5]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=202;break;}
case 0x2b772: { next=0x2b77c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xb8\x10\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2b810u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=203;break;}
case 0x2b77c: { next=0x2b780;
if(memcmp(g_rom+pc,"\x61\x00\x21\x86",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2b780u);
next=target;
slot=204;break;}
case 0x2bb0e: { next=0x2bb14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x8c",6))return 0;
uint32_t target=0x1f18cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bb14u);
next=target;
slot=205;break;}
case 0x2bb14: { next=0x2bb16;
if(memcmp(g_rom+pc,"\x60\x0e",2))return 0;
next=(1)?0x2bb24u:next;
slot=206;break;}
case 0x2bd94: { next=0x2bd96;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=207;break;}
case 0x2bd96: { next=0x2bd9c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bd9cu);
next=target;
slot=208;break;}
case 0x2bd9c: { next=0x2bda2;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[2]=value;
slot=209;break;}
case 0x2bda2: { next=0x2bda6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2bdb2u;
slot=210;break;}
case 0x2bda6: { next=0x2bda8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=211;break;}
case 0x2bda8: { next=0x2bdac;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=212;break;}
case 0x2bdac: { next=0x2bdb2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xbe\x24",6))return 0;
next=0x2be24u;
slot=213;break;}
case 0x2bed8: { next=0x2bede;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x03\x00\x92",6))return 0;
uint32_t value=0x30092u & 0xffffffffu;
g_cpu.A[3]=value;
slot=214;break;}
case 0x2c13c: { next=0x2c13e;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=215;break;}
case 0x2c13e: { next=0x2c144;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x0e",6))return 0;
uint32_t target=0x2bb0eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c144u);
next=target;
slot=216;break;}
case 0x2c144: { next=0x2c146;
if(memcmp(g_rom+pc,"\x72\x16",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[1],4);
slot=217;break;}
case 0x2c146: { next=0x2c14a;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=218;break;}
case 0x2c14a: { next=0x2c14c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=219;break;}
case 0x2c14c: { next=0x2c150;
if(memcmp(g_rom+pc,"\x61\x00\x19\x3a",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c150u);
next=target;
slot=220;break;}
case 0x2c150: { next=0x2c152;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=221;break;}
case 0x2c152: { next=0x2c158;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2c158u);
next=target;
slot=222;break;}
case 0x2c158: { next=0x2c15a;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=223;break;}
case 0x2c15a: { next=0x2c15e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2c16au;
slot=224;break;}
case 0x2c15e: { next=0x2c160;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=225;break;}
case 0x2c160: { next=0x2c164;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=226;break;}
case 0x2c164: { next=0x2c16a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=227;break;}
case 0x2d512: { next=0x2d514;
if(memcmp(g_rom+pc,"\x70\xf0",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf0;
render_nz(g_cpu.D[0],4);
slot=228;break;}
case 0x2d514: { next=0x2d516;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=229;break;}
case 0x2d516: { next=0x2d518;
if(memcmp(g_rom+pc,"\x60\x3c",2))return 0;
next=(1)?0x2d554u:next;
slot=230;break;}
case 0x2d9d4: { next=0x2d9d8;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x07",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=231;break;}
case 0x2d9d8: { next=0x2d9dc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x04",4))return 0;
next=(1)?0x2d9deu:next;
slot=232;break;}
case 0x2dc58: { next=0x2dc5c;
if(memcmp(g_rom+pc,"\x32\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=233;break;}
case 0x2dc5c: { next=0x2dc60;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=234;break;}
case 0x2dc60: { next=0x2dc62;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=235;break;}
case 0x2dc62: { next=0x2dc66;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xb8",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2dc1cu:next;
slot=236;break;}
case 0x2dc66: { next=0x2dc6a;
if(memcmp(g_rom+pc,"\x60\x00\x01\x30",4))return 0;
next=(1)?0x2dd98u:next;
slot=237;break;}
case 0x2e878: { next=0x2e87e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e87eu);
next=target;
slot=238;break;}
case 0x2e87e: { next=0x2e884;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e884u);
next=target;
slot=239;break;}
case 0x2e884: { next=0x2e888;
if(memcmp(g_rom+pc,"\x60\x00\x1e\xe6",4))return 0;
next=(1)?0x3076cu:next;
slot=240;break;}
case 0x2e89e: { next=0x2e8a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\xfc",6))return 0;
uint32_t target=0x28afcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e8a4u);
next=target;
slot=241;break;}
case 0x2e992: { next=0x2e998;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x1e\x00\x3e",6))return 0;
uint32_t value=0x61eu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=242;break;}
case 0x2e998: { next=0x2e99e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e99eu);
next=target;
slot=243;break;}
case 0x2e99e: { next=0x2e9a0;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=244;break;}
case 0x2e9a0: { next=0x2e9a2;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=245;break;}
case 0x2e9a2: { next=0x2e9a8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e9a8u);
next=target;
slot=246;break;}
case 0x2e9a8: { next=0x2e9aa;
if(memcmp(g_rom+pc,"\x60\x2c",2))return 0;
next=(1)?0x2e9d6u:next;
slot=247;break;}
case 0x2e9aa: { next=0x2e9b0;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x1e\x00\x3e",6))return 0;
uint32_t value=0x61eu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=248;break;}
case 0x2e9b0: { next=0x2e9b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e9b6u);
next=target;
slot=249;break;}
case 0x2e9b6: { next=0x2e9ba;
if(memcmp(g_rom+pc,"\x30\x28\x00\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (30)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=250;break;}
case 0x2e9ba: { next=0x2e9be;
if(memcmp(g_rom+pc,"\x02\x40\xff\xf7",4))return 0;
uint32_t b=0xfff7u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=251;break;}
case 0x2e9be: { next=0x2e9c2;
if(memcmp(g_rom+pc,"\x31\x40\x00\x1e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (30)),(uint16_t)(value));
render_nz(value,2);
slot=252;break;}
case 0x2e9c2: { next=0x2e9c4;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=253;break;}
case 0x2e9c4: { next=0x2e9c8;
if(memcmp(g_rom+pc,"\x4a\xa8\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
render_nz(value,4);
slot=254;break;}
case 0x2e9c8: { next=0x2e9cc;
if(memcmp(g_rom+pc,"\x6b\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)!=0)?0x2e9ceu:next;
slot=255;break;}
case 0x2e9cc: { next=0x2e9ce;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=256;break;}
case 0x2e9ce: { next=0x2e9d0;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=257;break;}
case 0x2e9d0: { next=0x2e9d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e9d6u);
next=target;
slot=258;break;}
case 0x2e9d6: { next=0x2e9dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e9dcu);
next=target;
slot=259;break;}
case 0x2e9dc: { next=0x2e9e0;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1a",4))return 0;
uint32_t value=0x1au & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=260;break;}
case 0x2e9e0: { next=0x2e9e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2e9e6u);
next=target;
slot=261;break;}
case 0x2e9e6: { next=0x2e9e8;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=262;break;}
case 0x2e9e8: { next=0x2e9ee;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x00\x00",6))return 0;
uint32_t value=0x10000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=263;break;}
case 0x2e9ee: { next=0x2e9f4;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=264;break;}
case 0x2e9f4: { next=0x2e9fa;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x60\x00",6))return 0;
uint32_t value=0x6000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=265;break;}
case 0x2e9fa: { next=0x2e9fc;
if(memcmp(g_rom+pc,"\x76\x02",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[3],4);
slot=266;break;}
case 0x2e9fc: { next=0x2ea00;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ea0cu;
slot=267;break;}
case 0x2ea00: { next=0x2ea02;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=268;break;}
case 0x2ea02: { next=0x2ea06;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=269;break;}
case 0x2ea06: { next=0x2ea0c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=270;break;}
case 0x2eaa0: { next=0x2eaa4;
if(memcmp(g_rom+pc,"\x22\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=271;break;}
case 0x2eaa4: { next=0x2eaa8;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=272;break;}
case 0x2eaa8: { next=0x2eaaa;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=273;break;}
case 0x2eaaa: { next=0x2eaae;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=274;break;}
case 0x2eaae: { next=0x2eab2;
if(memcmp(g_rom+pc,"\x2d\x80\x18\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[1] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=275;break;}
case 0x2eee8: { next=0x2eeea;
if(memcmp(g_rom+pc,"\x76\x01",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[3],4);
slot=276;break;}
case 0x2eef6: { next=0x2eef8;
if(memcmp(g_rom+pc,"\x76\x01",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[3],4);
slot=277;break;}
case 0x2ef12: { next=0x2ef18;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=278;break;}
case 0x2ef5c: { next=0x2ef5e;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=279;break;}
case 0x2ef5e: { next=0x2ef60;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=280;break;}
case 0x2ef60: { next=0x2ef66;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\xa0\x00",6))return 0;
uint32_t value=0xa000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=281;break;}
case 0x2ef66: { next=0x2ef6c;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=282;break;}
case 0x2ef6c: { next=0x2ef6e;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=283;break;}
case 0x2ef6e: { next=0x2ef72;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ef7eu;
slot=284;break;}
case 0x2ef72: { next=0x2ef74;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=285;break;}
case 0x2ef74: { next=0x2ef78;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=286;break;}
case 0x2ef78: { next=0x2ef7e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0e",6))return 0;
next=0x1ed0eu;
slot=287;break;}
case 0x2efc2: { next=0x2efc8;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x06\x12",6))return 0;
uint32_t value=0x612u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=288;break;}
case 0x2efc8: { next=0x2efcc;
if(memcmp(g_rom+pc,"\x3b\x41\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=289;break;}
case 0x2efcc: { next=0x2efd0;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2efdcu;
slot=290;break;}
case 0x2efd0: { next=0x2efd2;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=291;break;}
case 0x2efd2: { next=0x2efd6;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=292;break;}
case 0x2efd6: { next=0x2efdc;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xef\xfc",6))return 0;
next=0x2effcu;
slot=293;break;}
case 0x2fb1e: { next=0x2fb20;
if(memcmp(g_rom+pc,"\x44\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=294;break;}
case 0x30358: { next=0x3035e;
if(memcmp(g_rom+pc,"\x2b\x68\x00\x08\x00\x46",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
m68k_write32((uint32_t)(g_cpu.A[5] + (70)),(uint32_t)(value));
render_nz(value,4);
slot=295;break;}
case 0x3035e: { next=0x30362;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x10",4))return 0;
uint32_t value=0x10u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=296;break;}
case 0x30362: { next=0x30364;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=297;break;}
case 0x30364: { next=0x3036a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3036au);
next=target;
slot=298;break;}
case 0x3036a: { next=0x3036e;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=299;break;}
case 0x3036e: { next=0x30370;
if(memcmp(g_rom+pc,"\x2c\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=300;break;}
case 0x30370: { next=0x30374;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x46",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (70)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=301;break;}
case 0x30374: { next=0x30376;
if(memcmp(g_rom+pc,"\x7e\x1f",2))return 0;
g_cpu.D[7]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[7],4);
slot=302;break;}
case 0x30376: { next=0x30378;
if(memcmp(g_rom+pc,"\xee\xa6",2))return 0;
uint32_t count=g_cpu.D[7]&63u;
uint32_t value=g_cpu.D[6],carry=0;
for(unsigned step=0;step<count;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[6]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~1u)|(carry?1u:0u);
if(count)g_cpu.SR=(g_cpu.SR&~16u)|(carry?16u:0u);
slot=303;break;}
case 0x30378: { next=0x3037a;
if(memcmp(g_rom+pc,"\xee\xa5",2))return 0;
uint32_t count=g_cpu.D[7]&63u;
uint32_t value=g_cpu.D[5],carry=0;
for(unsigned step=0;step<count;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[5]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~1u)|(carry?1u:0u);
if(count)g_cpu.SR=(g_cpu.SR&~16u)|(carry?16u:0u);
slot=304;break;}
case 0x3037a: { next=0x3037c;
if(memcmp(g_rom+pc,"\xbc\x85",2))return 0;
uint32_t b=g_cpu.D[5] & 0xffffffffu;
uint32_t a=g_cpu.D[6] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=305;break;}
case 0x3037c: { next=0x3037e;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x30380u:next;
slot=306;break;}
case 0x3037e: { next=0x30380;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=307;break;}
case 0x30380: { next=0x30382;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=308;break;}
case 0x30382: { next=0x30384;
if(memcmp(g_rom+pc,"\xea\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<5;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=309;break;}
case 0x30384: { next=0x30386;
if(memcmp(g_rom+pc,"\x90\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=310;break;}
case 0x30386: { next=0x3038c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3038cu);
next=target;
slot=311;break;}
case 0x3038c: { next=0x3038e;
if(memcmp(g_rom+pc,"\x2e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=312;break;}
case 0x3038e: { next=0x30394;
if(memcmp(g_rom+pc,"\x0c\x87\x00\x00\x00\x05",6))return 0;
uint32_t b=0x5u & 0xffffffffu;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=313;break;}
case 0x30394: { next=0x30396;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x303a0u:next;
slot=314;break;}
case 0x30396: { next=0x30398;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=315;break;}
case 0x30398: { next=0x3039e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3039eu);
next=target;
slot=316;break;}
case 0x3039e: { next=0x303a0;
if(memcmp(g_rom+pc,"\x65\x0a",2))return 0;
next=((g_cpu.SR&1)!=0)?0x303aau:next;
slot=317;break;}
case 0x303a0: { next=0x303a2;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=318;break;}
case 0x303a2: { next=0x303a4;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=319;break;}
case 0x303a4: { next=0x303a8;
if(memcmp(g_rom+pc,"\x66\x00\xff\xbc",4))return 0;
next=((g_cpu.SR&4)==0)?0x30362u:next;
slot=320;break;}
case 0x303a8: { next=0x303aa;
if(memcmp(g_rom+pc,"\x60\x38",2))return 0;
next=(1)?0x303e2u:next;
slot=321;break;}
case 0x30402: { next=0x30408;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30408u);
next=target;
slot=322;break;}
case 0x30408: { next=0x3040a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=323;break;}
case 0x3040a: { next=0x30410;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30410u);
next=target;
slot=324;break;}
case 0x30410: { next=0x30416;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x03\x03\xe2",6))return 0;
next=0x303e2u;
slot=325;break;}
case 0x3372c: { next=0x3372e;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=326;break;}
case 0x33774: { next=0x33778;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x15",4))return 0;
uint32_t value=0x15u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=327;break;}
case 0x33778: { next=0x3377e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3377eu);
next=target;
slot=328;break;}
case 0x3377e: { next=0x33780;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=329;break;}
case 0x369ca: { next=0x369cc;
if(memcmp(g_rom+pc,"\x70\x09",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[0],4);
slot=330;break;}
case 0x3a264: { next=0x3a266;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=331;break;}
case 0x563c2: { next=0x563c6;
if(memcmp(g_rom+pc,"\x60\x00\x03\x72",4))return 0;
next=(1)?0x56736u:next;
slot=332;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_cfg56_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_cfg56_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("cfg56_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
