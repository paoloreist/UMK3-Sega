/* AUTO-GENERATED static C. See generate_actions66.py and ACTION66_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions66_instructions;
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

static const unsigned pcs[]={0x1cf6e,0x1cf78,0x1cf98,0x1cfa2,0x1d036,0x1d03a,0x1d044,0x1d068,0x1d06a,0x1d070,0x1d074,0x1d076,0x1d080,0x1d084,0x1d08a,0x1d090,0x1d094,0x1d096,0x1d0a0,0x1d0a4,0x1d0ae,0x1d0b2,0x1d0b4,0x1d0ba,0x1d0be,0x1d0c8,0x1d0cc,0x1d0d2,0x1d0d6,0x1d0e0,0x1d0e4,0x1d0ea,0x1d0f0,0x1d0f4,0x1d0f8,0x1d102,0x1d106,0x1d108,0x1d10e,0x1d112,0x1d114,0x1d11a,0x1d120,0x1d126,0x1d128,0x1d12e,0x1d132,0x1d13c,0x1d140,0x1d146,0x1d14c,0x1d150,0x1d152,0x1d158,0x1d15c,0x1d166,0x1d16a,0x1d174,0x1d178,0x1d17a,0x1d180,0x1d184,0x1d186,0x1d18c,0x1d190,0x1d19a,0x1d19e,0x1d1a0,0x1d1a6,0x1d1aa,0x1d1ac,0x1d1b2,0x1d1b6,0x1d1c0,0x1d1c4,0x1d1ce,0x1d1d2,0x1d1d8,0x1d1de,0x1d1e2,0x1d1e4,0x1d1ea,0x1d1ee,0x1d1f8,0x1d1fc,0x1d202,0x1d208,0x1d20c,0x1d210,0x1d216,0x1d21a,0x1d224,0x1d2ec,0x1d2f6,0x1d2fa,0x1d304,0x1d308,0x1d312,0x1d316,0x1d320,0x1d324,0x1d32e,0x1d332,0x1d33c,0x1d35c,0x1d366,0x1d44e,0x1d452,0x1d454,0x1d45e,0x1d4fc,0x1d506,0x1d59a,0x1d5a0,0x1d5a6,0x1d5a8,0x1d5ae,0x1d5b4,0x1d5b6,0x1d5bc,0x1d5c2,0x1d5c4,0x1d5c8,0x1d5ce,0x1d5d0,0x1d5d4,0x1d5d6,0x1d5dc,0x1d5de,0x1d5e4,0x1d5ea,0x1d5ec,0x1d5f6,0x1d5fa,0x1d604,0x1d6da,0x1d6dc,0x1d6e0,0x1d6ea,0x1d78a,0x1d794,0x1d828,0x1d832,0x1ddb8,0x1ddbe,0x1ddc4,0x1ddc6,0x1ddcc,0x1ddd2,0x1ddd4,0x1ddda,0x1dde0,0x1dde2,0x1dde6,0x1ddec,0x1ddee,0x1ddf2,0x1ddf4,0x1ddfa,0x1ddfc,0x1de02,0x1de08,0x1de0a,0x1de14,0x1de18,0x1de1c,0x1de26,0x1ded8,0x1dede,0x1dee2,0x1dee8,0x1deee,0x1def2,0x1def8,0x1defe,0x1df02,0x1df08,0x1df0e,0x1df12,0x1df16,0x1df1c,0x1df1e,0x1df20,0x1df22,0x1df26,0x1df2a,0x1df30,0x1df36,0x1df3a,0x1df44,0x1dfc0,0x1dfca,0x1e032,0x1e03c,0x1e040,0x1e04a,0x1e08e,0x1e092,0x1e09c,0x1e146,0x1e148,0x1e1d8,0x1e1e2,0x1e248,0x1e252,0x1e2b2,0x1e2b4,0x1e2ba,0x1e2be,0x1e2c0,0x1e2ca,0x1e2ce,0x1e2d0,0x1e2d6,0x1e2da,0x1e2de,0x1e2e4,0x1e2e8,0x1e2ee,0x1e2f2,0x1e2f6,0x1e2fa,0x1e2fc,0x1e300,0x1e304,0x1e308,0x1e30a,0x1e30c,0x1e30e,0x1e314,0x1e318,0x1e322,0x1e698,0x1e69a,0x1e6ac,0x1e6ae,0x1e77a,0x1e77c,0x1f030,0x1f036,0x1f076,0x1f078,0x1f0c2,0x1f0c8,0x203d8,0x203de,0x203e2,0x203e8,0x203ec,0x203f0,0x203f6,0x203fa,0x20400,0x20404,0x20408,0x2040e,0x20412,0x20416,0x2041c,0x20420,0x20424,0x21ab4,0x21ab6,0x21abc,0x21b08,0x21b0e,0x21b14,0x21b18,0x21b46,0x21b4c,0x21b50,0x21b52,0x21b58,0x21b5c,0x21b5e,0x21b64,0x21b68,0x21b6e,0x21b74,0x21b88,0x21b8a,0x21b8c,0x21b98,0x21b9e,0x21ba4,0x21ba8,0x21bac,0x21bae,0x21bb4,0x21bea,0x21bf0,0x21bf6,0x21bfc,0x21c00,0x21c8a,0x21c90,0x21c96,0x21e8a,0x21e90,0x21e96,0x21e98,0x30784,0x3078a,0x66b02,0x66b06,0x66b08,0x66b0c,0x66b10,0x66b16,0x6700e,0x67012,0x67018,0x6701c,0x67022,0x67026,0x6702c,0x67030,0x67036,0x6703a,0x6703c,0x67040,0x67042,0x6704a,0x6704c,0x6704e,0x67054,0x67058,0x6705a,0x67062,0x67064,0x67066,0x67068,0x6706e,0x67074,0x67076,0x6707a,0x67080,0x67084,0x67086,0x6708c,0x67092,0x67096,0x6709c,0x670a0,0x670a4,0x670aa,0x670ae,0x670b0,0x670b6,0x670b8,0x670bc,0x670be,0x670c0,0x670c2,0x670c4,0x670c6,0x670c8,0x670cc,0x670d2,0x670d4,0x670d6,0x670d8,0x670da,0x670dc,0x670e0,0x670e2,0x670e4,0x670e6,0x670ea,0x670ee,0x670f2,0x670f4,0x670f6,0x670f8,0x670fa,0x670fc,0x67100,0x67104,0x67106,0x67108,0x6710c,0x67110,0x67112,0x67114,0x67116,0x67118,0x6711e,0x67120,0x6712e,0x67134,0x67138,0x6713c,0x67140,0x67144,0x67148,0x6714e,0x67150,0x67152,0x67158,0x6715e,0x67162,0x67166,0x6716a,0x6716c,0x6716e,0x67170,0x67172,0x67176,0x67178,0x6717a,0x6717c,0x6717e,0x67182,0x67186,0x67188,0x6718e,0x67190,0x67192,0x67198,0x6719c,0x6719e,0x671a0,0x671a4,0x671a6,0x671aa,0x671ac,0x671b0,0x671b6,0x671b8,0x671ba,0x671bc,0x671c0,0x671c4,0x671c6,0x671c8,0x671ca,0x671cc,0x671ce,0x671d0,0x671d4,0x671da,0x671de,0x671e2,0x671e6};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions66_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1d036:return 2;case 0x1d070:return 2;case 0x1d090:return 2;case 0x1d0b4:return 2;case 0x1d0f0:return 2;case 0x1d10e:return 2;case 0x1d11a:return 2;case 0x1d128:return 2;case 0x1d14c:return 2;case 0x1d152:return 2;case 0x1d180:return 2;case 0x1d186:return 2;case 0x1d1a6:return 2;case 0x1d1ac:return 2;case 0x1d1de:return 2;case 0x1d1e4:return 2;case 0x1d208:return 2;case 0x1d210:return 2;case 0x1d44e:return 2;case 0x1d59a:return 2;case 0x1d5a8:return 2;case 0x1d5b6:return 2;case 0x1d5d6:return 2;case 0x1d5de:return 2;case 0x1d6da:return 2;case 0x1ddb8:return 2;case 0x1ddc6:return 2;case 0x1ddd4:return 2;case 0x1ddf4:return 2;case 0x1ddfc:return 2;case 0x1ded8:return 2;case 0x1dee2:return 2;case 0x1def2:return 2;case 0x1df02:return 2;case 0x1df2a:return 2;case 0x1e08e:return 2;case 0x1e146:return 2;case 0x1e2ba:return 2;case 0x1e2d6:return 2;case 0x1e2de:return 2;case 0x1e2e8:return 2;case 0x203d8:return 2;case 0x203e2:return 2;case 0x203f0:return 2;case 0x203fa:return 2;case 0x20408:return 2;case 0x20416:return 2;case 0x21b0e:return 2;case 0x21b46:return 2;case 0x21b9e:return 2;case 0x21bf0:return 2;case 0x21e8a:return 2;case 0x66b16:return 3;case 0x6707a:return 2;case 0x67096:return 2;case 0x670a4:return 2;case 0x670ae:return 3;case 0x670c2:return 2;case 0x670c4:return 3;case 0x6711e:return 3;case 0x67120:return 3;case 0x67158:return 2;case 0x6716a:return 2;case 0x6716c:return 3;case 0x6716e:return 2;case 0x67170:return 3;case 0x67176:return 2;case 0x67178:return 3;case 0x67190:return 2;case 0x671e6:return 3;default:return 0;}}
int umk3_native_actions66_step(unsigned pc){if(pc<0x1cf6e||pc>0x671e6)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1cf6e: { next=0x1cf78;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xd9\xda\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1d9dau & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=0;break;}
case 0x1cf78: { next=0x1cf7c;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x2a",4))return 0;
next=(1)?0x219a4u:next;
slot=1;break;}
case 0x1cf98: { next=0x1cfa2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf7\x24\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f724u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=2;break;}
case 0x1cfa2: { next=0x1cfa6;
if(memcmp(g_rom+pc,"\x60\x00\x4a\x00",4))return 0;
next=(1)?0x219a4u:next;
slot=3;break;}
case 0x1d036: { next=0x1d03a;
if(memcmp(g_rom+pc,"\x61\x00\x11\x24",4))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d03au);
next=target;
slot=4;break;}
case 0x1d03a: { next=0x1d044;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf9\x20\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f920u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=5;break;}
case 0x1d044: { next=0x1d048;
if(memcmp(g_rom+pc,"\x60\x00\x49\x5e",4))return 0;
next=(1)?0x219a4u:next;
slot=6;break;}
case 0x1d068: { next=0x1d06a;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=7;break;}
case 0x1d06a: { next=0x1d070;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf4\x2c",6))return 0;
uint32_t value=0x1f42cu & 0xffffffffu;
g_cpu.A[3]=value;
slot=8;break;}
case 0x1d070: { next=0x1d074;
if(memcmp(g_rom+pc,"\x61\x00\x1e\x8c",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d074u);
next=target;
slot=9;break;}
case 0x1d074: { next=0x1d076;
if(memcmp(g_rom+pc,"\x64\x2e",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d0a4u:next;
slot=10;break;}
case 0x1d076: { next=0x1d080;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x96\xa4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x196a4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=11;break;}
case 0x1d080: { next=0x1d084;
if(memcmp(g_rom+pc,"\x60\x00\x1e\x00",4))return 0;
next=(1)?0x1ee82u:next;
slot=12;break;}
case 0x1d084: { next=0x1d08a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=13;break;}
case 0x1d08a: { next=0x1d090;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\x5a",6))return 0;
uint32_t value=0x1f35au & 0xffffffffu;
g_cpu.A[3]=value;
slot=14;break;}
case 0x1d090: { next=0x1d094;
if(memcmp(g_rom+pc,"\x61\x00\x1e\x6c",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d094u);
next=target;
slot=15;break;}
case 0x1d094: { next=0x1d096;
if(memcmp(g_rom+pc,"\x64\x0e",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d0a4u:next;
slot=16;break;}
case 0x1d096: { next=0x1d0a0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x8c\xa4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x18ca4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=17;break;}
case 0x1d0a0: { next=0x1d0a4;
if(memcmp(g_rom+pc,"\x60\x00\x1d\xe0",4))return 0;
next=(1)?0x1ee82u:next;
slot=18;break;}
case 0x1d0a4: { next=0x1d0ae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x98\x9c\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1989cu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=19;break;}
case 0x1d0ae: { next=0x1d0b2;
if(memcmp(g_rom+pc,"\x60\x00\x1d\xd2",4))return 0;
next=(1)?0x1ee82u:next;
slot=20;break;}
case 0x1d0b2: { next=0x1d0b4;
if(memcmp(g_rom+pc,"\x60\x18",2))return 0;
next=(1)?0x1d0ccu:next;
slot=21;break;}
case 0x1d0b4: { next=0x1d0ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb9\x76",6))return 0;
uint32_t target=0x1b976u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d0bau);
next=target;
slot=22;break;}
case 0x1d0ba: { next=0x1d0be;
if(memcmp(g_rom+pc,"\x64\x00\x00\x10",4))return 0;
next=((g_cpu.SR&1)==0)?0x1d0ccu:next;
slot=23;break;}
case 0x1d0be: { next=0x1d0c8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x93\x60\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x19360u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=24;break;}
case 0x1d0c8: { next=0x1d0cc;
if(memcmp(g_rom+pc,"\x60\x00\x1d\xb8",4))return 0;
next=(1)?0x1ee82u:next;
slot=25;break;}
case 0x1d0cc: { next=0x1d0d2;
if(memcmp(g_rom+pc,"\x0c\x76\x01\x03\x58\x3e",6))return 0;
uint32_t b=0x103u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (62)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=26;break;}
case 0x1d0d2: { next=0x1d0d6;
if(memcmp(g_rom+pc,"\x67\x00\x1e\x00",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=27;break;}
case 0x1d0d6: { next=0x1d0e0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x95\xe6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x195e6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=28;break;}
case 0x1d0e0: { next=0x1d0e4;
if(memcmp(g_rom+pc,"\x60\x00\x1d\xa0",4))return 0;
next=(1)?0x1ee82u:next;
slot=29;break;}
case 0x1d0e4: { next=0x1d0ea;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x50\x70",6))return 0;
uint32_t value=0x5070u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=30;break;}
case 0x1d0ea: { next=0x1d0f0;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf5\xfa",6))return 0;
uint32_t value=0x1f5fau & 0xffffffffu;
g_cpu.A[3]=value;
slot=31;break;}
case 0x1d0f0: { next=0x1d0f4;
if(memcmp(g_rom+pc,"\x61\x00\x1e\x0c",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d0f4u);
next=target;
slot=32;break;}
case 0x1d0f4: { next=0x1d0f8;
if(memcmp(g_rom+pc,"\x64\x00\x1d\xde",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=33;break;}
case 0x1d0f8: { next=0x1d102;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x8d\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x18d08u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=34;break;}
case 0x1d102: { next=0x1d106;
if(memcmp(g_rom+pc,"\x60\x00\x1d\x7e",4))return 0;
next=(1)?0x1ee82u:next;
slot=35;break;}
case 0x1d106: { next=0x1d108;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=36;break;}
case 0x1d108: { next=0x1d10e;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf6\x62",6))return 0;
uint32_t value=0x1f662u & 0xffffffffu;
g_cpu.A[3]=value;
slot=37;break;}
case 0x1d10e: { next=0x1d112;
if(memcmp(g_rom+pc,"\x61\x00\x1d\xee",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d112u);
next=target;
slot=38;break;}
case 0x1d112: { next=0x1d114;
if(memcmp(g_rom+pc,"\x64\x56",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d16au:next;
slot=39;break;}
case 0x1d114: { next=0x1d11a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x20",6))return 0;
uint32_t value=0xfff620u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=40;break;}
case 0x1d11a: { next=0x1d120;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d120u);
next=target;
slot=41;break;}
case 0x1d120: { next=0x1d126;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x3c",6))return 0;
uint32_t b=0x3cu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=42;break;}
case 0x1d126: { next=0x1d128;
if(memcmp(g_rom+pc,"\x65\x42",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d16au:next;
slot=43;break;}
case 0x1d128: { next=0x1d12e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d12eu);
next=target;
slot=44;break;}
case 0x1d12e: { next=0x1d132;
if(memcmp(g_rom+pc,"\x65\x00\x00\x3a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d16au:next;
slot=45;break;}
case 0x1d132: { next=0x1d13c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x92\xc2\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x192c2u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=46;break;}
case 0x1d13c: { next=0x1d140;
if(memcmp(g_rom+pc,"\x60\x00\x1d\x44",4))return 0;
next=(1)?0x1ee82u:next;
slot=47;break;}
case 0x1d140: { next=0x1d146;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x10\x00",6))return 0;
uint32_t value=0x1000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=48;break;}
case 0x1d146: { next=0x1d14c;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf6\x62",6))return 0;
uint32_t value=0x1f662u & 0xffffffffu;
g_cpu.A[3]=value;
slot=49;break;}
case 0x1d14c: { next=0x1d150;
if(memcmp(g_rom+pc,"\x61\x00\x1d\xb0",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d150u);
next=target;
slot=50;break;}
case 0x1d150: { next=0x1d152;
if(memcmp(g_rom+pc,"\x64\x18",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d16au:next;
slot=51;break;}
case 0x1d152: { next=0x1d158;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d158u);
next=target;
slot=52;break;}
case 0x1d158: { next=0x1d15c;
if(memcmp(g_rom+pc,"\x65\x00\x00\x10",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d16au:next;
slot=53;break;}
case 0x1d15c: { next=0x1d166;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x8f\x12\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x18f12u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=54;break;}
case 0x1d166: { next=0x1d16a;
if(memcmp(g_rom+pc,"\x60\x00\x1d\x1a",4))return 0;
next=(1)?0x1ee82u:next;
slot=55;break;}
case 0x1d16a: { next=0x1d174;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x8f\xf0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x18ff0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=56;break;}
case 0x1d174: { next=0x1d178;
if(memcmp(g_rom+pc,"\x60\x00\x1d\x0c",4))return 0;
next=(1)?0x1ee82u:next;
slot=57;break;}
case 0x1d178: { next=0x1d17a;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=58;break;}
case 0x1d17a: { next=0x1d180;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf6\x2e",6))return 0;
uint32_t value=0x1f62eu & 0xffffffffu;
g_cpu.A[3]=value;
slot=59;break;}
case 0x1d180: { next=0x1d184;
if(memcmp(g_rom+pc,"\x61\x00\x1d\x7c",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d184u);
next=target;
slot=60;break;}
case 0x1d184: { next=0x1d186;
if(memcmp(g_rom+pc,"\x64\x18",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d19eu:next;
slot=61;break;}
case 0x1d186: { next=0x1d18c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d18cu);
next=target;
slot=62;break;}
case 0x1d18c: { next=0x1d190;
if(memcmp(g_rom+pc,"\x65\x00\x00\x10",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d19eu:next;
slot=63;break;}
case 0x1d190: { next=0x1d19a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x8f\x8e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x18f8eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=64;break;}
case 0x1d19a: { next=0x1d19e;
if(memcmp(g_rom+pc,"\x60\x00\x1c\xe6",4))return 0;
next=(1)?0x1ee82u:next;
slot=65;break;}
case 0x1d19e: { next=0x1d1a0;
if(memcmp(g_rom+pc,"\x70\x40",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x40;
render_nz(g_cpu.D[0],4);
slot=66;break;}
case 0x1d1a0: { next=0x1d1a6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf6\x14",6))return 0;
uint32_t value=0x1f614u & 0xffffffffu;
g_cpu.A[3]=value;
slot=67;break;}
case 0x1d1a6: { next=0x1d1aa;
if(memcmp(g_rom+pc,"\x61\x00\x1d\x56",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d1aau);
next=target;
slot=68;break;}
case 0x1d1aa: { next=0x1d1ac;
if(memcmp(g_rom+pc,"\x64\x18",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d1c4u:next;
slot=69;break;}
case 0x1d1ac: { next=0x1d1b2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d1b2u);
next=target;
slot=70;break;}
case 0x1d1b2: { next=0x1d1b6;
if(memcmp(g_rom+pc,"\x65\x00\x00\x10",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d1c4u:next;
slot=71;break;}
case 0x1d1b6: { next=0x1d1c0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x90\x74\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x19074u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=72;break;}
case 0x1d1c0: { next=0x1d1c4;
if(memcmp(g_rom+pc,"\x60\x00\x1c\xc0",4))return 0;
next=(1)?0x1ee82u:next;
slot=73;break;}
case 0x1d1c4: { next=0x1d1ce;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x90\x34\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x19034u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=74;break;}
case 0x1d1ce: { next=0x1d1d2;
if(memcmp(g_rom+pc,"\x60\x00\x1c\xb2",4))return 0;
next=(1)?0x1ee82u:next;
slot=75;break;}
case 0x1d1d2: { next=0x1d1d8;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=76;break;}
case 0x1d1d8: { next=0x1d1de;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf6\x48",6))return 0;
uint32_t value=0x1f648u & 0xffffffffu;
g_cpu.A[3]=value;
slot=77;break;}
case 0x1d1de: { next=0x1d1e2;
if(memcmp(g_rom+pc,"\x61\x00\x1d\x1e",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d1e2u);
next=target;
slot=78;break;}
case 0x1d1e2: { next=0x1d1e4;
if(memcmp(g_rom+pc,"\x64\x18",2))return 0;
next=((g_cpu.SR&1)==0)?0x1d1fcu:next;
slot=79;break;}
case 0x1d1e4: { next=0x1d1ea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d1eau);
next=target;
slot=80;break;}
case 0x1d1ea: { next=0x1d1ee;
if(memcmp(g_rom+pc,"\x65\x00\x00\x10",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d1fcu:next;
slot=81;break;}
case 0x1d1ee: { next=0x1d1f8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x8f\xac\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x18facu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=82;break;}
case 0x1d1f8: { next=0x1d1fc;
if(memcmp(g_rom+pc,"\x60\x00\x1c\x88",4))return 0;
next=(1)?0x1ee82u:next;
slot=83;break;}
case 0x1d1fc: { next=0x1d202;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x40\x00",6))return 0;
uint32_t value=0x4000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=84;break;}
case 0x1d202: { next=0x1d208;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf6\x14",6))return 0;
uint32_t value=0x1f614u & 0xffffffffu;
g_cpu.A[3]=value;
slot=85;break;}
case 0x1d208: { next=0x1d20c;
if(memcmp(g_rom+pc,"\x61\x00\x1c\xf4",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d20cu);
next=target;
slot=86;break;}
case 0x1d20c: { next=0x1d210;
if(memcmp(g_rom+pc,"\x64\x00\xff\xb6",4))return 0;
next=((g_cpu.SR&1)==0)?0x1d1c4u:next;
slot=87;break;}
case 0x1d210: { next=0x1d216;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf5\x8e",6))return 0;
uint32_t target=0x1f58eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d216u);
next=target;
slot=88;break;}
case 0x1d216: { next=0x1d21a;
if(memcmp(g_rom+pc,"\x65\x00\xff\xac",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1d1c4u:next;
slot=89;break;}
case 0x1d21a: { next=0x1d224;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\x91\x7a\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1917au & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=90;break;}
case 0x1d224: { next=0x1d228;
if(memcmp(g_rom+pc,"\x60\x00\x1c\x5c",4))return 0;
next=(1)?0x1ee82u:next;
slot=91;break;}
case 0x1d2ec: { next=0x1d2f6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x12\x0c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2120cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=92;break;}
case 0x1d2f6: { next=0x1d2fa;
if(memcmp(g_rom+pc,"\x60\x00\x46\xac",4))return 0;
next=(1)?0x219a4u:next;
slot=93;break;}
case 0x1d2fa: { next=0x1d304;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x12\x38\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21238u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=94;break;}
case 0x1d304: { next=0x1d308;
if(memcmp(g_rom+pc,"\x60\x00\x46\x9e",4))return 0;
next=(1)?0x219a4u:next;
slot=95;break;}
case 0x1d308: { next=0x1d312;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x12\x64\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21264u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=96;break;}
case 0x1d312: { next=0x1d316;
if(memcmp(g_rom+pc,"\x60\x00\x46\x90",4))return 0;
next=(1)?0x219a4u:next;
slot=97;break;}
case 0x1d316: { next=0x1d320;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x12\xb8\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x212b8u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=98;break;}
case 0x1d320: { next=0x1d324;
if(memcmp(g_rom+pc,"\x60\x00\x46\x82",4))return 0;
next=(1)?0x219a4u:next;
slot=99;break;}
case 0x1d324: { next=0x1d32e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x13\x60\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21360u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=100;break;}
case 0x1d32e: { next=0x1d332;
if(memcmp(g_rom+pc,"\x60\x00\x46\x74",4))return 0;
next=(1)?0x219a4u:next;
slot=101;break;}
case 0x1d332: { next=0x1d33c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x13\x0c\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x2130cu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=102;break;}
case 0x1d33c: { next=0x1d340;
if(memcmp(g_rom+pc,"\x60\x00\x46\x66",4))return 0;
next=(1)?0x219a4u:next;
slot=103;break;}
case 0x1d35c: { next=0x1d366;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x15\x10\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21510u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=104;break;}
case 0x1d366: { next=0x1d36a;
if(memcmp(g_rom+pc,"\x60\x00\x46\x3c",4))return 0;
next=(1)?0x219a4u:next;
slot=105;break;}
case 0x1d44e: { next=0x1d452;
if(memcmp(g_rom+pc,"\x61\x00\x02\x9e",4))return 0;
uint32_t target=0x1d6eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d452u);
next=target;
slot=106;break;}
case 0x1d452: { next=0x1d454;
if(memcmp(g_rom+pc,"\x65\x7e",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d4d2u:next;
slot=107;break;}
case 0x1d454: { next=0x1d45e;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xc8\x44\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1c844u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=108;break;}
case 0x1d45e: { next=0x1d462;
if(memcmp(g_rom+pc,"\x60\x00\x45\x44",4))return 0;
next=(1)?0x219a4u:next;
slot=109;break;}
case 0x1d4fc: { next=0x1d506;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x18\x26\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21826u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=110;break;}
case 0x1d506: { next=0x1d50a;
if(memcmp(g_rom+pc,"\x60\x00\x44\x9c",4))return 0;
next=(1)?0x219a4u:next;
slot=111;break;}
case 0x1d59a: { next=0x1d5a0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d5a0u);
next=target;
slot=112;break;}
case 0x1d5a0: { next=0x1d5a6;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xa0",6))return 0;
uint32_t b=0xa0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=113;break;}
case 0x1d5a6: { next=0x1d5a8;
if(memcmp(g_rom+pc,"\x65\x52",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d5fau:next;
slot=114;break;}
case 0x1d5a8: { next=0x1d5ae;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d5aeu);
next=target;
slot=115;break;}
case 0x1d5ae: { next=0x1d5b4;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x58",6))return 0;
uint32_t b=0x58u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=116;break;}
case 0x1d5b4: { next=0x1d5b6;
if(memcmp(g_rom+pc,"\x62\x44",2))return 0;
next=((g_cpu.SR&5)==0)?0x1d5fau:next;
slot=117;break;}
case 0x1d5b6: { next=0x1d5bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x66",6))return 0;
uint32_t target=0x1b766u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d5bcu);
next=target;
slot=118;break;}
case 0x1d5bc: { next=0x1d5c2;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x58",6))return 0;
uint32_t b=0x58u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=119;break;}
case 0x1d5c2: { next=0x1d5c4;
if(memcmp(g_rom+pc,"\x62\x36",2))return 0;
next=((g_cpu.SR&5)==0)?0x1d5fau:next;
slot=120;break;}
case 0x1d5c4: { next=0x1d5c8;
if(memcmp(g_rom+pc,"\x34\x2a\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=121;break;}
case 0x1d5c8: { next=0x1d5ce;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=122;break;}
case 0x1d5ce: { next=0x1d5d0;
if(memcmp(g_rom+pc,"\x90\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=123;break;}
case 0x1d5d0: { next=0x1d5d4;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xb8",4))return 0;
uint32_t b=0xb8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=124;break;}
case 0x1d5d4: { next=0x1d5d6;
if(memcmp(g_rom+pc,"\x65\x24",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d5fau:next;
slot=125;break;}
case 0x1d5d6: { next=0x1d5dc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d5dcu);
next=target;
slot=126;break;}
case 0x1d5dc: { next=0x1d5de;
if(memcmp(g_rom+pc,"\x65\x1c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1d5fau:next;
slot=127;break;}
case 0x1d5de: { next=0x1d5e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d5e4u);
next=target;
slot=128;break;}
case 0x1d5e4: { next=0x1d5ea;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x07",6))return 0;
uint32_t b=0x507u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=129;break;}
case 0x1d5ea: { next=0x1d5ec;
if(memcmp(g_rom+pc,"\x67\x0e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1d5fau:next;
slot=130;break;}
case 0x1d5ec: { next=0x1d5f6;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x07\x84\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x30784u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=131;break;}
case 0x1d5f6: { next=0x1d5fa;
if(memcmp(g_rom+pc,"\x60\x00\x18\x9e",4))return 0;
next=(1)?0x1ee96u:next;
slot=132;break;}
case 0x1d5fa: { next=0x1d604;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x01\xce\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x201ceu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=133;break;}
case 0x1d604: { next=0x1d608;
if(memcmp(g_rom+pc,"\x60\x00\x43\x9e",4))return 0;
next=(1)?0x219a4u:next;
slot=134;break;}
case 0x1d6da: { next=0x1d6dc;
if(memcmp(g_rom+pc,"\x61\x26",2))return 0;
uint32_t target=0x1d702u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1d6dcu);
next=target;
slot=135;break;}
case 0x1d6dc: { next=0x1d6e0;
if(memcmp(g_rom+pc,"\x64\x00\x17\xf6",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=136;break;}
case 0x1d6e0: { next=0x1d6ea;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x12\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e612u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=137;break;}
case 0x1d6ea: { next=0x1d6ee;
if(memcmp(g_rom+pc,"\x60\x00\x17\x96",4))return 0;
next=(1)?0x1ee82u:next;
slot=138;break;}
case 0x1d78a: { next=0x1d794;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x08\x42\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20842u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=139;break;}
case 0x1d794: { next=0x1d798;
if(memcmp(g_rom+pc,"\x60\x00\x42\x0e",4))return 0;
next=(1)?0x219a4u:next;
slot=140;break;}
case 0x1d828: { next=0x1d832;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x13\xe0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x213e0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=141;break;}
case 0x1d832: { next=0x1d836;
if(memcmp(g_rom+pc,"\x60\x00\x41\x70",4))return 0;
next=(1)?0x219a4u:next;
slot=142;break;}
case 0x1ddb8: { next=0x1ddbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ddbeu);
next=target;
slot=143;break;}
case 0x1ddbe: { next=0x1ddc4;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xa0",6))return 0;
uint32_t b=0xa0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=144;break;}
case 0x1ddc4: { next=0x1ddc6;
if(memcmp(g_rom+pc,"\x65\x52",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1de18u:next;
slot=145;break;}
case 0x1ddc6: { next=0x1ddcc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ddccu);
next=target;
slot=146;break;}
case 0x1ddcc: { next=0x1ddd2;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x58",6))return 0;
uint32_t b=0x58u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=147;break;}
case 0x1ddd2: { next=0x1ddd4;
if(memcmp(g_rom+pc,"\x62\x44",2))return 0;
next=((g_cpu.SR&5)==0)?0x1de18u:next;
slot=148;break;}
case 0x1ddd4: { next=0x1ddda;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x66",6))return 0;
uint32_t target=0x1b766u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1dddau);
next=target;
slot=149;break;}
case 0x1ddda: { next=0x1dde0;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x58",6))return 0;
uint32_t b=0x58u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=150;break;}
case 0x1dde0: { next=0x1dde2;
if(memcmp(g_rom+pc,"\x62\x36",2))return 0;
next=((g_cpu.SR&5)==0)?0x1de18u:next;
slot=151;break;}
case 0x1dde2: { next=0x1dde6;
if(memcmp(g_rom+pc,"\x34\x2a\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=152;break;}
case 0x1dde6: { next=0x1ddec;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=153;break;}
case 0x1ddec: { next=0x1ddee;
if(memcmp(g_rom+pc,"\x90\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=154;break;}
case 0x1ddee: { next=0x1ddf2;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xb8",4))return 0;
uint32_t b=0xb8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=155;break;}
case 0x1ddf2: { next=0x1ddf4;
if(memcmp(g_rom+pc,"\x65\x24",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1de18u:next;
slot=156;break;}
case 0x1ddf4: { next=0x1ddfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1ddfau);
next=target;
slot=157;break;}
case 0x1ddfa: { next=0x1ddfc;
if(memcmp(g_rom+pc,"\x65\x1c",2))return 0;
next=((g_cpu.SR&1)!=0)?0x1de18u:next;
slot=158;break;}
case 0x1ddfc: { next=0x1de02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1de02u);
next=target;
slot=159;break;}
case 0x1de02: { next=0x1de08;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x07",6))return 0;
uint32_t b=0x507u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=160;break;}
case 0x1de08: { next=0x1de0a;
if(memcmp(g_rom+pc,"\x67\x0e",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1de18u:next;
slot=161;break;}
case 0x1de0a: { next=0x1de14;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x17\xe6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x317e6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=162;break;}
case 0x1de14: { next=0x1de18;
if(memcmp(g_rom+pc,"\x60\x00\x10\x80",4))return 0;
next=(1)?0x1ee96u:next;
slot=163;break;}
case 0x1de18: { next=0x1de1c;
if(memcmp(g_rom+pc,"\x60\x00\x10\xba",4))return 0;
next=(1)?0x1eed4u:next;
slot=164;break;}
case 0x1de1c: { next=0x1de26;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0f\xbe\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20fbeu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=165;break;}
case 0x1de26: { next=0x1de2a;
if(memcmp(g_rom+pc,"\x60\x00\x3b\x7c",4))return 0;
next=(1)?0x219a4u:next;
slot=166;break;}
case 0x1ded8: { next=0x1dede;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1dedeu);
next=target;
slot=167;break;}
case 0x1dede: { next=0x1dee2;
if(memcmp(g_rom+pc,"\x65\x00\x0f\xf4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=168;break;}
case 0x1dee2: { next=0x1dee8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1dee8u);
next=target;
slot=169;break;}
case 0x1dee8: { next=0x1deee;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\xa0",6))return 0;
uint32_t b=0xa0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=170;break;}
case 0x1deee: { next=0x1def2;
if(memcmp(g_rom+pc,"\x65\x00\x0f\xe4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=171;break;}
case 0x1def2: { next=0x1def8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1def8u);
next=target;
slot=172;break;}
case 0x1def8: { next=0x1defe;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x50",6))return 0;
uint32_t b=0x50u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=173;break;}
case 0x1defe: { next=0x1df02;
if(memcmp(g_rom+pc,"\x62\x00\x0f\xd4",4))return 0;
next=((g_cpu.SR&5)==0)?0x1eed4u:next;
slot=174;break;}
case 0x1df02: { next=0x1df08;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x66",6))return 0;
uint32_t target=0x1b766u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1df08u);
next=target;
slot=175;break;}
case 0x1df08: { next=0x1df0e;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x50",6))return 0;
uint32_t b=0x50u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=176;break;}
case 0x1df0e: { next=0x1df12;
if(memcmp(g_rom+pc,"\x62\x00\x0f\xc4",4))return 0;
next=((g_cpu.SR&5)==0)?0x1eed4u:next;
slot=177;break;}
case 0x1df12: { next=0x1df16;
if(memcmp(g_rom+pc,"\x34\x2a\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=178;break;}
case 0x1df16: { next=0x1df1c;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=179;break;}
case 0x1df1c: { next=0x1df1e;
if(memcmp(g_rom+pc,"\x90\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=180;break;}
case 0x1df1e: { next=0x1df20;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x1df22u:next;
slot=181;break;}
case 0x1df20: { next=0x1df22;
if(memcmp(g_rom+pc,"\x44\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=182;break;}
case 0x1df22: { next=0x1df26;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xb8",4))return 0;
uint32_t b=0xb8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=183;break;}
case 0x1df26: { next=0x1df2a;
if(memcmp(g_rom+pc,"\x65\x00\x0f\xac",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=184;break;}
case 0x1df2a: { next=0x1df30;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1df30u);
next=target;
slot=185;break;}
case 0x1df30: { next=0x1df36;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x07",6))return 0;
uint32_t b=0x507u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=186;break;}
case 0x1df36: { next=0x1df3a;
if(memcmp(g_rom+pc,"\x67\x00\x0f\x9c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1eed4u:next;
slot=187;break;}
case 0x1df3a: { next=0x1df44;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x03\x07\x84\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x30784u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=188;break;}
case 0x1df44: { next=0x1df48;
if(memcmp(g_rom+pc,"\x60\x00\x0f\x50",4))return 0;
next=(1)?0x1ee96u:next;
slot=189;break;}
case 0x1dfc0: { next=0x1dfca;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x0c\x6e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20c6eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=190;break;}
case 0x1dfca: { next=0x1dfce;
if(memcmp(g_rom+pc,"\x60\x00\x39\xd8",4))return 0;
next=(1)?0x219a4u:next;
slot=191;break;}
case 0x1e032: { next=0x1e03c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xf6\xd0\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1f6d0u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=192;break;}
case 0x1e03c: { next=0x1e040;
if(memcmp(g_rom+pc,"\x60\x00\x39\x66",4))return 0;
next=(1)?0x219a4u:next;
slot=193;break;}
case 0x1e040: { next=0x1e04a;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xda\x2e\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x1da2eu & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=194;break;}
case 0x1e04a: { next=0x1e04e;
if(memcmp(g_rom+pc,"\x60\x00\x39\x58",4))return 0;
next=(1)?0x219a4u:next;
slot=195;break;}
case 0x1e08e: { next=0x1e092;
if(memcmp(g_rom+pc,"\x61\x00\x00\xcc",4))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e092u);
next=target;
slot=196;break;}
case 0x1e092: { next=0x1e09c;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x09\xe6\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x209e6u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=197;break;}
case 0x1e09c: { next=0x1e0a0;
if(memcmp(g_rom+pc,"\x60\x00\x39\x06",4))return 0;
next=(1)?0x219a4u:next;
slot=198;break;}
case 0x1e146: { next=0x1e148;
if(memcmp(g_rom+pc,"\x61\x14",2))return 0;
uint32_t target=0x1e15cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e148u);
next=target;
slot=199;break;}
case 0x1e148: { next=0x1e14c;
if(memcmp(g_rom+pc,"\x60\x00\x0d\x8a",4))return 0;
next=(1)?0x1eed4u:next;
slot=200;break;}
case 0x1e1d8: { next=0x1e1e2;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x10\x16\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x21016u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=201;break;}
case 0x1e1e2: { next=0x1e1e6;
if(memcmp(g_rom+pc,"\x60\x00\x37\xc0",4))return 0;
next=(1)?0x219a4u:next;
slot=202;break;}
case 0x1e248: { next=0x1e252;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x06\x58\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x20658u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=203;break;}
case 0x1e252: { next=0x1e256;
if(memcmp(g_rom+pc,"\x60\x00\x37\x50",4))return 0;
next=(1)?0x219a4u:next;
slot=204;break;}
case 0x1e2b2: { next=0x1e2b4;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=205;break;}
case 0x1e2b4: { next=0x1e2ba;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\xc4",6))return 0;
uint32_t value=0x1f3c4u & 0xffffffffu;
g_cpu.A[3]=value;
slot=206;break;}
case 0x1e2ba: { next=0x1e2be;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x42",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e2beu);
next=target;
slot=207;break;}
case 0x1e2be: { next=0x1e2c0;
if(memcmp(g_rom+pc,"\x64\x0e",2))return 0;
next=((g_cpu.SR&1)==0)?0x1e2ceu:next;
slot=208;break;}
case 0x1e2c0: { next=0x1e2ca;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x88\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e688u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=209;break;}
case 0x1e2ca: { next=0x1e2ce;
if(memcmp(g_rom+pc,"\x60\x00\x0b\xca",4))return 0;
next=(1)?0x1ee96u:next;
slot=210;break;}
case 0x1e2ce: { next=0x1e2d0;
if(memcmp(g_rom+pc,"\x70\x10",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[0],4);
slot=211;break;}
case 0x1e2d0: { next=0x1e2d6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x01\xf3\xde",6))return 0;
uint32_t value=0x1f3deu & 0xffffffffu;
g_cpu.A[3]=value;
slot=212;break;}
case 0x1e2d6: { next=0x1e2da;
if(memcmp(g_rom+pc,"\x61\x00\x0c\x26",4))return 0;
uint32_t target=0x1eefeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e2dau);
next=target;
slot=213;break;}
case 0x1e2da: { next=0x1e2de;
if(memcmp(g_rom+pc,"\x64\x00\x0b\xf8",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=214;break;}
case 0x1e2de: { next=0x1e2e4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e2e4u);
next=target;
slot=215;break;}
case 0x1e2e4: { next=0x1e2e8;
if(memcmp(g_rom+pc,"\x65\x00\x0b\xee",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=216;break;}
case 0x1e2e8: { next=0x1e2ee;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1e2eeu);
next=target;
slot=217;break;}
case 0x1e2ee: { next=0x1e2f2;
if(memcmp(g_rom+pc,"\x64\x00\x0b\xe4",4))return 0;
next=((g_cpu.SR&1)==0)?0x1eed4u:next;
slot=218;break;}
case 0x1e2f2: { next=0x1e2f6;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=219;break;}
case 0x1e2f6: { next=0x1e2fa;
if(memcmp(g_rom+pc,"\x22\x36\x08\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (12)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=220;break;}
case 0x1e2fa: { next=0x1e2fc;
if(memcmp(g_rom+pc,"\x6b\x1c",2))return 0;
next=((g_cpu.SR&8)!=0)?0x1e318u:next;
slot=221;break;}
case 0x1e2fc: { next=0x1e300;
if(memcmp(g_rom+pc,"\x32\x36\x08\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (20)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=222;break;}
case 0x1e300: { next=0x1e304;
if(memcmp(g_rom+pc,"\x24\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[2]=value;
render_nz(value,4);
slot=223;break;}
case 0x1e304: { next=0x1e308;
if(memcmp(g_rom+pc,"\x34\x36\x28\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[2] + (64)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=224;break;}
case 0x1e308: { next=0x1e30a;
if(memcmp(g_rom+pc,"\x94\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=225;break;}
case 0x1e30a: { next=0x1e30c;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x1e30eu:next;
slot=226;break;}
case 0x1e30c: { next=0x1e30e;
if(memcmp(g_rom+pc,"\x44\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=227;break;}
case 0x1e30e: { next=0x1e314;
if(memcmp(g_rom+pc,"\x0c\x83\x00\x00\x00\x30",6))return 0;
uint32_t b=0x30u & 0xffffffffu;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=228;break;}
case 0x1e314: { next=0x1e318;
if(memcmp(g_rom+pc,"\x65\x00\x0b\xbe",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=229;break;}
case 0x1e318: { next=0x1e322;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\x84\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e684u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=230;break;}
case 0x1e322: { next=0x1e326;
if(memcmp(g_rom+pc,"\x60\x00\x0b\x5e",4))return 0;
next=(1)?0x1ee82u:next;
slot=231;break;}
case 0x1e698: { next=0x1e69a;
if(memcmp(g_rom+pc,"\x70\x0f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf;
render_nz(g_cpu.D[0],4);
slot=232;break;}
case 0x1e69a: { next=0x1e69c;
if(memcmp(g_rom+pc,"\x60\x4e",2))return 0;
next=(1)?0x1e6eau:next;
slot=233;break;}
case 0x1e6ac: { next=0x1e6ae;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=234;break;}
case 0x1e6ae: { next=0x1e6b2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x3a",4))return 0;
next=(1)?0x1e6eau:next;
slot=235;break;}
case 0x1e77a: { next=0x1e77c;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=236;break;}
case 0x1e77c: { next=0x1e77e;
if(memcmp(g_rom+pc,"\x60\x72",2))return 0;
next=(1)?0x1e7f0u:next;
slot=237;break;}
case 0x1f030: { next=0x1f036;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x10",6))return 0;
uint32_t value=0x10u & 0xffffffffu;
g_cpu.A[1]=value;
slot=238;break;}
case 0x1f036: { next=0x1f03a;
if(memcmp(g_rom+pc,"\x60\x00\x00\xd2",4))return 0;
next=(1)?0x1f10au:next;
slot=239;break;}
case 0x1f076: { next=0x1f078;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=240;break;}
case 0x1f078: { next=0x1f07c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x90",4))return 0;
next=(1)?0x1f10au:next;
slot=241;break;}
case 0x1f0c2: { next=0x1f0c8;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x08",6))return 0;
uint32_t value=0x8u & 0xffffffffu;
g_cpu.A[1]=value;
slot=242;break;}
case 0x1f0c8: { next=0x1f0cc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x40",4))return 0;
next=(1)?0x1f10au:next;
slot=243;break;}
case 0x203d8: { next=0x203de;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x203deu);
next=target;
slot=244;break;}
case 0x203de: { next=0x203e2;
if(memcmp(g_rom+pc,"\x65\x00\x1a\xd4",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=245;break;}
case 0x203e2: { next=0x203e8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x203e8u);
next=target;
slot=246;break;}
case 0x203e8: { next=0x203ec;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xa0",4))return 0;
uint32_t b=0xa0u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=247;break;}
case 0x203ec: { next=0x203f0;
if(memcmp(g_rom+pc,"\x65\x00\x1a\xc6",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=248;break;}
case 0x203f0: { next=0x203f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xca",6))return 0;
uint32_t target=0x28dcau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x203f6u);
next=target;
slot=249;break;}
case 0x203f6: { next=0x203fa;
if(memcmp(g_rom+pc,"\x64\x00\x1a\xbc",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=250;break;}
case 0x203fa: { next=0x20400;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x54",6))return 0;
uint32_t target=0x1b754u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x20400u);
next=target;
slot=251;break;}
case 0x20400: { next=0x20404;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=252;break;}
case 0x20404: { next=0x20408;
if(memcmp(g_rom+pc,"\x62\x00\x1a\xae",4))return 0;
next=((g_cpu.SR&5)==0)?0x21eb4u:next;
slot=253;break;}
case 0x20408: { next=0x2040e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb7\x66",6))return 0;
uint32_t target=0x1b766u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2040eu);
next=target;
slot=254;break;}
case 0x2040e: { next=0x20412;
if(memcmp(g_rom+pc,"\x0c\x43\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=255;break;}
case 0x20412: { next=0x20416;
if(memcmp(g_rom+pc,"\x62\x00\x1a\xa0",4))return 0;
next=((g_cpu.SR&5)==0)?0x21eb4u:next;
slot=256;break;}
case 0x20416: { next=0x2041c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2041cu);
next=target;
slot=257;break;}
case 0x2041c: { next=0x20420;
if(memcmp(g_rom+pc,"\x0c\x41\x05\x07",4))return 0;
uint32_t b=0x507u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=258;break;}
case 0x20420: { next=0x20424;
if(memcmp(g_rom+pc,"\x67\x00\x1a\x92",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=259;break;}
case 0x20424: { next=0x20428;
if(memcmp(g_rom+pc,"\x60\x00\x1a\x88",4))return 0;
next=(1)?0x21eaeu:next;
slot=260;break;}
case 0x21ab4: { next=0x21ab6;
if(memcmp(g_rom+pc,"\x7a\x60",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[5],4);
slot=261;break;}
case 0x21ab6: { next=0x21abc;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xc0",6))return 0;
uint32_t value=0xc0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=262;break;}
case 0x21abc: { next=0x21ac2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x1c\xc8",6))return 0;
next=0x21cc8u;
slot=263;break;}
case 0x21b08: { next=0x21b0e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x10",6))return 0;
uint32_t value=0x2010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=264;break;}
case 0x21b0e: { next=0x21b14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xe5\x9c",6))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21b14u);
next=target;
slot=265;break;}
case 0x21b14: { next=0x21b18;
if(memcmp(g_rom+pc,"\x64\x00\x03\x9e",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=266;break;}
case 0x21b18: { next=0x21b1c;
if(memcmp(g_rom+pc,"\x60\x00\x02\xae",4))return 0;
next=(1)?0x21dc8u:next;
slot=267;break;}
case 0x21b46: { next=0x21b4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x63\x5c",6))return 0;
uint32_t target=0x1635cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21b4cu);
next=target;
slot=268;break;}
case 0x21b4c: { next=0x21b50;
if(memcmp(g_rom+pc,"\x65\x00\x03\x66",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=269;break;}
case 0x21b50: { next=0x21b52;
if(memcmp(g_rom+pc,"\x7a\x60",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[5],4);
slot=270;break;}
case 0x21b52: { next=0x21b58;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\xe0",6))return 0;
uint32_t value=0xe0u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=271;break;}
case 0x21b58: { next=0x21b5c;
if(memcmp(g_rom+pc,"\x60\x00\x01\x6e",4))return 0;
next=(1)?0x21cc8u:next;
slot=272;break;}
case 0x21b5c: { next=0x21b5e;
if(memcmp(g_rom+pc,"\x7a\x60",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x60;
render_nz(g_cpu.D[5],4);
slot=273;break;}
case 0x21b5e: { next=0x21b64;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\x90",6))return 0;
uint32_t value=0x90u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=274;break;}
case 0x21b64: { next=0x21b68;
if(memcmp(g_rom+pc,"\x60\x00\x01\x62",4))return 0;
next=(1)?0x21cc8u:next;
slot=275;break;}
case 0x21b68: { next=0x21b6e;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\xc0",6))return 0;
uint32_t value=0xc0u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=276;break;}
case 0x21b6e: { next=0x21b74;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x01\x00",6))return 0;
uint32_t value=0x100u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=277;break;}
case 0x21b74: { next=0x21b78;
if(memcmp(g_rom+pc,"\x60\x00\x01\x52",4))return 0;
next=(1)?0x21cc8u:next;
slot=278;break;}
case 0x21b88: { next=0x21b8a;
if(memcmp(g_rom+pc,"\x7a\x58",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x58;
render_nz(g_cpu.D[5],4);
slot=279;break;}
case 0x21b8a: { next=0x21b8c;
if(memcmp(g_rom+pc,"\x7c\x78",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x78;
render_nz(g_cpu.D[6],4);
slot=280;break;}
case 0x21b8c: { next=0x21b90;
if(memcmp(g_rom+pc,"\x60\x00\x01\x24",4))return 0;
next=(1)?0x21cb2u:next;
slot=281;break;}
case 0x21b98: { next=0x21b9e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x20\x10",6))return 0;
uint32_t value=0x2010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=282;break;}
case 0x21b9e: { next=0x21ba4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xe5\x9c",6))return 0;
uint32_t target=0x1e59cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21ba4u);
next=target;
slot=283;break;}
case 0x21ba4: { next=0x21ba8;
if(memcmp(g_rom+pc,"\x64\x00\x03\x0e",4))return 0;
next=((g_cpu.SR&1)==0)?0x21eb4u:next;
slot=284;break;}
case 0x21ba8: { next=0x21bac;
if(memcmp(g_rom+pc,"\x60\x00\x00\x9e",4))return 0;
next=(1)?0x21c48u:next;
slot=285;break;}
case 0x21bac: { next=0x21bae;
if(memcmp(g_rom+pc,"\x7a\x50",2))return 0;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x50;
render_nz(g_cpu.D[5],4);
slot=286;break;}
case 0x21bae: { next=0x21bb4;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x00\x90",6))return 0;
uint32_t value=0x90u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=287;break;}
case 0x21bb4: { next=0x21bb8;
if(memcmp(g_rom+pc,"\x60\x00\x01\x12",4))return 0;
next=(1)?0x21cc8u:next;
slot=288;break;}
case 0x21bea: { next=0x21bf0;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf5\x58",6))return 0;
uint32_t value=0xfff558u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=289;break;}
case 0x21bf0: { next=0x21bf6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21bf6u);
next=target;
slot=290;break;}
case 0x21bf6: { next=0x21bfc;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x00\x40",6))return 0;
uint32_t b=0x40u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=291;break;}
case 0x21bfc: { next=0x21c00;
if(memcmp(g_rom+pc,"\x65\x00\x02\xb6",4))return 0;
next=((g_cpu.SR&1)!=0)?0x21eb4u:next;
slot=292;break;}
case 0x21c00: { next=0x21c02;
if(memcmp(g_rom+pc,"\x60\x46",2))return 0;
next=(1)?0x21c48u:next;
slot=293;break;}
case 0x21c8a: { next=0x21c90;
if(memcmp(g_rom+pc,"\x2a\x3c\x00\x00\x00\xa0",6))return 0;
uint32_t value=0xa0u & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=294;break;}
case 0x21c90: { next=0x21c96;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x00\x01\x50",6))return 0;
uint32_t value=0x150u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=295;break;}
case 0x21c96: { next=0x21c98;
if(memcmp(g_rom+pc,"\x60\x1a",2))return 0;
next=(1)?0x21cb2u:next;
slot=296;break;}
case 0x21e8a: { next=0x21e90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21e90u);
next=target;
slot=297;break;}
case 0x21e90: { next=0x21e96;
if(memcmp(g_rom+pc,"\x0c\x81\x00\x00\x05\x03",6))return 0;
uint32_t b=0x503u & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=298;break;}
case 0x21e96: { next=0x21e98;
if(memcmp(g_rom+pc,"\x67\x1c",2))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=299;break;}
case 0x21e98: { next=0x21e9a;
if(memcmp(g_rom+pc,"\x60\x14",2))return 0;
next=(1)?0x21eaeu:next;
slot=300;break;}
case 0x30784: { next=0x3078a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x07\x9c",6))return 0;
uint32_t value=0x3079cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=301;break;}
case 0x3078a: { next=0x30790;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x91\x1e",6))return 0;
next=0x2911eu;
slot=302;break;}
case 0x66b02: { next=0x66b06;
if(memcmp(g_rom+pc,"\x30\x28\x00\x30",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (48)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=303;break;}
case 0x66b06: { next=0x66b08;
if(memcmp(g_rom+pc,"\x54\x40",2))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=304;break;}
case 0x66b08: { next=0x66b0c;
if(memcmp(g_rom+pc,"\x31\x40\x00\x30",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=305;break;}
case 0x66b0c: { next=0x66b10;
if(memcmp(g_rom+pc,"\x26\x68\x00\x10",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[3]=value;
slot=306;break;}
case 0x66b10: { next=0x66b16;
if(memcmp(g_rom+pc,"\x37\x68\x00\x30\x00\x02",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (48)));
m68k_write16((uint32_t)(g_cpu.A[3] + (2)),(uint16_t)(value));
render_nz(value,2);
slot=307;break;}
case 0x66b16: { next=0x66b18;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=308;break;}
case 0x6700e: { next=0x67012;
if(memcmp(g_rom+pc,"\x22\x68\x00\x10",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[1]=value;
slot=309;break;}
case 0x67012: { next=0x67018;
if(memcmp(g_rom+pc,"\x0c\x29\x00\x01\x00\x15",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[1] + (21)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=310;break;}
case 0x67018: { next=0x6701c;
if(memcmp(g_rom+pc,"\x67\x00\x01\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x67120u:next;
slot=311;break;}
case 0x6701c: { next=0x67022;
if(memcmp(g_rom+pc,"\x0c\x29\x00\x01\x00\x16",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[1] + (22)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=312;break;}
case 0x67022: { next=0x67026;
if(memcmp(g_rom+pc,"\x67\x00\x00\x8c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x670b0u:next;
slot=313;break;}
case 0x67026: { next=0x6702c;
if(memcmp(g_rom+pc,"\x0c\x29\x00\x04\x00\x17",6))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8((uint32_t)(g_cpu.A[1] + (23)));
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=314;break;}
case 0x6702c: { next=0x67030;
if(memcmp(g_rom+pc,"\x67\x00\x00\x98",4))return 0;
next=((g_cpu.SR&4)!=0)?0x670c6u:next;
slot=315;break;}
case 0x67030: { next=0x67036;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\xd6\x22",6))return 0;
uint32_t value=m68k_read16(0xffd622u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=316;break;}
case 0x67036: { next=0x6703a;
if(memcmp(g_rom+pc,"\x30\x29\x00\x08",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (8)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=317;break;}
case 0x6703a: { next=0x6703c;
if(memcmp(g_rom+pc,"\xd0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=318;break;}
case 0x6703c: { next=0x67040;
if(memcmp(g_rom+pc,"\x31\x40\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=319;break;}
case 0x67040: { next=0x67042;
if(memcmp(g_rom+pc,"\x32\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=320;break;}
case 0x67042: { next=0x6704a;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x01\x00\xff\xd6\x46",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffd646u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=321;break;}
case 0x6704a: { next=0x6704c;
if(memcmp(g_rom+pc,"\x66\x62",2))return 0;
next=((g_cpu.SR&4)==0)?0x670aeu:next;
slot=322;break;}
case 0x6704c: { next=0x6704e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=323;break;}
case 0x6704e: { next=0x67054;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=324;break;}
case 0x67054: { next=0x67058;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x05",4))return 0;
uint32_t b=0x5u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=325;break;}
case 0x67058: { next=0x6705a;
if(memcmp(g_rom+pc,"\x6e\x0c",2))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x67066u:next;
slot=326;break;}
case 0x6705a: { next=0x67062;
if(memcmp(g_rom+pc,"\x08\x39\x00\x00\x00\xff\x00\x14",8))return 0;
uint32_t tested=m68k_read8(0xff0014u);
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=327;break;}
case 0x67062: { next=0x67064;
if(memcmp(g_rom+pc,"\x67\x02",2))return 0;
next=((g_cpu.SR&4)!=0)?0x67066u:next;
slot=328;break;}
case 0x67064: { next=0x67066;
if(memcmp(g_rom+pc,"\x60\x10",2))return 0;
next=(1)?0x67076u:next;
slot=329;break;}
case 0x67066: { next=0x67068;
if(memcmp(g_rom+pc,"\xe4\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>1)&1;
uint32_t value=(a>>2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=330;break;}
case 0x67068: { next=0x6706e;
if(memcmp(g_rom+pc,"\xd0\x39\x00\xff\x02\x43",6))return 0;
uint32_t b=m68k_read8(0xff0243u);
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=331;break;}
case 0x6706e: { next=0x67074;
if(memcmp(g_rom+pc,"\xb0\x39\x00\xff\x02\x29",6))return 0;
uint32_t b=m68k_read8(0xff0229u);
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=332;break;}
case 0x67074: { next=0x67076;
if(memcmp(g_rom+pc,"\x6f\x38",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x670aeu:next;
slot=333;break;}
case 0x67076: { next=0x6707a;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x0f",4))return 0;
uint32_t value=0xfu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=334;break;}
case 0x6707a: { next=0x67080;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xaa",6))return 0;
uint32_t target=0xe7aau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67080u);
next=target;
slot=335;break;}
case 0x67080: { next=0x67084;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=336;break;}
case 0x67084: { next=0x67086;
if(memcmp(g_rom+pc,"\x66\x28",2))return 0;
next=((g_cpu.SR&4)==0)?0x670aeu:next;
slot=337;break;}
case 0x67086: { next=0x6708c;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x29",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff0229u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff0229u,(uint8_t)(value));
slot=338;break;}
case 0x6708c: { next=0x67092;
if(memcmp(g_rom+pc,"\x13\x7c\x00\x01\x00\x16",6))return 0;
uint32_t value=0x1u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (22)),(uint8_t)(value));
render_nz(value,1);
slot=339;break;}
case 0x67092: { next=0x67096;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x7a",4))return 0;
uint32_t value=0x7au & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=340;break;}
case 0x67096: { next=0x6709c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xaa",6))return 0;
uint32_t target=0xe7aau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6709cu);
next=target;
slot=341;break;}
case 0x6709c: { next=0x670a0;
if(memcmp(g_rom+pc,"\x13\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (24)),(uint8_t)(value));
render_nz(value,1);
slot=342;break;}
case 0x670a0: { next=0x670a4;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=343;break;}
case 0x670a4: { next=0x670aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xaa",6))return 0;
uint32_t target=0xe7aau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x670aau);
next=target;
slot=344;break;}
case 0x670aa: { next=0x670ae;
if(memcmp(g_rom+pc,"\x13\x40\x00\x17",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (23)),(uint8_t)(value));
render_nz(value,1);
slot=345;break;}
case 0x670ae: { next=0x670b0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=346;break;}
case 0x670b0: { next=0x670b6;
if(memcmp(g_rom+pc,"\x45\xf9\x00\x06\x71\x22",6))return 0;
g_cpu.A[2]=0x67122u;
slot=347;break;}
case 0x670b6: { next=0x670b8;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=348;break;}
case 0x670b8: { next=0x670bc;
if(memcmp(g_rom+pc,"\x10\x29\x00\x17",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (23)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=349;break;}
case 0x670bc: { next=0x670be;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=350;break;}
case 0x670be: { next=0x670c0;
if(memcmp(g_rom+pc,"\xd4\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[2]+=(uint32_t)(int32_t)(int16_t)value;
slot=351;break;}
case 0x670c0: { next=0x670c2;
if(memcmp(g_rom+pc,"\x24\x52",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[2] + (0)));
g_cpu.A[2]=value;
slot=352;break;}
case 0x670c2: { next=0x670c4;
if(memcmp(g_rom+pc,"\x4e\x92",2))return 0;
uint32_t target=(uint32_t)(g_cpu.A[2] + (0));
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x670c4u);
next=target;
slot=353;break;}
case 0x670c4: { next=0x670c6;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=354;break;}
case 0x670c6: { next=0x670c8;
if(memcmp(g_rom+pc,"\x30\x11",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=355;break;}
case 0x670c8: { next=0x670cc;
if(memcmp(g_rom+pc,"\x32\x29\x00\x08",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (8)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=356;break;}
case 0x670cc: { next=0x670d2;
if(memcmp(g_rom+pc,"\xd2\x79\x00\xff\xd6\x22",6))return 0;
uint32_t b=m68k_read16(0xffd622u);
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=357;break;}
case 0x670d2: { next=0x670d4;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=358;break;}
case 0x670d4: { next=0x670d6;
if(memcmp(g_rom+pc,"\x67\x14",2))return 0;
next=((g_cpu.SR&4)!=0)?0x670eau:next;
slot=359;break;}
case 0x670d6: { next=0x670d8;
if(memcmp(g_rom+pc,"\x6d\x0a",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x670e2u:next;
slot=360;break;}
case 0x670d8: { next=0x670da;
if(memcmp(g_rom+pc,"\x53\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=361;break;}
case 0x670da: { next=0x670dc;
if(memcmp(g_rom+pc,"\x32\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=362;break;}
case 0x670dc: { next=0x670e0;
if(memcmp(g_rom+pc,"\x31\x40\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=363;break;}
case 0x670e0: { next=0x670e2;
if(memcmp(g_rom+pc,"\x60\x08",2))return 0;
next=(1)?0x670eau:next;
slot=364;break;}
case 0x670e2: { next=0x670e4;
if(memcmp(g_rom+pc,"\x52\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=365;break;}
case 0x670e4: { next=0x670e6;
if(memcmp(g_rom+pc,"\x32\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=366;break;}
case 0x670e6: { next=0x670ea;
if(memcmp(g_rom+pc,"\x31\x40\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=367;break;}
case 0x670ea: { next=0x670ee;
if(memcmp(g_rom+pc,"\x34\x29\x00\x04",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[1] + (4)));
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=368;break;}
case 0x670ee: { next=0x670f2;
if(memcmp(g_rom+pc,"\x16\x29\x00\x14",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (20)));
g_cpu.D[3]=(g_cpu.D[3]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=369;break;}
case 0x670f2: { next=0x670f4;
if(memcmp(g_rom+pc,"\x48\x83",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)((uint32_t)(int32_t)(int8_t)value);
render_nz(g_cpu.D[3],2);
slot=370;break;}
case 0x670f4: { next=0x670f6;
if(memcmp(g_rom+pc,"\xb4\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=371;break;}
case 0x670f6: { next=0x670f8;
if(memcmp(g_rom+pc,"\x67\x18",2))return 0;
next=((g_cpu.SR&4)!=0)?0x67110u:next;
slot=372;break;}
case 0x670f8: { next=0x670fa;
if(memcmp(g_rom+pc,"\x6d\x0c",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x67106u:next;
slot=373;break;}
case 0x670fa: { next=0x670fc;
if(memcmp(g_rom+pc,"\x53\x42",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=374;break;}
case 0x670fc: { next=0x67100;
if(memcmp(g_rom+pc,"\x33\x42\x00\x04",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=375;break;}
case 0x67100: { next=0x67104;
if(memcmp(g_rom+pc,"\x31\x42\x00\x30",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=376;break;}
case 0x67104: { next=0x67106;
if(memcmp(g_rom+pc,"\x60\x0a",2))return 0;
next=(1)?0x67110u:next;
slot=377;break;}
case 0x67106: { next=0x67108;
if(memcmp(g_rom+pc,"\x52\x42",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=378;break;}
case 0x67108: { next=0x6710c;
if(memcmp(g_rom+pc,"\x33\x42\x00\x04",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=379;break;}
case 0x6710c: { next=0x67110;
if(memcmp(g_rom+pc,"\x31\x42\x00\x30",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
render_nz(value,2);
slot=380;break;}
case 0x67110: { next=0x67112;
if(memcmp(g_rom+pc,"\xb2\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=381;break;}
case 0x67112: { next=0x67114;
if(memcmp(g_rom+pc,"\x66\x0a",2))return 0;
next=((g_cpu.SR&4)==0)?0x6711eu:next;
slot=382;break;}
case 0x67114: { next=0x67116;
if(memcmp(g_rom+pc,"\xb6\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=383;break;}
case 0x67116: { next=0x67118;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0x6711eu:next;
slot=384;break;}
case 0x67118: { next=0x6711e;
if(memcmp(g_rom+pc,"\x13\x7c\x00\x03\x00\x17",6))return 0;
uint32_t value=0x3u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (23)),(uint8_t)(value));
render_nz(value,1);
slot=385;break;}
case 0x6711e: { next=0x67120;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=386;break;}
case 0x67120: { next=0x67122;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=387;break;}
case 0x6712e: { next=0x67134;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x80\x00",6))return 0;
uint32_t value=0x18000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=388;break;}
case 0x67134: { next=0x67138;
if(memcmp(g_rom+pc,"\xd0\xa9\x00\x0e",4))return 0;
uint32_t b=m68k_read32((uint32_t)(g_cpu.A[1] + (14)));
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=389;break;}
case 0x67138: { next=0x6713c;
if(memcmp(g_rom+pc,"\xd0\xa9\x00\x04",4))return 0;
uint32_t b=m68k_read32((uint32_t)(g_cpu.A[1] + (4)));
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=390;break;}
case 0x6713c: { next=0x67140;
if(memcmp(g_rom+pc,"\x23\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=391;break;}
case 0x67140: { next=0x67144;
if(memcmp(g_rom+pc,"\x21\x40\x00\x30",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (48)),(uint32_t)(value));
render_nz(value,4);
slot=392;break;}
case 0x67144: { next=0x67148;
if(memcmp(g_rom+pc,"\x52\x69\x00\x12",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (18)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[1] + (18)),(uint16_t)(value));
slot=393;break;}
case 0x67148: { next=0x6714e;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x37\x00\x12",6))return 0;
uint32_t b=0x37u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (18)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=394;break;}
case 0x6714e: { next=0x67150;
if(memcmp(g_rom+pc,"\x6d\x1c",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x6716cu:next;
slot=395;break;}
case 0x67150: { next=0x67152;
if(memcmp(g_rom+pc,"\x42\x41",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=396;break;}
case 0x67152: { next=0x67158;
if(memcmp(g_rom+pc,"\x12\x39\x00\xff\x02\x43",6))return 0;
uint32_t value=m68k_read8(0xff0243u);
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=397;break;}
case 0x67158: { next=0x6715e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x00\xe7\xaa",6))return 0;
uint32_t target=0xe7aau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6715eu);
next=target;
slot=398;break;}
case 0x6715e: { next=0x67162;
if(memcmp(g_rom+pc,"\xd1\x68\x00\x30",4))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (48)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (48)),(uint16_t)(value));
slot=399;break;}
case 0x67162: { next=0x67166;
if(memcmp(g_rom+pc,"\xd1\x69\x00\x04",4))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (4)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[1] + (4)),(uint16_t)(value));
slot=400;break;}
case 0x67166: { next=0x6716a;
if(memcmp(g_rom+pc,"\x33\x40\x00\x0e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (14)),(uint16_t)(value));
render_nz(value,2);
slot=401;break;}
case 0x6716a: { next=0x6716c;
if(memcmp(g_rom+pc,"\x61\x7c",2))return 0;
uint32_t target=0x671e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x6716cu);
next=target;
slot=402;break;}
case 0x6716c: { next=0x6716e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=403;break;}
case 0x6716e: { next=0x67170;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0x6717au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67170u);
next=target;
slot=404;break;}
case 0x67170: { next=0x67172;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=405;break;}
case 0x67172: { next=0x67176;
if(memcmp(g_rom+pc,"\x50\x69\x00\x12",4))return 0;
uint32_t b=0x8u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (18)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[1] + (18)),(uint16_t)(value));
slot=406;break;}
case 0x67176: { next=0x67178;
if(memcmp(g_rom+pc,"\x61\x02",2))return 0;
uint32_t target=0x6717au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67178u);
next=target;
slot=407;break;}
case 0x67178: { next=0x6717a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=408;break;}
case 0x6717a: { next=0x6717c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=409;break;}
case 0x6717c: { next=0x6717e;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=410;break;}
case 0x6717e: { next=0x67182;
if(memcmp(g_rom+pc,"\x10\x29\x00\x18",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (24)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=411;break;}
case 0x67182: { next=0x67186;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x7a",4))return 0;
uint32_t b=0x7au & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=412;break;}
case 0x67186: { next=0x67188;
if(memcmp(g_rom+pc,"\x66\x16",2))return 0;
next=((g_cpu.SR&4)==0)?0x6719eu:next;
slot=413;break;}
case 0x67188: { next=0x6718e;
if(memcmp(g_rom+pc,"\x0c\x69\x00\x1e\x00\x12",6))return 0;
uint32_t b=0x1eu & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (18)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=414;break;}
case 0x6718e: { next=0x67190;
if(memcmp(g_rom+pc,"\x6d\x02",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x67192u:next;
slot=415;break;}
case 0x67190: { next=0x67192;
if(memcmp(g_rom+pc,"\x61\x56",2))return 0;
uint32_t target=0x671e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x67192u);
next=target;
slot=416;break;}
case 0x67192: { next=0x67198;
if(memcmp(g_rom+pc,"\x13\x7c\x00\x00\x00\x18",6))return 0;
uint32_t value=0x0u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (24)),(uint8_t)(value));
render_nz(value,1);
slot=417;break;}
case 0x67198: { next=0x6719c;
if(memcmp(g_rom+pc,"\x10\x3c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=418;break;}
case 0x6719c: { next=0x6719e;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x671a4u:next;
slot=419;break;}
case 0x6719e: { next=0x671a0;
if(memcmp(g_rom+pc,"\x52\x00",2))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=420;break;}
case 0x671a0: { next=0x671a4;
if(memcmp(g_rom+pc,"\x13\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[1] + (24)),(uint8_t)(value));
render_nz(value,1);
slot=421;break;}
case 0x671a4: { next=0x671a6;
if(memcmp(g_rom+pc,"\x12\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=422;break;}
case 0x671a6: { next=0x671aa;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x3d",4))return 0;
uint32_t b=0x3du & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=423;break;}
case 0x671aa: { next=0x671ac;
if(memcmp(g_rom+pc,"\x6f\x04",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x671b0u:next;
slot=424;break;}
case 0x671ac: { next=0x671b0;
if(memcmp(g_rom+pc,"\x04\x40\x00\x3d",4))return 0;
uint32_t b=0x3du & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=425;break;}
case 0x671b0: { next=0x671b6;
if(memcmp(g_rom+pc,"\x47\xf9\x00\x06\x72\x14",6))return 0;
g_cpu.A[3]=0x67214u;
slot=426;break;}
case 0x671b6: { next=0x671b8;
if(memcmp(g_rom+pc,"\xd6\xc0",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[3]+=(uint32_t)(int32_t)(int16_t)value;
slot=427;break;}
case 0x671b8: { next=0x671ba;
if(memcmp(g_rom+pc,"\x10\x13",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=428;break;}
case 0x671ba: { next=0x671bc;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=429;break;}
case 0x671bc: { next=0x671c0;
if(memcmp(g_rom+pc,"\x30\x3c\x80\x00",4))return 0;
uint32_t value=0x8000u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=430;break;}
case 0x671c0: { next=0x671c4;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x3d",4))return 0;
uint32_t b=0x3du & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=431;break;}
case 0x671c4: { next=0x671c6;
if(memcmp(g_rom+pc,"\x6f\x02",2))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x671c8u:next;
slot=432;break;}
case 0x671c6: { next=0x671c8;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=433;break;}
case 0x671c8: { next=0x671ca;
if(memcmp(g_rom+pc,"\x26\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[3]=value;
render_nz(value,4);
slot=434;break;}
case 0x671ca: { next=0x671cc;
if(memcmp(g_rom+pc,"\xd0\x83",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=435;break;}
case 0x671cc: { next=0x671ce;
if(memcmp(g_rom+pc,"\x22\x80",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=436;break;}
case 0x671ce: { next=0x671d0;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=437;break;}
case 0x671d0: { next=0x671d4;
if(memcmp(g_rom+pc,"\x31\x40\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=438;break;}
case 0x671d4: { next=0x671da;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x80\x00",6))return 0;
uint32_t value=0x18000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=439;break;}
case 0x671da: { next=0x671de;
if(memcmp(g_rom+pc,"\xd1\xa9\x00\x04",4))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[1] + (4)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[1] + (4)),(uint32_t)(value));
slot=440;break;}
case 0x671de: { next=0x671e2;
if(memcmp(g_rom+pc,"\xd1\xa8\x00\x30",4))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (48)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[0] + (48)),(uint32_t)(value));
slot=441;break;}
case 0x671e2: { next=0x671e6;
if(memcmp(g_rom+pc,"\x52\x69\x00\x12",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[1] + (18)));
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16((uint32_t)(g_cpu.A[1] + (18)),(uint16_t)(value));
slot=442;break;}
case 0x671e6: { next=0x671e8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=443;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions66_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions66_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions66_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
