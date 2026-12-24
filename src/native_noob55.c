/* AUTO-GENERATED static C. See generate_noob55.py and NOOB55_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_noob55_instructions;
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

static const unsigned pcs[]={0x1b2a0,0x1b2a2,0x1b2a4,0x1b2aa,0x1b2ae,0x1b2b4,0x1b2ec,0x1b2f2,0x1b2f4,0x1b2f6,0x1b2fa,0x1b2fc,0x1b300,0x1b304,0x1b308,0x1b30a,0x1b30e,0x1b314,0x1b316,0x1b318,0x1b31a,0x1b320,0x1b398,0x1b39e,0x1b3a4,0x1b3aa,0x1b3b0,0x1b3b6,0x1b3bc,0x1b3c2,0x1cf14,0x1cf1a,0x1cf20,0x1cf24,0x1cf28,0x1cf32,0x1e6e8,0x28b0c,0x28b10,0x28b14,0x2db40,0x2db46,0x2db4c,0x2db4e,0x2db54,0x2db5a,0x2db5e,0x2db64,0x2db6a,0x2db6c,0x2db72,0x2db7a,0x2db82,0x2db84,0x2db8a,0x2db90,0x2db96,0x2db9a,0x2db9e,0x2dba0,0x2dba4,0x2dbaa,0x2dbac,0x2dbb2,0x2dbb8,0x2dbbc,0x2dbc0,0x2dbc8,0x2dbd0,0x2dbd2,0x2dbd8,0x2dbdc,0x2dbe0,0x2dbe4,0x2dbe6,0x2dbea,0x2dbee,0x2dbf4,0x2dbf6,0x2dbfa,0x2dbfe,0x2dc00,0x2dc04,0x2dc0a,0x2dc10,0x2dc16,0x2dc1c,0x2dc1e,0x2dc24,0x2dc28,0x2dc2c,0x2dc32,0x2dc36,0x2dc38,0x2dc3e,0x2dc42,0x2dc48,0x2dc4c,0x2dc50,0x2dc54,0x2dc6a,0x2dc70,0x2dc76,0x2dc7a,0x2dc80,0x2dc84,0x2dc88,0x2dc8c,0x2dc90,0x2dc92,0x2dc96,0x2dc9a,0x2dca0,0x2dca4,0x2dca8,0x2dcac,0x2dcb0,0x2dcb4,0x2dcba,0x2dcbe,0x2dcc2,0x2dcc6,0x2dccc,0x2dcce,0x2dcd2,0x2dcd4,0x2dcd8,0x2dcde,0x2dce4,0x2dce6,0x2dcec,0x2dcf2,0x2dcf4,0x2dcfa,0x2dd00,0x2dd04,0x2dd08,0x2dd0a,0x2dd10,0x2dd16,0x2dd1a,0x2dd1e,0x2dd24,0x2dd2a,0x2dd2e,0x2dd32,0x2dd34,0x2dd38,0x2dd3a,0x2dd3e,0x2dd42,0x2dd46,0x2dd4a,0x2dd4e,0x2dd52,0x2dd56,0x2dd5a,0x2dd5c,0x2dd62,0x2dd68,0x2dd6e,0x2dd74,0x2dd78,0x2dd7c,0x2dd7e,0x2dd82,0x2dd88,0x2dd92,0x2dd98,0x2dd9e,0x2dda4,0x2dda6,0x2dda8,0x2ddae,0x2ddb0,0x2ddb4,0x2ddba,0x2ddbe,0x2ddc4,0x2ddca,0x2ddcc,0x2ddd2,0x2ddd8,0x2ddde,0x2dde4,0x2ddea,0x2ddf0,0x2ddf6,0x2ddfc,0x2de02,0x2de08,0x2de0e,0x2de14,0x2de16,0x2de1a,0x2de1c,0x2de20,0x2fb04,0x2fb08,0x2fb0c,0x2fb10,0x2fb16,0x2fb1a,0x2fb1c,0x2fb20,0x2fb24,0x2fb26,0x2fb2c,0x2fb2e,0x2fb30,0x2fb32,0x2fb36,0x2fb38,0x2fb3a,0x2fb3c,0x2fb3e,0x2fb44,0x2fb46,0x2fb48,0x4fbac,0x4fbae,0x4fbb8,0x4fbbe,0x4fbc0,0x4fbc6,0x4fbc8,0x4fbce,0x4fbd6,0x4fbdc,0x4fbe2,0x4fbe8,0x4fbee,0x4fbf2,0x4fbf4,0x4fbfa,0x4fc00,0x4fc02,0x4fc06,0x4fc08,0x4fc0c};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_noob55_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1b2fc:return 2;case 0x1b39e:return 2;case 0x1b3a4:return 2;case 0x1b3aa:return 2;case 0x1b3b0:return 2;case 0x1b3b6:return 2;case 0x1b3bc:return 2;case 0x1cf1a:return 2;case 0x2db46:return 2;case 0x2db4e:return 2;case 0x2db54:return 2;case 0x2db5e:return 2;case 0x2db64:return 2;case 0x2db6c:return 2;case 0x2db84:return 2;case 0x2db8a:return 2;case 0x2db90:return 2;case 0x2dba4:return 2;case 0x2dbac:return 2;case 0x2dbd2:return 2;case 0x2dbee:return 2;case 0x2dc04:return 2;case 0x2dc0a:return 2;case 0x2dc16:return 2;case 0x2dc1e:return 2;case 0x2dc2c:return 2;case 0x2dc38:return 2;case 0x2dc6a:return 2;case 0x2dc70:return 2;case 0x2dc7a:return 2;case 0x2dc9a:return 2;case 0x2dcc6:return 2;case 0x2dcde:return 2;case 0x2dce6:return 2;case 0x2dcec:return 2;case 0x2dcf4:return 2;case 0x2dd0a:return 2;case 0x2dd10:return 2;case 0x2dd5c:return 2;case 0x2dd62:return 2;case 0x2dd82:return 2;case 0x2dd92:return 2;case 0x2dd98:return 2;case 0x2dd9e:return 2;case 0x2ddb4:return 2;case 0x2ddbe:return 2;case 0x2ddc4:return 2;case 0x2ddcc:return 2;case 0x2ddd2:return 2;case 0x2ddde:return 2;case 0x2ddf0:return 2;case 0x2ddf6:return 2;case 0x2ddfc:return 2;case 0x2fb3e:return 2;case 0x4fbb8:return 2;case 0x4fbbe:return 3;case 0x4fbc8:return 2;case 0x4fbf4:return 2;default:return 0;}}
int umk3_native_noob55_step(unsigned pc){if(pc<0x1b2a0||pc>0x4fc0c)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1b2a0: { next=0x1b2a2;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=0;break;}
case 0x1b2a2: { next=0x1b2a4;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=1;break;}
case 0x1b2a4: { next=0x1b2aa;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x01",6))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=2;break;}
case 0x1b2aa: { next=0x1b2ae;
if(memcmp(g_rom+pc,"\x67\x00\x00\xc4",4))return 0;
next=((g_cpu.SR&4)!=0)?0x1b370u:next;
slot=3;break;}
case 0x1b2ae: { next=0x1b2b4;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x00",6))return 0;
uint32_t b=0x0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=4;break;}
case 0x1b2b4: { next=0x1b2b8;
if(memcmp(g_rom+pc,"\x66\x00\x00\x8c",4))return 0;
next=((g_cpu.SR&4)==0)?0x1b342u:next;
slot=5;break;}
case 0x1b2ec: { next=0x1b2f2;
if(memcmp(g_rom+pc,"\x30\x39\x00\xff\xf5\x16",6))return 0;
uint32_t value=m68k_read16(0xfff516u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=6;break;}
case 0x1b2f2: { next=0x1b2f4;
if(memcmp(g_rom+pc,"\x66\x3a",2))return 0;
next=((g_cpu.SR&4)==0)?0x1b32eu:next;
slot=7;break;}
case 0x1b2f4: { next=0x1b2f6;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=8;break;}
case 0x1b2f6: { next=0x1b2fa;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x02",4))return 0;
uint32_t value=0x2u & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=9;break;}
case 0x1b2fa: { next=0x1b2fc;
if(memcmp(g_rom+pc,"\x20\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=10;break;}
case 0x1b2fc: { next=0x1b300;
if(memcmp(g_rom+pc,"\x61\x00\x00\xc6",4))return 0;
uint32_t target=0x1b3c4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b300u);
next=target;
slot=11;break;}
case 0x1b300: { next=0x1b304;
if(memcmp(g_rom+pc,"\x34\x7c\x00\x05",4))return 0;
uint32_t value=0x5u & 0xffffu;
g_cpu.A[2]=(uint32_t)(int32_t)(int16_t)value;
slot=12;break;}
case 0x1b304: { next=0x1b308;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1b314u;
slot=13;break;}
case 0x1b308: { next=0x1b30a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=14;break;}
case 0x1b30a: { next=0x1b30e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=15;break;}
case 0x1b30e: { next=0x1b314;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xb7\x7e",6))return 0;
next=0x1b77eu;
slot=16;break;}
case 0x1b314: { next=0x1b316;
if(memcmp(g_rom+pc,"\x64\x18",2))return 0;
next=((g_cpu.SR&1)==0)?0x1b32eu:next;
slot=17;break;}
case 0x1b316: { next=0x1b318;
if(memcmp(g_rom+pc,"\x42\x40",2))return 0;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=18;break;}
case 0x1b318: { next=0x1b31a;
if(memcmp(g_rom+pc,"\x48\x40",2))return 0;
uint32_t value=g_cpu.D[0];
g_cpu.D[0]=(value>>16)|(value<<16);
render_nz(g_cpu.D[0],4);
slot=19;break;}
case 0x1b31a: { next=0x1b320;
if(memcmp(g_rom+pc,"\x0c\x80\x00\x00\x00\x01",6))return 0;
uint32_t b=0x1u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=20;break;}
case 0x1b320: { next=0x1b322;
if(memcmp(g_rom+pc,"\x67\x76",2))return 0;
next=((g_cpu.SR&4)!=0)?0x1b398u:next;
slot=21;break;}
case 0x1b398: { next=0x1b39e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=22;break;}
case 0x1b39e: { next=0x1b3a4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3a4u);
next=target;
slot=23;break;}
case 0x1b3a4: { next=0x1b3aa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3aau);
next=target;
slot=24;break;}
case 0x1b3aa: { next=0x1b3b0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3b0u);
next=target;
slot=25;break;}
case 0x1b3b0: { next=0x1b3b6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3b6u);
next=target;
slot=26;break;}
case 0x1b3b6: { next=0x1b3bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3bcu);
next=target;
slot=27;break;}
case 0x1b3bc: { next=0x1b3c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xaa",6))return 0;
uint32_t target=0x1bcaau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1b3c2u);
next=target;
slot=28;break;}
case 0x1b3c2: { next=0x1b3c4;
if(memcmp(g_rom+pc,"\x60\x3c",2))return 0;
next=(1)?0x1b400u:next;
slot=29;break;}
case 0x1cf14: { next=0x1cf1a;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x1c",6))return 0;
uint32_t value=0xfff61cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=30;break;}
case 0x1cf1a: { next=0x1cf20;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x10",6))return 0;
uint32_t target=0x29710u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1cf20u);
next=target;
slot=31;break;}
case 0x1cf20: { next=0x1cf24;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x78",4))return 0;
uint32_t b=0x78u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=32;break;}
case 0x1cf24: { next=0x1cf28;
if(memcmp(g_rom+pc,"\x65\x00\x1f\xae",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1eed4u:next;
slot=33;break;}
case 0x1cf28: { next=0x1cf32;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x01\xe6\xe8\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x1e6e8u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=34;break;}
case 0x1cf32: { next=0x1cf36;
if(memcmp(g_rom+pc,"\x60\x00\x1f\x4e",4))return 0;
next=(1)?0x1ee82u:next;
slot=35;break;}
case 0x1e6e8: { next=0x1e6ea;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=36;break;}
case 0x28b0c: { next=0x28b10;
if(memcmp(g_rom+pc,"\x3e\x28\x00\x26",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (38)));
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=37;break;}
case 0x28b10: { next=0x28b14;
if(memcmp(g_rom+pc,"\x00\x47\x20\x00",4))return 0;
uint32_t b=0x2000u & 0xffffu;
uint32_t a=g_cpu.D[7] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=38;break;}
case 0x28b14: { next=0x28b18;
if(memcmp(g_rom+pc,"\x60\x00\x01\x06",4))return 0;
next=(1)?0x28c1cu:next;
slot=39;break;}
case 0x2db40: { next=0x2db46;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x02\x1b",6))return 0;
uint32_t value=0x21bu & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=40;break;}
case 0x2db46: { next=0x2db4c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db4cu);
next=target;
slot=41;break;}
case 0x2db4c: { next=0x2db4e;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x2db4e: { next=0x2db54;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db54u);
next=target;
slot=43;break;}
case 0x2db54: { next=0x2db5a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xe8",6))return 0;
uint32_t target=0x293e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db5au);
next=target;
slot=44;break;}
case 0x2db5a: { next=0x2db5e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=45;break;}
case 0x2db5e: { next=0x2db64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db64u);
next=target;
slot=46;break;}
case 0x2db64: { next=0x2db6a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db6au);
next=target;
slot=47;break;}
case 0x2db6a: { next=0x2db6c;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=48;break;}
case 0x2db6c: { next=0x2db72;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc0\xf8",6))return 0;
uint32_t target=0x1c0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db72u);
next=target;
slot=49;break;}
case 0x2db72: { next=0x2db7a;
if(memcmp(g_rom+pc,"\x21\x7c\xff\xf8\x00\x00\x00\x0c",8))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=50;break;}
case 0x2db7a: { next=0x2db82;
if(memcmp(g_rom+pc,"\x21\x7c\xff\xff\x00\x00\x00\x04",8))return 0;
uint32_t value=0xffff0000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=51;break;}
case 0x2db82: { next=0x2db84;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=52;break;}
case 0x2db84: { next=0x2db8a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db8au);
next=target;
slot=53;break;}
case 0x2db8a: { next=0x2db90;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc1\x3e",6))return 0;
uint32_t target=0x1c13eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db90u);
next=target;
slot=54;break;}
case 0x2db90: { next=0x2db96;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x9c",6))return 0;
uint32_t target=0x2919cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2db96u);
next=target;
slot=55;break;}
case 0x2db96: { next=0x2db9a;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xe8",4))return 0;
uint32_t b=0xe8u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=56;break;}
case 0x2db9a: { next=0x2db9e;
if(memcmp(g_rom+pc,"\x6d\x00\xff\xe6",4))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2db82u:next;
slot=57;break;}
case 0x2db9e: { next=0x2dba0;
if(memcmp(g_rom+pc,"\x2f\x0d",2))return 0;
uint32_t value=g_cpu.A[5] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=58;break;}
case 0x2dba0: { next=0x2dba4;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=59;break;}
case 0x2dba4: { next=0x2dbaa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xe8",6))return 0;
uint32_t target=0x293e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dbaau);
next=target;
slot=60;break;}
case 0x2dbaa: { next=0x2dbac;
if(memcmp(g_rom+pc,"\x2a\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[5]=value;
slot=61;break;}
case 0x2dbac: { next=0x2dbb2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xfb\x04",6))return 0;
uint32_t target=0x2fb04u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dbb2u);
next=target;
slot=62;break;}
case 0x2dbb2: { next=0x2dbb8;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xee",6))return 0;
uint32_t value=m68k_read16(0xff01eeu);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=63;break;}
case 0x2dbb8: { next=0x2dbbc;
if(memcmp(g_rom+pc,"\x04\x41\x00\x60",4))return 0;
uint32_t b=0x60u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=64;break;}
case 0x2dbbc: { next=0x2dbc0;
if(memcmp(g_rom+pc,"\x31\x41\x00\x14",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=65;break;}
case 0x2dbc0: { next=0x2dbc8;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x00\x80\x00\x00\x04",8))return 0;
uint32_t value=0x8000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=66;break;}
case 0x2dbc8: { next=0x2dbd0;
if(memcmp(g_rom+pc,"\x21\x7c\xff\xf6\x00\x00\x00\x0c",8))return 0;
uint32_t value=0xfff60000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=67;break;}
case 0x2dbd0: { next=0x2dbd2;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=68;break;}
case 0x2dbd2: { next=0x2dbd8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dbd8u);
next=target;
slot=69;break;}
case 0x2dbd8: { next=0x2dbdc;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=70;break;}
case 0x2dbdc: { next=0x2dbe0;
if(memcmp(g_rom+pc,"\x04\x40\x00\x10",4))return 0;
uint32_t b=0x10u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=71;break;}
case 0x2dbe0: { next=0x2dbe4;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=72;break;}
case 0x2dbe4: { next=0x2dbe6;
if(memcmp(g_rom+pc,"\xb0\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=73;break;}
case 0x2dbe6: { next=0x2dbea;
if(memcmp(g_rom+pc,"\x62\x00\xff\xe8",4))return 0;
next=((g_cpu.SR&5)==0)?0x2dbd0u:next;
slot=74;break;}
case 0x2dbea: { next=0x2dbee;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x0d",4))return 0;
uint32_t value=0xdu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=75;break;}
case 0x2dbee: { next=0x2dbf4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dbf4u);
next=target;
slot=76;break;}
case 0x2dbf4: { next=0x2dbf6;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=77;break;}
case 0x2dbf6: { next=0x2dbfa;
if(memcmp(g_rom+pc,"\x22\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[1]=value;
render_nz(value,4);
slot=78;break;}
case 0x2dbfa: { next=0x2dbfe;
if(memcmp(g_rom+pc,"\x24\x28\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (4)));
g_cpu.D[2]=value;
render_nz(value,4);
slot=79;break;}
case 0x2dbfe: { next=0x2dc00;
if(memcmp(g_rom+pc,"\x76\x05",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[3],4);
slot=80;break;}
case 0x2dc00: { next=0x2dc04;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x23",4))return 0;
uint32_t value=0x23u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=81;break;}
case 0x2dc04: { next=0x2dc0a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc0au);
next=target;
slot=82;break;}
case 0x2dc0a: { next=0x2dc10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc10u);
next=target;
slot=83;break;}
case 0x2dc10: { next=0x2dc16;
if(memcmp(g_rom+pc,"\x20\x3c\x00\xff\xf6\x1c",6))return 0;
uint32_t value=0xfff61cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=84;break;}
case 0x2dc16: { next=0x2dc1c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x36",6))return 0;
uint32_t target=0x29736u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc1cu);
next=target;
slot=85;break;}
case 0x2dc1c: { next=0x2dc1e;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=86;break;}
case 0x2dc1e: { next=0x2dc24;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc24u);
next=target;
slot=87;break;}
case 0x2dc24: { next=0x2dc28;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=88;break;}
case 0x2dc28: { next=0x2dc2c;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x26",4))return 0;
next=((g_cpu.SR&8)==0)?0x2dc50u:next;
slot=89;break;}
case 0x2dc2c: { next=0x2dc32;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x62\x0e",6))return 0;
uint32_t target=0x1620eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc32u);
next=target;
slot=90;break;}
case 0x2dc32: { next=0x2dc36;
if(memcmp(g_rom+pc,"\x65\x00\x00\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2dc50u:next;
slot=91;break;}
case 0x2dc36: { next=0x2dc38;
if(memcmp(g_rom+pc,"\x70\x1d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1d;
render_nz(g_cpu.D[0],4);
slot=92;break;}
case 0x2dc38: { next=0x2dc3e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x04\x84\xba",6))return 0;
uint32_t target=0x484bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc3eu);
next=target;
slot=93;break;}
case 0x2dc3e: { next=0x2dc42;
if(memcmp(g_rom+pc,"\x64\x00\x00\x10",4))return 0;
next=((g_cpu.SR&1)==0)?0x2dc50u:next;
slot=94;break;}
case 0x2dc42: { next=0x2dc48;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=95;break;}
case 0x2dc48: { next=0x2dc4c;
if(memcmp(g_rom+pc,"\x66\x00\x0d\x48",4))return 0;
next=((g_cpu.SR&4)==0)?0x2e992u:next;
slot=96;break;}
case 0x2dc4c: { next=0x2dc50;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x2dc6au:next;
slot=97;break;}
case 0x2dc50: { next=0x2dc54;
if(memcmp(g_rom+pc,"\x20\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=98;break;}
case 0x2dc54: { next=0x2dc58;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xc6",4))return 0;
next=((g_cpu.SR&8)!=0)?0x2dc1cu:next;
slot=99;break;}
case 0x2dc6a: { next=0x2dc70;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x93\xe8",6))return 0;
uint32_t target=0x293e8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc70u);
next=target;
slot=100;break;}
case 0x2dc70: { next=0x2dc76;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc76u);
next=target;
slot=101;break;}
case 0x2dc76: { next=0x2dc7a;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x23",4))return 0;
uint32_t value=0x23u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=102;break;}
case 0x2dc7a: { next=0x2dc80;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dc80u);
next=target;
slot=103;break;}
case 0x2dc80: { next=0x2dc84;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=104;break;}
case 0x2dc84: { next=0x2dc88;
if(memcmp(g_rom+pc,"\x10\x36\x58\x72",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (114)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=105;break;}
case 0x2dc88: { next=0x2dc8c;
if(memcmp(g_rom+pc,"\x32\x36\x58\x6e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (110)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=106;break;}
case 0x2dc8c: { next=0x2dc90;
if(memcmp(g_rom+pc,"\x48\xe7\xc0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=107;break;}
case 0x2dc90: { next=0x2dc92;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=108;break;}
case 0x2dc92: { next=0x2dc96;
if(memcmp(g_rom+pc,"\x3d\x80\x58\x6e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (110)),(uint16_t)(value));
render_nz(value,2);
slot=109;break;}
case 0x2dc96: { next=0x2dc9a;
if(memcmp(g_rom+pc,"\x1d\x80\x58\x72",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (114)),(uint8_t)(value));
render_nz(value,1);
slot=110;break;}
case 0x2dc9a: { next=0x2dca0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1a\xf6",6))return 0;
uint32_t target=0x31af6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dca0u);
next=target;
slot=111;break;}
case 0x2dca0: { next=0x2dca4;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x03",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=112;break;}
case 0x2dca4: { next=0x2dca8;
if(memcmp(g_rom+pc,"\x06\x41\x00\x0f",4))return 0;
uint32_t b=0xfu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=113;break;}
case 0x2dca8: { next=0x2dcac;
if(memcmp(g_rom+pc,"\x2a\x2d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=114;break;}
case 0x2dcac: { next=0x2dcb0;
if(memcmp(g_rom+pc,"\x1d\x80\x58\x72",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (114)),(uint8_t)(value));
render_nz(value,1);
slot=115;break;}
case 0x2dcb0: { next=0x2dcb4;
if(memcmp(g_rom+pc,"\x3d\x81\x58\x6e",4))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[6] + g_cpu.D[5] + (110)),(uint16_t)(value));
render_nz(value,2);
slot=116;break;}
case 0x2dcb4: { next=0x2dcba;
if(memcmp(g_rom+pc,"\x20\x3c\xff\xf8\x00\x00",6))return 0;
uint32_t value=0xfff80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=117;break;}
case 0x2dcba: { next=0x2dcbe;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=118;break;}
case 0x2dcbe: { next=0x2dcc2;
if(memcmp(g_rom+pc,"\x25\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=119;break;}
case 0x2dcc2: { next=0x2dcc6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x23",4))return 0;
uint32_t value=0x23u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=120;break;}
case 0x2dcc6: { next=0x2dccc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dcccu);
next=target;
slot=121;break;}
case 0x2dccc: { next=0x2dcce;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=122;break;}
case 0x2dcce: { next=0x2dcd2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2dcdeu;
slot=123;break;}
case 0x2dcd2: { next=0x2dcd4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=124;break;}
case 0x2dcd4: { next=0x2dcd8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=125;break;}
case 0x2dcd8: { next=0x2dcde;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=126;break;}
case 0x2dcde: { next=0x2dce4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dce4u);
next=target;
slot=127;break;}
case 0x2dce4: { next=0x2dce6;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=128;break;}
case 0x2dce6: { next=0x2dcec;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dcecu);
next=target;
slot=129;break;}
case 0x2dcec: { next=0x2dcf2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc2\xb8",6))return 0;
uint32_t target=0x1c2b8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dcf2u);
next=target;
slot=130;break;}
case 0x2dcf2: { next=0x2dcf4;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=131;break;}
case 0x2dcf4: { next=0x2dcfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dcfau);
next=target;
slot=132;break;}
case 0x2dcfa: { next=0x2dd00;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x40\x00",6))return 0;
uint32_t value=0x14000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=133;break;}
case 0x2dd00: { next=0x2dd04;
if(memcmp(g_rom+pc,"\x21\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=134;break;}
case 0x2dd04: { next=0x2dd08;
if(memcmp(g_rom+pc,"\x25\x40\x00\x04",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[2] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=135;break;}
case 0x2dd08: { next=0x2dd0a;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=136;break;}
case 0x2dd0a: { next=0x2dd10;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd10u);
next=target;
slot=137;break;}
case 0x2dd10: { next=0x2dd16;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd16u);
next=target;
slot=138;break;}
case 0x2dd16: { next=0x2dd1a;
if(memcmp(g_rom+pc,"\x30\x28\x00\x0c",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (12)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=139;break;}
case 0x2dd1a: { next=0x2dd1e;
if(memcmp(g_rom+pc,"\x6b\x00\xff\xec",4))return 0;
next=((g_cpu.SR&8)!=0)?0x2dd08u:next;
slot=140;break;}
case 0x2dd1e: { next=0x2dd24;
if(memcmp(g_rom+pc,"\x25\x68\x00\x08\x00\x08",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
m68k_write32((uint32_t)(g_cpu.A[2] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=141;break;}
case 0x2dd24: { next=0x2dd2a;
if(memcmp(g_rom+pc,"\x25\x68\x00\x0c\x00\x0c",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=142;break;}
case 0x2dd2a: { next=0x2dd2e;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=143;break;}
case 0x2dd2e: { next=0x2dd32;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=144;break;}
case 0x2dd32: { next=0x2dd34;
if(memcmp(g_rom+pc,"\x92\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=145;break;}
case 0x2dd34: { next=0x2dd38;
if(memcmp(g_rom+pc,"\x6a\x00\x00\x04",4))return 0;
next=((g_cpu.SR&8)==0)?0x2dd3au:next;
slot=146;break;}
case 0x2dd38: { next=0x2dd3a;
if(memcmp(g_rom+pc,"\x44\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=147;break;}
case 0x2dd3a: { next=0x2dd3e;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x50",4))return 0;
uint32_t b=0x50u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=148;break;}
case 0x2dd3e: { next=0x2dd42;
if(memcmp(g_rom+pc,"\x65\x00\xff\xc8",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2dd08u:next;
slot=149;break;}
case 0x2dd42: { next=0x2dd46;
if(memcmp(g_rom+pc,"\x30\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=150;break;}
case 0x2dd46: { next=0x2dd4a;
if(memcmp(g_rom+pc,"\x04\x40\x01\x3d",4))return 0;
uint32_t b=0x13du & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=151;break;}
case 0x2dd4a: { next=0x2dd4e;
if(memcmp(g_rom+pc,"\x31\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=152;break;}
case 0x2dd4e: { next=0x2dd52;
if(memcmp(g_rom+pc,"\x30\x2a\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[2] + (20)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=153;break;}
case 0x2dd52: { next=0x2dd56;
if(memcmp(g_rom+pc,"\x04\x40\x01\x3d",4))return 0;
uint32_t b=0x13du & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=154;break;}
case 0x2dd56: { next=0x2dd5a;
if(memcmp(g_rom+pc,"\x35\x40\x00\x14",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[2] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=155;break;}
case 0x2dd5a: { next=0x2dd5c;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=156;break;}
case 0x2dd5c: { next=0x2dd62;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd62u);
next=target;
slot=157;break;}
case 0x2dd62: { next=0x2dd68;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xbe",6))return 0;
uint32_t target=0x292beu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd68u);
next=target;
slot=158;break;}
case 0x2dd68: { next=0x2dd6e;
if(memcmp(g_rom+pc,"\x25\x68\x00\x08\x00\x08",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (8)));
m68k_write32((uint32_t)(g_cpu.A[2] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=159;break;}
case 0x2dd6e: { next=0x2dd74;
if(memcmp(g_rom+pc,"\x25\x68\x00\x0c\x00\x0c",6))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (12)));
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=160;break;}
case 0x2dd74: { next=0x2dd78;
if(memcmp(g_rom+pc,"\x36\x28\x00\x14",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=161;break;}
case 0x2dd78: { next=0x2dd7c;
if(memcmp(g_rom+pc,"\x32\x2d\x00\x40",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (64)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=162;break;}
case 0x2dd7c: { next=0x2dd7e;
if(memcmp(g_rom+pc,"\xb2\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=163;break;}
case 0x2dd7e: { next=0x2dd82;
if(memcmp(g_rom+pc,"\x6e\x00\xff\xda",4))return 0;
next=(!(g_cpu.SR&4) && (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0x2dd5au:next;
slot=164;break;}
case 0x2dd82: { next=0x2dd88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x76",6))return 0;
uint32_t target=0x29876u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd88u);
next=target;
slot=165;break;}
case 0x2dd88: { next=0x2dd92;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xdd\xb4\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2ddb4u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=166;break;}
case 0x2dd92: { next=0x2dd98;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x98\x1c",6))return 0;
uint32_t target=0x2981cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd98u);
next=target;
slot=167;break;}
case 0x2dd98: { next=0x2dd9e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dd9eu);
next=target;
slot=168;break;}
case 0x2dd9e: { next=0x2dda4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dda4u);
next=target;
slot=169;break;}
case 0x2dda4: { next=0x2dda6;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=170;break;}
case 0x2dda6: { next=0x2dda8;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=171;break;}
case 0x2dda8: { next=0x2ddae;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=172;break;}
case 0x2ddae: { next=0x2ddb0;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=173;break;}
case 0x2ddb0: { next=0x2ddb4;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=174;break;}
case 0x2ddb4: { next=0x2ddba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\xe6",6))return 0;
uint32_t target=0x1c3e6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddbau);
next=target;
slot=175;break;}
case 0x2ddba: { next=0x2ddbe;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=176;break;}
case 0x2ddbe: { next=0x2ddc4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xa4",6))return 0;
uint32_t target=0x1bca4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddc4u);
next=target;
slot=177;break;}
case 0x2ddc4: { next=0x2ddca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddcau);
next=target;
slot=178;break;}
case 0x2ddca: { next=0x2ddcc;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=179;break;}
case 0x2ddcc: { next=0x2ddd2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\x74",6))return 0;
uint32_t target=0x27e74u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddd2u);
next=target;
slot=180;break;}
case 0x2ddd2: { next=0x2ddd8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x80\xee",6))return 0;
uint32_t target=0x280eeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddd8u);
next=target;
slot=181;break;}
case 0x2ddd8: { next=0x2ddde;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x08\x00\x08",6))return 0;
uint32_t value=0x80008u & 0xffffffffu;
g_cpu.A[3]=value;
slot=182;break;}
case 0x2ddde: { next=0x2dde4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x39\x88",6))return 0;
uint32_t target=0x33988u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2dde4u);
next=target;
slot=183;break;}
case 0x2dde4: { next=0x2ddea;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x31\x00\x3e",6))return 0;
uint32_t value=0x631u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=184;break;}
case 0x2ddea: { next=0x2ddf0;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[2]=value;
slot=185;break;}
case 0x2ddf0: { next=0x2ddf6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\x5a",6))return 0;
uint32_t target=0x28f5au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddf6u);
next=target;
slot=186;break;}
case 0x2ddf6: { next=0x2ddfc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x66\x86",6))return 0;
uint32_t target=0x26686u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ddfcu);
next=target;
slot=187;break;}
case 0x2ddfc: { next=0x2de02;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x0c",6))return 0;
uint32_t target=0x28b0cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2de02u);
next=target;
slot=188;break;}
case 0x2de02: { next=0x2de08;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x03\x00\x00",6))return 0;
uint32_t value=0x30000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=189;break;}
case 0x2de08: { next=0x2de0e;
if(memcmp(g_rom+pc,"\x22\x3c\xff\xf6\x00\x00",6))return 0;
uint32_t value=0xfff60000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=190;break;}
case 0x2de0e: { next=0x2de14;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=191;break;}
case 0x2de14: { next=0x2de16;
if(memcmp(g_rom+pc,"\x76\x04",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[3],4);
slot=192;break;}
case 0x2de16: { next=0x2de1a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2de26u;
slot=193;break;}
case 0x2de1a: { next=0x2de1c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=194;break;}
case 0x2de1c: { next=0x2de20;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=195;break;}
case 0x2de20: { next=0x2de26;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=196;break;}
case 0x2fb04: { next=0x2fb08;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x54",4))return 0;
uint32_t value=0x54u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=197;break;}
case 0x2fb08: { next=0x2fb0c;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=198;break;}
case 0x2fb0c: { next=0x2fb10;
if(memcmp(g_rom+pc,"\x36\x36\x08\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (16)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=199;break;}
case 0x2fb10: { next=0x2fb16;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xf8",6))return 0;
uint32_t value=m68k_read16(0xff01f8u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=200;break;}
case 0x2fb16: { next=0x2fb1a;
if(memcmp(g_rom+pc,"\x06\x41\x01\x3f",4))return 0;
uint32_t b=0x13fu & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=201;break;}
case 0x2fb1a: { next=0x2fb1c;
if(memcmp(g_rom+pc,"\x92\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=202;break;}
case 0x2fb1c: { next=0x2fb1e;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x2fb20u:next;
slot=203;break;}
case 0x2fb20: { next=0x2fb24;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=204;break;}
case 0x2fb24: { next=0x2fb26;
if(memcmp(g_rom+pc,"\x63\x18",2))return 0;
next=((g_cpu.SR&5)!=0)?0x2fb3eu:next;
slot=205;break;}
case 0x2fb26: { next=0x2fb2c;
if(memcmp(g_rom+pc,"\x32\x39\x00\xff\x01\xf6",6))return 0;
uint32_t value=m68k_read16(0xff01f6u);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=206;break;}
case 0x2fb2c: { next=0x2fb2e;
if(memcmp(g_rom+pc,"\x92\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=207;break;}
case 0x2fb2e: { next=0x2fb30;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x2fb32u:next;
slot=208;break;}
case 0x2fb30: { next=0x2fb32;
if(memcmp(g_rom+pc,"\x44\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=209;break;}
case 0x2fb32: { next=0x2fb36;
if(memcmp(g_rom+pc,"\x0c\x41\x00\x80",4))return 0;
uint32_t b=0x80u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=210;break;}
case 0x2fb36: { next=0x2fb38;
if(memcmp(g_rom+pc,"\x63\x06",2))return 0;
next=((g_cpu.SR&5)!=0)?0x2fb3eu:next;
slot=211;break;}
case 0x2fb38: { next=0x2fb3a;
if(memcmp(g_rom+pc,"\x2e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=212;break;}
case 0x2fb3a: { next=0x2fb3c;
if(memcmp(g_rom+pc,"\x44\x87",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[7]=value;
slot=213;break;}
case 0x2fb3c: { next=0x2fb3e;
if(memcmp(g_rom+pc,"\x22\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[1]=value;
slot=214;break;}
case 0x2fb3e: { next=0x2fb44;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2fb44u);
next=target;
slot=215;break;}
case 0x2fb44: { next=0x2fb46;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=216;break;}
case 0x2fb46: { next=0x2fb48;
if(memcmp(g_rom+pc,"\x20\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=217;break;}
case 0x2fb48: { next=0x2fb4e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc3\x5e",6))return 0;
next=0x1c35eu;
slot=218;break;}
case 0x4fbac: { next=0x4fbae;
if(memcmp(g_rom+pc,"\x72\x06",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[1],4);
slot=219;break;}
case 0x4fbae: { next=0x4fbb8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x04\xfb\xc0\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x4fbc0u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=220;break;}
case 0x4fbb8: { next=0x4fbbe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x44\xd6",6))return 0;
uint32_t target=0x144d6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fbbeu);
next=target;
slot=221;break;}
case 0x4fbbe: { next=0x4fbc0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=222;break;}
case 0x4fbc0: { next=0x4fbc6;
if(memcmp(g_rom+pc,"\x43\xf9\x00\x04\xff\xae",6))return 0;
g_cpu.A[1]=0x4ffaeu;
slot=223;break;}
case 0x4fbc6: { next=0x4fbc8;
if(memcmp(g_rom+pc,"\x2a\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.D[5]=value;
render_nz(value,4);
slot=224;break;}
case 0x4fbc8: { next=0x4fbce;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8f\xee",6))return 0;
uint32_t target=0x28feeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fbceu);
next=target;
slot=225;break;}
case 0x4fbce: { next=0x4fbd6;
if(memcmp(g_rom+pc,"\x21\x7c\x00\x01\x1e\x36\x00\x40",8))return 0;
uint32_t value=0x11e36u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (64)),(uint32_t)(value));
render_nz(value,4);
slot=226;break;}
case 0x4fbd6: { next=0x4fbdc;
if(memcmp(g_rom+pc,"\x11\x7c\x00\x19\x00\x48",6))return 0;
uint32_t value=0x19u & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[0] + (72)),(uint8_t)(value));
render_nz(value,1);
slot=227;break;}
case 0x4fbdc: { next=0x4fbe2;
if(memcmp(g_rom+pc,"\x31\x7c\x00\xe0\x00\x22",6))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (34)),(uint16_t)(value));
render_nz(value,2);
slot=228;break;}
case 0x4fbe2: { next=0x4fbe8;
if(memcmp(g_rom+pc,"\x31\x7c\x01\x00\x00\x10",6))return 0;
uint32_t value=0x100u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (16)),(uint16_t)(value));
render_nz(value,2);
slot=229;break;}
case 0x4fbe8: { next=0x4fbee;
if(memcmp(g_rom+pc,"\x31\x7c\x01\xa0\x00\x14",6))return 0;
uint32_t value=0x1a0u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (20)),(uint16_t)(value));
render_nz(value,2);
slot=230;break;}
case 0x4fbee: { next=0x4fbf2;
if(memcmp(g_rom+pc,"\x42\xa8\x00\x18",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[0] + (24)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=231;break;}
case 0x4fbf2: { next=0x4fbf4;
if(memcmp(g_rom+pc,"\x20\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=232;break;}
case 0x4fbf4: { next=0x4fbfa;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x45\x3e",6))return 0;
uint32_t target=0x3453eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4fbfau);
next=target;
slot=233;break;}
case 0x4fbfa: { next=0x4fc00;
if(memcmp(g_rom+pc,"\x31\x7c\xff\xff\x00\x2c",6))return 0;
uint32_t value=0xffffu & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=234;break;}
case 0x4fc00: { next=0x4fc02;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=235;break;}
case 0x4fc02: { next=0x4fc06;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4fc12u;
slot=236;break;}
case 0x4fc06: { next=0x4fc08;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=237;break;}
case 0x4fc08: { next=0x4fc0c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=238;break;}
case 0x4fc0c: { next=0x4fc12;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=239;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_noob55_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_noob55_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("noob55_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
