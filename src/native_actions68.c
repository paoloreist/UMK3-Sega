/* AUTO-GENERATED static C. See generate_actions68.py and ACTION68_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions68_instructions;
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

static const unsigned pcs[]={0x5760c,0x57612,0x57616,0x5761a,0x57620,0x57624,0x5762a,0x5762e,0x57634,0x57638,0x5763c,0x57642,0x57644,0x57648,0x5764e,0x57654,0x57658,0x5771c,0x57722,0x57726,0x5772a,0x57732,0x57736,0x5773e,0x57742,0x57748,0x5774c,0x57750,0x57770,0x57776,0x5777a,0x5777e,0x57784,0x57788,0x5778e,0x57796,0x57798,0x577a0,0x577a2,0x577aa,0x577ac,0x577b4,0x577b6,0x577ba,0x577c2,0x577c6,0x577cc,0x577d4,0x577d6,0x577de,0x577e0,0x577e8,0x577ea,0x577f2,0x577f4,0x57d1c,0x57d22,0x57d26,0x57d2a,0x57d30,0x57d34,0x57d3a,0x57d3e,0x57d46,0x57d4a,0x57d50,0x57d70,0x57d76,0x57d7a,0x57d7e,0x57d84,0x57d88,0x57d8e,0x57d92,0x57d94,0x57d98,0x57da0,0x57da4,0x57daa,0x57dae,0x57dfe,0x57e04,0x57e06,0x57e0c,0x57e10,0x57f7c,0x57f82,0x57f86,0x57f8a,0x57f90,0x57f94,0x57f9a,0x57fa2,0x57fa4,0x57fac,0x57fae,0x57fb6,0x57fb8,0x57fbc,0x57fc4,0x57fc8,0x57fce,0x57fd6,0x57fd8,0x57fe0,0x57fe2,0x57fea,0x57fec,0x58648,0x5864e,0x58652,0x58656,0x5865c,0x58660,0x58666,0x5866a,0x58672,0x58676,0x5867c,0x586e4,0x586ec,0x586f2,0x586f6,0x586fc,0x58704,0x58708,0x5872e,0x58736,0x5873c,0x58740,0x58746,0x5874e,0x58752,0x5dc66,0x5dc6e,0x5dd1a,0x5dd22,0x5ddce,0x5ddd2,0x5ddd6,0x5ddda,0x5ddde,0x5dde4,0x5ddea,0x5ddf0,0x5ddf4,0x5ddf8,0x5de00,0x5de04,0x5de0a,0x5de0e,0x5de16,0x5de1a,0x5de20,0x5de24};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions68_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x57654:return 2;case 0x57658:return 3;case 0x57d8e:return 2;case 0x57daa:return 2;case 0x57e10:return 3;case 0x58704:return 2;case 0x5874e:return 2;case 0x5dc6e:return 2;case 0x5dd22:return 2;case 0x5dde4:return 2;case 0x5de24:return 2;default:return 0;}}
int umk3_native_actions68_step(unsigned pc){if(pc<0x5760c||pc>0x5de24)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x5760c: { next=0x57612;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x59",6))return 0;
uint32_t value=m68k_read8(0xffd659u);
render_nz(value,1);
slot=0;break;}
case 0x57612: { next=0x57616;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5761au:next;
slot=1;break;}
case 0x57616: { next=0x5761a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x16",4))return 0;
next=(1)?0x5762eu:next;
slot=2;break;}
case 0x5761a: { next=0x57620;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
render_nz(value,1);
slot=3;break;}
case 0x57620: { next=0x57624;
if(memcmp(g_rom+pc,"\x67\x00\x00\x36",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57658u:next;
slot=4;break;}
case 0x57624: { next=0x5762a;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\xd6\x56",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xffd656u,(uint8_t)(value));
slot=5;break;}
case 0x5762a: { next=0x5762e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x16",4))return 0;
next=(1)?0x57642u:next;
slot=6;break;}
case 0x5762e: { next=0x57634;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=7;break;}
case 0x57634: { next=0x57638;
if(memcmp(g_rom+pc,"\x0c\x00\x00\xda",4))return 0;
uint32_t b=0xdau & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=8;break;}
case 0x57638: { next=0x5763c;
if(memcmp(g_rom+pc,"\x67\x00\x00\x1e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57658u:next;
slot=9;break;}
case 0x5763c: { next=0x57642;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\xd6\x56",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xffd656u,(uint8_t)(value));
slot=10;break;}
case 0x57642: { next=0x57644;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=11;break;}
case 0x57644: { next=0x57648;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x08",4))return 0;
uint32_t value=0x8u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=12;break;}
case 0x57648: { next=0x5764e;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x05\x78\x86",6))return 0;
uint32_t value=0x57886u & 0xffffffffu;
g_cpu.A[2]=value;
slot=13;break;}
case 0x5764e: { next=0x57654;
if(memcmp(g_rom+pc,"\x26\x7c\x00\xff\xd6\x56",6))return 0;
uint32_t value=0xffd656u & 0xffffffffu;
g_cpu.A[3]=value;
slot=14;break;}
case 0x57654: { next=0x57658;
if(memcmp(g_rom+pc,"\x61\x00\x00\x04",4))return 0;
uint32_t target=0x5765au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57658u);
next=target;
slot=15;break;}
case 0x57658: { next=0x5765a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=16;break;}
case 0x5771c: { next=0x57722;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x59",6))return 0;
uint32_t value=m68k_read8(0xffd659u);
render_nz(value,1);
slot=17;break;}
case 0x57722: { next=0x57726;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5772au:next;
slot=18;break;}
case 0x57726: { next=0x5772a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1a",4))return 0;
next=(1)?0x57742u:next;
slot=19;break;}
case 0x5772a: { next=0x57732;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0a\x00\xff\x02\x22",8))return 0;
uint32_t b=0xau & 0xffu;
uint32_t a=m68k_read8(0xff0222u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=20;break;}
case 0x57732: { next=0x57736;
if(memcmp(g_rom+pc,"\x6d\x00\x00\x3a",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x5776eu:next;
slot=21;break;}
case 0x57736: { next=0x5773e;
if(memcmp(g_rom+pc,"\x04\x39\x00\x0a\x00\xff\x02\x22",8))return 0;
uint32_t b=0xau & 0xffu;
uint32_t a=m68k_read8(0xff0222u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff0222u,(uint8_t)(value));
slot=22;break;}
case 0x5773e: { next=0x57742;
if(memcmp(g_rom+pc,"\x60\x00\x00\x18",4))return 0;
next=(1)?0x57758u:next;
slot=23;break;}
case 0x57742: { next=0x57748;
if(memcmp(g_rom+pc,"\x10\x39\x00\xff\x02\x22",6))return 0;
uint32_t value=m68k_read8(0xff0222u);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=24;break;}
case 0x57748: { next=0x5774c;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x5a",4))return 0;
uint32_t b=0x5au & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=25;break;}
case 0x5774c: { next=0x57750;
if(memcmp(g_rom+pc,"\x6c\x00\x00\x20",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x5776eu:next;
slot=26;break;}
case 0x57750: { next=0x57758;
if(memcmp(g_rom+pc,"\x06\x39\x00\x0a\x00\xff\x02\x22",8))return 0;
uint32_t b=0xau & 0xffu;
uint32_t a=m68k_read8(0xff0222u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff0222u,(uint8_t)(value));
slot=27;break;}
case 0x57770: { next=0x57776;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x59",6))return 0;
uint32_t value=m68k_read8(0xffd659u);
render_nz(value,1);
slot=28;break;}
case 0x57776: { next=0x5777a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5777eu:next;
slot=29;break;}
case 0x5777a: { next=0x5777e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x3e",4))return 0;
next=(1)?0x577bau:next;
slot=30;break;}
case 0x5777e: { next=0x57784;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\x25",6))return 0;
uint32_t value=m68k_read8(0xff0225u);
render_nz(value,1);
slot=31;break;}
case 0x57784: { next=0x57788;
if(memcmp(g_rom+pc,"\x67\x00\x00\x8e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57814u:next;
slot=32;break;}
case 0x57788: { next=0x5778e;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x02\x25",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff0225u,(uint8_t)(value));
slot=33;break;}
case 0x5778e: { next=0x57796;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0b\x00\xff\x02\x25",8))return 0;
uint32_t b=0xbu & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=34;break;}
case 0x57796: { next=0x57798;
if(memcmp(g_rom+pc,"\x67\xf0",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57788u:next;
slot=35;break;}
case 0x57798: { next=0x577a0;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0e\x00\xff\x02\x25",8))return 0;
uint32_t b=0xeu & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=36;break;}
case 0x577a0: { next=0x577a2;
if(memcmp(g_rom+pc,"\x67\xe6",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57788u:next;
slot=37;break;}
case 0x577a2: { next=0x577aa;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x16\x00\xff\x02\x25",8))return 0;
uint32_t b=0x16u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=38;break;}
case 0x577aa: { next=0x577ac;
if(memcmp(g_rom+pc,"\x67\xdc",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57788u:next;
slot=39;break;}
case 0x577ac: { next=0x577b4;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x15\x00\xff\x02\x25",8))return 0;
uint32_t b=0x15u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=40;break;}
case 0x577b4: { next=0x577b6;
if(memcmp(g_rom+pc,"\x67\xd2",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57788u:next;
slot=41;break;}
case 0x577b6: { next=0x577ba;
if(memcmp(g_rom+pc,"\x60\x00\x00\x40",4))return 0;
next=(1)?0x577f8u:next;
slot=42;break;}
case 0x577ba: { next=0x577c2;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x18\x00\xff\x02\x25",8))return 0;
uint32_t b=0x18u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=43;break;}
case 0x577c2: { next=0x577c6;
if(memcmp(g_rom+pc,"\x67\x00\x00\x50",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57814u:next;
slot=44;break;}
case 0x577c6: { next=0x577cc;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x25",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff0225u,(uint8_t)(value));
slot=45;break;}
case 0x577cc: { next=0x577d4;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0b\x00\xff\x02\x25",8))return 0;
uint32_t b=0xbu & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=46;break;}
case 0x577d4: { next=0x577d6;
if(memcmp(g_rom+pc,"\x67\xf0",2))return 0;
next=((g_cpu.SR&4)!=0)?0x577c6u:next;
slot=47;break;}
case 0x577d6: { next=0x577de;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0e\x00\xff\x02\x25",8))return 0;
uint32_t b=0xeu & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=48;break;}
case 0x577de: { next=0x577e0;
if(memcmp(g_rom+pc,"\x67\xe6",2))return 0;
next=((g_cpu.SR&4)!=0)?0x577c6u:next;
slot=49;break;}
case 0x577e0: { next=0x577e8;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x16\x00\xff\x02\x25",8))return 0;
uint32_t b=0x16u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=50;break;}
case 0x577e8: { next=0x577ea;
if(memcmp(g_rom+pc,"\x67\xdc",2))return 0;
next=((g_cpu.SR&4)!=0)?0x577c6u:next;
slot=51;break;}
case 0x577ea: { next=0x577f2;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x15\x00\xff\x02\x25",8))return 0;
uint32_t b=0x15u & 0xffu;
uint32_t a=m68k_read8(0xff0225u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=52;break;}
case 0x577f2: { next=0x577f4;
if(memcmp(g_rom+pc,"\x67\xd2",2))return 0;
next=((g_cpu.SR&4)!=0)?0x577c6u:next;
slot=53;break;}
case 0x577f4: { next=0x577f8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x577f8u:next;
slot=54;break;}
case 0x57d1c: { next=0x57d22;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x59",6))return 0;
uint32_t value=m68k_read8(0xffd659u);
render_nz(value,1);
slot=55;break;}
case 0x57d22: { next=0x57d26;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57d2au:next;
slot=56;break;}
case 0x57d26: { next=0x57d2a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x16",4))return 0;
next=(1)?0x57d3eu:next;
slot=57;break;}
case 0x57d2a: { next=0x57d30;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
render_nz(value,1);
slot=58;break;}
case 0x57d30: { next=0x57d34;
if(memcmp(g_rom+pc,"\x67\x00\x00\x3c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57d6eu:next;
slot=59;break;}
case 0x57d34: { next=0x57d3a;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\xd6\x56",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xffd656u,(uint8_t)(value));
slot=60;break;}
case 0x57d3a: { next=0x57d3e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x18",4))return 0;
next=(1)?0x57d54u:next;
slot=61;break;}
case 0x57d3e: { next=0x57d46;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x03\x00\xff\xd6\x56",8))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=62;break;}
case 0x57d46: { next=0x57d4a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x26",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57d6eu:next;
slot=63;break;}
case 0x57d4a: { next=0x57d50;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\xd6\x56",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xffd656u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xffd656u,(uint8_t)(value));
slot=64;break;}
case 0x57d50: { next=0x57d54;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x57d54u:next;
slot=65;break;}
case 0x57d70: { next=0x57d76;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x59",6))return 0;
uint32_t value=m68k_read8(0xffd659u);
render_nz(value,1);
slot=66;break;}
case 0x57d76: { next=0x57d7a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57d7eu:next;
slot=67;break;}
case 0x57d7a: { next=0x57d7e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x57d98u:next;
slot=68;break;}
case 0x57d7e: { next=0x57d84;
if(memcmp(g_rom+pc,"\x4a\x79\x00\xff\xd6\x44",6))return 0;
uint32_t value=m68k_read16(0xffd644u);
render_nz(value,2);
slot=69;break;}
case 0x57d84: { next=0x57d88;
if(memcmp(g_rom+pc,"\x67\x00\x00\x76",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57dfcu:next;
slot=70;break;}
case 0x57d88: { next=0x57d8e;
if(memcmp(g_rom+pc,"\x53\x79\x00\xff\xd6\x44",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16(0xffd644u,(uint16_t)(value));
slot=71;break;}
case 0x57d8e: { next=0x57d92;
if(memcmp(g_rom+pc,"\x61\x00\x00\x6e",4))return 0;
uint32_t target=0x57dfeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57d92u);
next=target;
slot=72;break;}
case 0x57d92: { next=0x57d94;
if(memcmp(g_rom+pc,"\x67\xf4",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57d88u:next;
slot=73;break;}
case 0x57d94: { next=0x57d98;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1a",4))return 0;
next=(1)?0x57db0u:next;
slot=74;break;}
case 0x57d98: { next=0x57da0;
if(memcmp(g_rom+pc,"\x0c\x79\x00\x13\x00\xff\xd6\x44",8))return 0;
uint32_t b=0x13u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=75;break;}
case 0x57da0: { next=0x57da4;
if(memcmp(g_rom+pc,"\x67\x00\x00\x5a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57dfcu:next;
slot=76;break;}
case 0x57da4: { next=0x57daa;
if(memcmp(g_rom+pc,"\x52\x79\x00\xff\xd6\x44",6))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xffd644u);
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
m68k_write16(0xffd644u,(uint16_t)(value));
slot=77;break;}
case 0x57daa: { next=0x57dae;
if(memcmp(g_rom+pc,"\x61\x00\x00\x52",4))return 0;
uint32_t target=0x57dfeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x57daeu);
next=target;
slot=78;break;}
case 0x57dae: { next=0x57db0;
if(memcmp(g_rom+pc,"\x67\xf4",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57da4u:next;
slot=79;break;}
case 0x57dfe: { next=0x57e04;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xd6\x44",6))return 0;
uint32_t value=m68k_read16(0xffd644u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=80;break;}
case 0x57e04: { next=0x57e06;
if(memcmp(g_rom+pc,"\xe5\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>14)&1;
uint32_t value=(a<<2)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=81;break;}
case 0x57e06: { next=0x57e0c;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x05\x7e\x12",6))return 0;
g_cpu.A[1]=0x57e12u;
slot=82;break;}
case 0x57e0c: { next=0x57e10;
if(memcmp(g_rom+pc,"\x20\x31\x00\x00",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=83;break;}
case 0x57e10: { next=0x57e12;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=84;break;}
case 0x57f7c: { next=0x57f82;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x59",6))return 0;
uint32_t value=m68k_read8(0xffd659u);
render_nz(value,1);
slot=85;break;}
case 0x57f82: { next=0x57f86;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x57f8au:next;
slot=86;break;}
case 0x57f86: { next=0x57f8a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x34",4))return 0;
next=(1)?0x57fbcu:next;
slot=87;break;}
case 0x57f8a: { next=0x57f90;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x02\x24",6))return 0;
uint32_t value=m68k_read8(0xff0224u);
render_nz(value,1);
slot=88;break;}
case 0x57f90: { next=0x57f94;
if(memcmp(g_rom+pc,"\x67\x00\x00\x78",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5800au:next;
slot=89;break;}
case 0x57f94: { next=0x57f9a;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x02\x24",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff0224u,(uint8_t)(value));
slot=90;break;}
case 0x57f9a: { next=0x57fa2;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0b\x00\xff\x02\x24",8))return 0;
uint32_t b=0xbu & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=91;break;}
case 0x57fa2: { next=0x57fa4;
if(memcmp(g_rom+pc,"\x67\xf0",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57f94u:next;
slot=92;break;}
case 0x57fa4: { next=0x57fac;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x16\x00\xff\x02\x24",8))return 0;
uint32_t b=0x16u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=93;break;}
case 0x57fac: { next=0x57fae;
if(memcmp(g_rom+pc,"\x67\xe6",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57f94u:next;
slot=94;break;}
case 0x57fae: { next=0x57fb6;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x15\x00\xff\x02\x24",8))return 0;
uint32_t b=0x15u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=95;break;}
case 0x57fb6: { next=0x57fb8;
if(memcmp(g_rom+pc,"\x67\xdc",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57f94u:next;
slot=96;break;}
case 0x57fb8: { next=0x57fbc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x36",4))return 0;
next=(1)?0x57ff0u:next;
slot=97;break;}
case 0x57fbc: { next=0x57fc4;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x18\x00\xff\x02\x24",8))return 0;
uint32_t b=0x18u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=98;break;}
case 0x57fc4: { next=0x57fc8;
if(memcmp(g_rom+pc,"\x67\x00\x00\x44",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5800au:next;
slot=99;break;}
case 0x57fc8: { next=0x57fce;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x02\x24",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff0224u,(uint8_t)(value));
slot=100;break;}
case 0x57fce: { next=0x57fd6;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x0b\x00\xff\x02\x24",8))return 0;
uint32_t b=0xbu & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=101;break;}
case 0x57fd6: { next=0x57fd8;
if(memcmp(g_rom+pc,"\x67\xf0",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57fc8u:next;
slot=102;break;}
case 0x57fd8: { next=0x57fe0;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x16\x00\xff\x02\x24",8))return 0;
uint32_t b=0x16u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=103;break;}
case 0x57fe0: { next=0x57fe2;
if(memcmp(g_rom+pc,"\x67\xe6",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57fc8u:next;
slot=104;break;}
case 0x57fe2: { next=0x57fea;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x15\x00\xff\x02\x24",8))return 0;
uint32_t b=0x15u & 0xffu;
uint32_t a=m68k_read8(0xff0224u);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=105;break;}
case 0x57fea: { next=0x57fec;
if(memcmp(g_rom+pc,"\x67\xdc",2))return 0;
next=((g_cpu.SR&4)!=0)?0x57fc8u:next;
slot=106;break;}
case 0x57fec: { next=0x57ff0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x57ff0u:next;
slot=107;break;}
case 0x58648: { next=0x5864e;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
render_nz(value,1);
slot=108;break;}
case 0x5864e: { next=0x58652;
if(memcmp(g_rom+pc,"\x67\x00\x00\x06",4))return 0;
next=((g_cpu.SR&4)!=0)?0x58656u:next;
slot=109;break;}
case 0x58652: { next=0x58656;
if(memcmp(g_rom+pc,"\x60\x00\x00\x16",4))return 0;
next=(1)?0x5866au:next;
slot=110;break;}
case 0x58656: { next=0x5865c;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x00\x1d",6))return 0;
uint32_t value=m68k_read8(0xff001du);
render_nz(value,1);
slot=111;break;}
case 0x5865c: { next=0x58660;
if(memcmp(g_rom+pc,"\x67\x00\x00\x40",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5869eu:next;
slot=112;break;}
case 0x58660: { next=0x58666;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x00\x1d",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff001du);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff001du,(uint8_t)(value));
slot=113;break;}
case 0x58666: { next=0x5866a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x18",4))return 0;
next=(1)?0x58680u:next;
slot=114;break;}
case 0x5866a: { next=0x58672;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x05\x00\xff\x00\x1d",8))return 0;
uint32_t b=0x5u & 0xffu;
uint32_t a=m68k_read8(0xff001du);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=115;break;}
case 0x58672: { next=0x58676;
if(memcmp(g_rom+pc,"\x67\x00\x00\x2a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5869eu:next;
slot=116;break;}
case 0x58676: { next=0x5867c;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x00\x1d",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff001du);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff001du,(uint8_t)(value));
slot=117;break;}
case 0x5867c: { next=0x58680;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x58680u:next;
slot=118;break;}
case 0x586e4: { next=0x586ec;
if(memcmp(g_rom+pc,"\x0a\x39\x00\x01\x00\xff\x00\x1e",8))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff001eu);
uint32_t value=a^b;
m68k_write8(0xff001eu,(uint8_t)(value));
render_nz(value,1);
slot=119;break;}
case 0x586ec: { next=0x586f2;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x00\x1f",6))return 0;
uint32_t value=m68k_read8(0xff001fu);
render_nz(value,1);
slot=120;break;}
case 0x586f2: { next=0x586f6;
if(memcmp(g_rom+pc,"\x67\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x58710u:next;
slot=121;break;}
case 0x586f6: { next=0x586fc;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x00\x1f",6))return 0;
m68k_write8(0xff001fu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=122;break;}
case 0x586fc: { next=0x58704;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=123;break;}
case 0x58704: { next=0x58708;
if(memcmp(g_rom+pc,"\x61\x00\x00\x54",4))return 0;
uint32_t target=0x5875au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58708u);
next=target;
slot=124;break;}
case 0x58708: { next=0x58710;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=125;break;}
case 0x5872e: { next=0x58736;
if(memcmp(g_rom+pc,"\x0a\x39\x00\x01\x00\xff\x00\x1f",8))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff001fu);
uint32_t value=a^b;
m68k_write8(0xff001fu,(uint8_t)(value));
render_nz(value,1);
slot=126;break;}
case 0x58736: { next=0x5873c;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\x00\x1e",6))return 0;
uint32_t value=m68k_read8(0xff001eu);
render_nz(value,1);
slot=127;break;}
case 0x5873c: { next=0x58740;
if(memcmp(g_rom+pc,"\x67\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5875au:next;
slot=128;break;}
case 0x58740: { next=0x58746;
if(memcmp(g_rom+pc,"\x42\x39\x00\xff\x00\x1e",6))return 0;
m68k_write8(0xff001eu,(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=129;break;}
case 0x58746: { next=0x5874e;
if(memcmp(g_rom+pc,"\x08\xf9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value|mask));
slot=130;break;}
case 0x5874e: { next=0x58752;
if(memcmp(g_rom+pc,"\x61\x00\xff\xc0",4))return 0;
uint32_t target=0x58710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x58752u);
next=target;
slot=131;break;}
case 0x58752: { next=0x5875a;
if(memcmp(g_rom+pc,"\x08\xb9\x00\x02\x00\xff\xd6\x5a",8))return 0;
uint32_t mask=1u<<2;
uint32_t location=0xffd65au;
uint32_t value=m68k_read8(location);
g_cpu.SR=(g_cpu.SR&~4u)|((value&mask)?0:4);
m68k_write8(location,(uint8_t)(value&~mask));
slot=132;break;}
case 0x5dc66: { next=0x5dc6e;
if(memcmp(g_rom+pc,"\x0a\x79\x00\x01\x00\xff\x00\x1a",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff001au);
uint32_t value=a^b;
m68k_write16(0xff001au,(uint16_t)(value));
render_nz(value,2);
slot=133;break;}
case 0x5dc6e: { next=0x5dc74;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dc74u);
next=target;
slot=134;break;}
case 0x5dd1a: { next=0x5dd22;
if(memcmp(g_rom+pc,"\x0a\x79\x00\x01\x00\xff\x00\x18",8))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16(0xff0018u);
uint32_t value=a^b;
m68k_write16(0xff0018u,(uint16_t)(value));
render_nz(value,2);
slot=135;break;}
case 0x5dd22: { next=0x5dd28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5dd28u);
next=target;
slot=136;break;}
case 0x5ddce: { next=0x5ddd2;
if(memcmp(g_rom+pc,"\x30\x3c\x00\x12",4))return 0;
uint32_t value=0x12u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=137;break;}
case 0x5ddd2: { next=0x5ddd6;
if(memcmp(g_rom+pc,"\x32\x3c\x00\x0b",4))return 0;
uint32_t value=0xbu & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=138;break;}
case 0x5ddd6: { next=0x5ddda;
if(memcmp(g_rom+pc,"\x34\x3c\x00\x09",4))return 0;
uint32_t value=0x9u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=139;break;}
case 0x5ddda: { next=0x5ddde;
if(memcmp(g_rom+pc,"\x36\x3c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=140;break;}
case 0x5ddde: { next=0x5dde4;
if(memcmp(g_rom+pc,"\x20\x7c\x00\xff\x04\x94",6))return 0;
uint32_t value=0xff0494u & 0xffffffffu;
g_cpu.A[0]=value;
slot=141;break;}
case 0x5dde4: { next=0x5ddea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf6\xd6",6))return 0;
uint32_t target=0x5f6d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5ddeau);
next=target;
slot=142;break;}
case 0x5ddea: { next=0x5ddf0;
if(memcmp(g_rom+pc,"\x4a\x39\x00\xff\xd6\x56",6))return 0;
uint32_t value=m68k_read8(0xffd656u);
render_nz(value,1);
slot=143;break;}
case 0x5ddf0: { next=0x5ddf4;
if(memcmp(g_rom+pc,"\x67\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5de0eu:next;
slot=144;break;}
case 0x5ddf4: { next=0x5ddf8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x5ddf8u:next;
slot=145;break;}
case 0x5ddf8: { next=0x5de00;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x04\x00\xff\x00\x1c",8))return 0;
uint32_t b=0x4u & 0xffu;
uint32_t a=m68k_read8(0xff001cu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=146;break;}
case 0x5de00: { next=0x5de04;
if(memcmp(g_rom+pc,"\x67\x00\x00\x94",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5de96u:next;
slot=147;break;}
case 0x5de04: { next=0x5de0a;
if(memcmp(g_rom+pc,"\x52\x39\x00\xff\x00\x1c",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff001cu);
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
m68k_write8(0xff001cu,(uint8_t)(value));
slot=148;break;}
case 0x5de0a: { next=0x5de0e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x18",4))return 0;
next=(1)?0x5de24u:next;
slot=149;break;}
case 0x5de0e: { next=0x5de16;
if(memcmp(g_rom+pc,"\x0c\x39\x00\x00\x00\xff\x00\x1c",8))return 0;
uint32_t b=0x0u & 0xffu;
uint32_t a=m68k_read8(0xff001cu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=150;break;}
case 0x5de16: { next=0x5de1a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x7e",4))return 0;
next=((g_cpu.SR&4)!=0)?0x5de96u:next;
slot=151;break;}
case 0x5de1a: { next=0x5de20;
if(memcmp(g_rom+pc,"\x53\x39\x00\xff\x00\x1c",6))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=m68k_read8(0xff001cu);
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
m68k_write8(0xff001cu,(uint8_t)(value));
slot=152;break;}
case 0x5de20: { next=0x5de24;
if(memcmp(g_rom+pc,"\x60\x00\x00\x02",4))return 0;
next=(1)?0x5de24u:next;
slot=153;break;}
case 0x5de24: { next=0x5de2a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x05\xf7\xec",6))return 0;
uint32_t target=0x5f7ecu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5de2au);
next=target;
slot=154;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions68_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions68_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions68_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
