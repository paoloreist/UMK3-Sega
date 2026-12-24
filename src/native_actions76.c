/* AUTO-GENERATED static C. See generate_actions76.py and ACTION76_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions76_instructions;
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

static const unsigned pcs[]={0x185b8,0x253dc,0x2cb2c,0x2cb2e,0x2cb30,0x2cb36,0x2cb40,0x2cb46,0x2cb4a,0x2cb4c,0x2cb50,0x2cb56,0x2cb58,0x2cb5c,0x2cb5e,0x2cb62,0x2cb64,0x2cb66,0x2cb68,0x2cb6e,0x2cb74,0x2cb76,0x2cb7a,0x2cb7e,0x2cb80,0x2cb86,0x2ce1c,0x2ce20,0x2ce22,0x2ce26,0x2ce28,0x2ce2c,0x2ce30,0x2ce32,0x2ce34,0x2ce3a,0x2ce3e,0x2ce40,0x2ce44,0x2ceee,0x2cef0,0x2cef4,0x2cef8,0x2cefc,0x2cefe,0x2cf04,0x2cf08,0x2cf0a,0x2cf0c,0x2cf12,0x2cf16,0x2cf18,0x2cf1a,0x2cf1e,0x2cf22,0x2cf28,0x2cf32,0x2cf38,0x2cf3e,0x2cf42,0x2cf44,0x2cf4a,0x2cf4c,0x2cf50,0x2cf52,0x2cf56,0x2cf5a,0x2cf60,0x2cf64,0x2cf66,0x2cf6a,0x2cf70,0x2cf76,0x2cf78,0x2cf7e,0x2cf82,0x2cf84,0x2cf86,0x2cf88,0x2cf8a,0x2cf8c,0x2cf92,0x2cf94,0x2cf9a,0x2cf9e,0x2d064,0x2d066,0x2d06a,0x2d06c,0x2d06e,0x2d072,0x2d074,0x2d078,0x2d07a,0x2d080,0x2d084,0x2d08a,0x2d08c,0x2d092,0x2d094,0x2da3c,0x2da40,0x2da44,0x2da48,0x2da4a,0x32f24,0x32f2a,0x32f2e,0x32f30,0x32f34,0x32f38,0x32f3a,0x32f3c,0x32f3e,0x32f44,0x32f46,0x32f48,0x50b50,0x50b54,0x50b58,0x50b5c,0x50b62,0x50b64,0x50b6a,0x50b6e,0x50b70,0x50b74,0x50b7c,0x50b7e,0x50b82,0x50b84,0x50b88};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions76_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x185b8:return 2;case 0x2cb30:return 2;case 0x2cb58:return 2;case 0x2cb68:return 2;case 0x2cb76:return 2;case 0x2cb7a:return 2;case 0x2cb80:return 2;case 0x2ce34:return 2;case 0x2ce3e:return 3;case 0x2ce44:return 3;case 0x2cef0:return 2;case 0x2cefe:return 2;case 0x2cf12:return 2;case 0x2cf1a:return 2;case 0x2cf22:return 2;case 0x2cf32:return 2;case 0x2cf3e:return 2;case 0x2cf4c:return 2;case 0x2cf78:return 2;case 0x2cf9a:return 2;case 0x2cf9e:return 3;case 0x2d066:return 2;case 0x2d074:return 2;case 0x2d07a:return 2;case 0x2d08c:return 2;case 0x32f30:return 2;case 0x32f48:return 2;case 0x50b88:return 3;default:return 0;}}
int umk3_native_actions76_step(unsigned pc){if(pc<0x185b8||pc>0x50b88)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x185b8: { next=0x185bc;
if(memcmp(g_rom+pc,"\x4e\xba\x02\x58",4))return 0;
uint32_t target=0x18812u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x185bcu);
next=target;
slot=0;break;}
case 0x253dc: { next=0x253e0;
if(memcmp(g_rom+pc,"\x60\x00\x1a\x4e",4))return 0;
next=(1)?0x26e2cu:next;
slot=1;break;}
case 0x2cb2c: { next=0x2cb2e;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=2;break;}
case 0x2cb2e: { next=0x2cb30;
if(memcmp(g_rom+pc,"\x72\x09",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x9;
render_nz(g_cpu.D[1],4);
slot=3;break;}
case 0x2cb30: { next=0x2cb36;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cb36u);
next=target;
slot=4;break;}
case 0x2cb36: { next=0x2cb40;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xcf\x08\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2cf08u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=5;break;}
case 0x2cb40: { next=0x2cb46;
if(memcmp(g_rom+pc,"\x29\x39\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32(0xffc4a0u);
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=6;break;}
case 0x2cb46: { next=0x2cb4a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2cb56u;
slot=7;break;}
case 0x2cb4a: { next=0x2cb4c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=8;break;}
case 0x2cb4c: { next=0x2cb50;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=9;break;}
case 0x2cb50: { next=0x2cb56;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd0\x64",6))return 0;
next=0x2d064u;
slot=10;break;}
case 0x2cb56: { next=0x2cb58;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=11;break;}
case 0x2cb58: { next=0x2cb5c;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xba",4))return 0;
uint32_t target=0x2da14u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cb5cu);
next=target;
slot=12;break;}
case 0x2cb5c: { next=0x2cb5e;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=13;break;}
case 0x2cb5e: { next=0x2cb62;
if(memcmp(g_rom+pc,"\x25\x40\x00\x18",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (24)),(uint32_t)(value));
render_nz(value,4);
slot=14;break;}
case 0x2cb62: { next=0x2cb64;
if(memcmp(g_rom+pc,"\x2a\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=15;break;}
case 0x2cb64: { next=0x2cb66;
if(memcmp(g_rom+pc,"\x70\x07",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[0],4);
slot=16;break;}
case 0x2cb66: { next=0x2cb68;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=17;break;}
case 0x2cb68: { next=0x2cb6e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cb6eu);
next=target;
slot=18;break;}
case 0x2cb6e: { next=0x2cb74;
if(memcmp(g_rom+pc,"\x23\xdc\x00\xff\xc4\xa0",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=19;break;}
case 0x2cb74: { next=0x2cb76;
if(memcmp(g_rom+pc,"\x26\x48",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[3]=value;
slot=20;break;}
case 0x2cb76: { next=0x2cb7a;
if(memcmp(g_rom+pc,"\x61\x00\x0d\x8c",4))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cb7au);
next=target;
slot=21;break;}
case 0x2cb7a: { next=0x2cb7e;
if(memcmp(g_rom+pc,"\x61\x00\x0e\xde",4))return 0;
uint32_t target=0x2da5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cb7eu);
next=target;
slot=22;break;}
case 0x2cb7e: { next=0x2cb80;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=23;break;}
case 0x2cb80: { next=0x2cb86;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cb86u);
next=target;
slot=24;break;}
case 0x2cb86: { next=0x2cb8a;
if(memcmp(g_rom+pc,"\x60\x00\x05\x02",4))return 0;
next=(1)?0x2d08au:next;
slot=25;break;}
case 0x2ce1c: { next=0x2ce20;
if(memcmp(g_rom+pc,"\x30\x2d\x00\x4e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (78)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=26;break;}
case 0x2ce20: { next=0x2ce22;
if(memcmp(g_rom+pc,"\x52\x40",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=27;break;}
case 0x2ce22: { next=0x2ce26;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x06",4))return 0;
uint32_t b=0x6u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=28;break;}
case 0x2ce26: { next=0x2ce28;
if(memcmp(g_rom+pc,"\x65\x18",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2ce40u:next;
slot=29;break;}
case 0x2ce28: { next=0x2ce2c;
if(memcmp(g_rom+pc,"\x42\x6d\x00\x4e",4))return 0;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=30;break;}
case 0x2ce2c: { next=0x2ce30;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x10",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[3]);
g_cpu.A[7]=base;
slot=31;break;}
case 0x2ce30: { next=0x2ce32;
if(memcmp(g_rom+pc,"\x26\x43",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
g_cpu.A[3]=value;
slot=32;break;}
case 0x2ce32: { next=0x2ce34;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=33;break;}
case 0x2ce34: { next=0x2ce3a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ce3au);
next=target;
slot=34;break;}
case 0x2ce3a: { next=0x2ce3e;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=35;break;}
case 0x2ce3e: { next=0x2ce40;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=36;break;}
case 0x2ce40: { next=0x2ce44;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(value));
render_nz(value,2);
slot=37;break;}
case 0x2ce44: { next=0x2ce46;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=38;break;}
case 0x2ceee: { next=0x2cef0;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=39;break;}
case 0x2cef0: { next=0x2cef4;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x96",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cef4u);
next=target;
slot=40;break;}
case 0x2cef4: { next=0x2cef8;
if(memcmp(g_rom+pc,"\x34\x68\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=41;break;}
case 0x2cef8: { next=0x2cefc;
if(memcmp(g_rom+pc,"\x36\x68\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=42;break;}
case 0x2cefc: { next=0x2cefe;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=43;break;}
case 0x2cefe: { next=0x2cf04;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf04u);
next=target;
slot=44;break;}
case 0x2cf04: { next=0x2cf08;
if(memcmp(g_rom+pc,"\x60\x00\x09\x6a",4))return 0;
next=(1)?0x2d870u:next;
slot=45;break;}
case 0x2cf08: { next=0x2cf0a;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=46;break;}
case 0x2cf0a: { next=0x2cf0c;
if(memcmp(g_rom+pc,"\x20\x4b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.A[0]=value;
slot=47;break;}
case 0x2cf0c: { next=0x2cf12;
if(memcmp(g_rom+pc,"\x20\x3c\x07\x04\x08\x04",6))return 0;
uint32_t value=0x7040804u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=48;break;}
case 0x2cf12: { next=0x2cf16;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xd0",4))return 0;
uint32_t target=0x2d9e4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf16u);
next=target;
slot=49;break;}
case 0x2cf16: { next=0x2cf18;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=50;break;}
case 0x2cf18: { next=0x2cf1a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=51;break;}
case 0x2cf1a: { next=0x2cf1e;
if(memcmp(g_rom+pc,"\x61\x00\x0b\x6c",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf1eu);
next=target;
slot=52;break;}
case 0x2cf1e: { next=0x2cf22;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x42",4))return 0;
uint32_t value=0x42u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=53;break;}
case 0x2cf22: { next=0x2cf28;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf28u);
next=target;
slot=54;break;}
case 0x2cf28: { next=0x2cf32;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x04\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=55;break;}
case 0x2cf32: { next=0x2cf38;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xe8",6))return 0;
uint32_t target=0x1bce8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf38u);
next=target;
slot=56;break;}
case 0x2cf38: { next=0x2cf3e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x07\x00\x00",6))return 0;
uint32_t value=0x70000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=57;break;}
case 0x2cf3e: { next=0x2cf42;
if(memcmp(g_rom+pc,"\x61\x00\x0a\xfc",4))return 0;
uint32_t target=0x2da3cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf42u);
next=target;
slot=58;break;}
case 0x2cf42: { next=0x2cf44;
if(memcmp(g_rom+pc,"\x65\x06",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2cf4au:next;
slot=59;break;}
case 0x2cf44: { next=0x2cf4a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x04\x00\x00",6))return 0;
uint32_t value=0x40000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=60;break;}
case 0x2cf4a: { next=0x2cf4c;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=61;break;}
case 0x2cf4c: { next=0x2cf50;
if(memcmp(g_rom+pc,"\x61\x00\x09\x78",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf50u);
next=target;
slot=62;break;}
case 0x2cf50: { next=0x2cf52;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=63;break;}
case 0x2cf52: { next=0x2cf56;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x4e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (78)),(uint16_t)(value));
render_nz(value,2);
slot=64;break;}
case 0x2cf56: { next=0x2cf5a;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x12",4))return 0;
uint32_t value=0x12u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=65;break;}
case 0x2cf5a: { next=0x2cf60;
if(memcmp(g_rom+pc,"\x2c\x3c\x00\x02\xcf\x76",6))return 0;
uint32_t value=0x2cf76u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=66;break;}
case 0x2cf60: { next=0x2cf64;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2cf70u;
slot=67;break;}
case 0x2cf64: { next=0x2cf66;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=68;break;}
case 0x2cf66: { next=0x2cf6a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=69;break;}
case 0x2cf6a: { next=0x2cf70;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x50",6))return 0;
next=0x2d750u;
slot=70;break;}
case 0x2cf70: { next=0x2cf76;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xce\xee",6))return 0;
next=0x2ceeeu;
slot=71;break;}
case 0x2cf76: { next=0x2cf78;
if(memcmp(g_rom+pc,"\x76\x03",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[3],4);
slot=72;break;}
case 0x2cf78: { next=0x2cf7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xce\x1c",6))return 0;
uint32_t target=0x2ce1cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf7eu);
next=target;
slot=73;break;}
case 0x2cf7e: { next=0x2cf82;
if(memcmp(g_rom+pc,"\x20\x28\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=74;break;}
case 0x2cf82: { next=0x2cf84;
if(memcmp(g_rom+pc,"\x22\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=75;break;}
case 0x2cf84: { next=0x2cf86;
if(memcmp(g_rom+pc,"\xe8\x81",2))return 0;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<4;step++){carry=value&1u;value=(value>>1)|(value&0x80000000u);}
g_cpu.D[1]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=76;break;}
case 0x2cf86: { next=0x2cf88;
if(memcmp(g_rom+pc,"\xd0\x81",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=77;break;}
case 0x2cf88: { next=0x2cf8a;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x2cf8cu:next;
slot=78;break;}
case 0x2cf8a: { next=0x2cf8c;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=79;break;}
case 0x2cf8c: { next=0x2cf92;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x0e\x00\x00",6))return 0;
uint32_t b=0xe0000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=80;break;}
case 0x2cf92: { next=0x2cf94;
if(memcmp(g_rom+pc,"\x63\x06",2))return 0;
next=((g_cpu.SR&5)!=0)?0x2cf9au:next;
slot=81;break;}
case 0x2cf94: { next=0x2cf9a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x0e\x00\x00",6))return 0;
uint32_t value=0xe0000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=82;break;}
case 0x2cf9a: { next=0x2cf9e;
if(memcmp(g_rom+pc,"\x61\x00\x09\x2a",4))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2cf9eu);
next=target;
slot=83;break;}
case 0x2cf9e: { next=0x2cfa0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=84;break;}
case 0x2d064: { next=0x2d066;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=85;break;}
case 0x2d066: { next=0x2d06a;
if(memcmp(g_rom+pc,"\x61\x00\x09\xd4",4))return 0;
uint32_t target=0x2da3cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d06au);
next=target;
slot=86;break;}
case 0x2d06a: { next=0x2d06c;
if(memcmp(g_rom+pc,"\x65\x02",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2d06eu:next;
slot=87;break;}
case 0x2d06c: { next=0x2d06e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=88;break;}
case 0x2d06e: { next=0x2d072;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=89;break;}
case 0x2d072: { next=0x2d074;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=90;break;}
case 0x2d074: { next=0x2d078;
if(memcmp(g_rom+pc,"\x61\x00\x0a\x12",4))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d078u);
next=target;
slot=91;break;}
case 0x2d078: { next=0x2d07a;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=92;break;}
case 0x2d07a: { next=0x2d080;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d080u);
next=target;
slot=93;break;}
case 0x2d080: { next=0x2d084;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=94;break;}
case 0x2d084: { next=0x2d08a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=95;break;}
case 0x2d08a: { next=0x2d08c;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=96;break;}
case 0x2d08c: { next=0x2d092;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2d092u);
next=target;
slot=97;break;}
case 0x2d092: { next=0x2d094;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=98;break;}
case 0x2d094: { next=0x2d09a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x3a",6))return 0;
next=0x1c03au;
slot=99;break;}
case 0x2da3c: { next=0x2da40;
if(memcmp(g_rom+pc,"\x2e\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[7]=value;
render_nz(value,4);
slot=100;break;}
case 0x2da40: { next=0x2da44;
if(memcmp(g_rom+pc,"\x3e\x36\x78\x42",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (66)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=101;break;}
case 0x2da44: { next=0x2da48;
if(memcmp(g_rom+pc,"\x08\x07\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[7] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=102;break;}
case 0x2da48: { next=0x2da4a;
if(memcmp(g_rom+pc,"\x66\x02",2))return 0;
next=((g_cpu.SR&4)==0)?0x2da4cu:next;
slot=103;break;}
case 0x2da4a: { next=0x2da4c;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x2da52u:next;
slot=104;break;}
case 0x32f24: { next=0x32f2a;
if(memcmp(g_rom+pc,"\x3b\x7c\x01\x00\x00\x04",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (4)),(uint16_t)(value));
render_nz(value,2);
slot=105;break;}
case 0x32f2a: { next=0x32f2e;
if(memcmp(g_rom+pc,"\x3f\x28\x00\x22",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (34)));
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=106;break;}
case 0x32f2e: { next=0x32f30;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=107;break;}
case 0x32f30: { next=0x32f34;
if(memcmp(g_rom+pc,"\x61\x00\x00\x8e",4))return 0;
uint32_t target=0x32fc0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32f34u);
next=target;
slot=108;break;}
case 0x32f34: { next=0x32f38;
if(memcmp(g_rom+pc,"\x31\x5f\x00\x22",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=109;break;}
case 0x32f38: { next=0x32f3a;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=110;break;}
case 0x32f3a: { next=0x32f3c;
if(memcmp(g_rom+pc,"\xe5\x87",2))return 0;
uint32_t a=g_cpu.D[7] & 0xffffffffu;
uint32_t value=a,carry=0,overflow=0;
for(unsigned step=0;step<2;step++){carry=(value>>31)&1u;uint32_t old=value;value=(value<<1)&0xffffffffu;overflow|=((old^value)&0x80000000u)!=0;}
g_cpu.D[7]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0)|(overflow?2:0);
slot=111;break;}
case 0x32f3c: { next=0x32f3e;
if(memcmp(g_rom+pc,"\x26\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[3]=value;
slot=112;break;}
case 0x32f3e: { next=0x32f44;
if(memcmp(g_rom+pc,"\xd7\xfc\x00\x03\x30\x04",6))return 0;
uint32_t value=0x33004u & 0xffffffffu;
g_cpu.A[3]+=value;
slot=113;break;}
case 0x32f44: { next=0x32f46;
if(memcmp(g_rom+pc,"\x30\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=114;break;}
case 0x32f46: { next=0x32f48;
if(memcmp(g_rom+pc,"\x32\x1b",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[3] + (0)));
g_cpu.A[3]+=2;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=115;break;}
case 0x32f48: { next=0x32f4e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x32f4eu);
next=target;
slot=116;break;}
case 0x50b50: { next=0x50b54;
if(memcmp(g_rom+pc,"\x53\x68\x00\x0c",4))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (12)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
m68k_write16((uint32_t)(g_cpu.A[0] + (12)),(uint16_t)(value));
slot=117;break;}
case 0x50b54: { next=0x50b58;
if(memcmp(g_rom+pc,"\x20\x28\x00\x10",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=118;break;}
case 0x50b58: { next=0x50b5c;
if(memcmp(g_rom+pc,"\xd0\xa8\x00\x08",4))return 0;
uint32_t b=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=119;break;}
case 0x50b5c: { next=0x50b62;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x30\x00\x00",6))return 0;
uint32_t b=0x300000u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=120;break;}
case 0x50b62: { next=0x50b64;
if(memcmp(g_rom+pc,"\x6d\x06",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x50b6au:next;
slot=121;break;}
case 0x50b64: { next=0x50b6a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x30\x00\x00",6))return 0;
uint32_t value=0x300000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=122;break;}
case 0x50b6a: { next=0x50b6e;
if(memcmp(g_rom+pc,"\x21\x40\x00\x10",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (16)),(uint32_t)(value));
render_nz(value,4);
slot=123;break;}
case 0x50b6e: { next=0x50b70;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=124;break;}
case 0x50b70: { next=0x50b74;
if(memcmp(g_rom+pc,"\x31\x40\x00\x2e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (46)),(uint16_t)(value));
render_nz(value,2);
slot=125;break;}
case 0x50b74: { next=0x50b7c;
if(memcmp(g_rom+pc,"\x04\xa8\x00\x00\x18\x00\x00\x08",8))return 0;
uint32_t b=0x1800u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(value));
slot=126;break;}
case 0x50b7c: { next=0x50b7e;
if(memcmp(g_rom+pc,"\x6a\x0a",2))return 0;
next=((g_cpu.SR&8)==0)?0x50b88u:next;
slot=127;break;}
case 0x50b7e: { next=0x50b82;
if(memcmp(g_rom+pc,"\x4a\x68\x00\x0c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (12)));
render_nz(value,2);
slot=128;break;}
case 0x50b82: { next=0x50b84;
if(memcmp(g_rom+pc,"\x6b\x04",2))return 0;
next=((g_cpu.SR&8)!=0)?0x50b88u:next;
slot=129;break;}
case 0x50b84: { next=0x50b88;
if(memcmp(g_rom+pc,"\x42\xa8\x00\x08",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (8)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=130;break;}
case 0x50b88: { next=0x50b8a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=131;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions76_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions76_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions76_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
