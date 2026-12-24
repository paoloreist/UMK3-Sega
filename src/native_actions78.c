/* AUTO-GENERATED static C. See generate_actions78.py and ACTION78_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions78_instructions;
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

static const unsigned pcs[]={0x23868,0x2386e,0x23872,0x23874,0x2387a,0x2a7e8,0x2a7ea,0x2a7f0,0x2a7f6,0x2a7f8,0x2a7fe,0x2a802,0x2a808,0x2a80a,0x2a80e,0x2a810,0x2a814,0x2a81a,0x2a824,0x2a82a,0x2a830,0x2a834,0x2a836,0x2a83a,0x2a840,0x2a846,0x2a850,0x2a856,0x2a858,0x2a85c,0x2a85e,0x2a862,0x2a868,0x2a86e,0x2a874,0x2a876,0x2a87c,0x2a882,0x2a886,0x2a88c,0x2a890,0x2a892,0x2a894,0x2a898,0x2a89a,0x2a89c,0x2a8b0,0x2a8b6,0x2a8b8,0x2a8be,0x2a8c2,0x2a8c6,0x2a8ca,0x2a8ce,0x2a8d4,0x2a8d8,0x2a8f4,0x2a8f8,0x2a8fc,0x2a902,0x2a906,0x2a90a,0x2a912,0x2a916,0x2a91a,0x2a91e,0x2a922,0x2a924,0x2a928,0x2a92e,0x2a932,0x2a93c,0x2a940,0x2a944,0x2a948,0x2a94c,0x2a958,0x2a95a,0x2a95c,0x2a960,0x2a962,0x2a964,0x2a96a,0x2a96c,0x2a970,0x2a974,0x2a976,0x2a97a,0x2a97c,0x2a980,0x2a984,0x2a986,0x2a98a,0x2a992,0x2a998,0x2a99e,0x2a9a2,0x2a9a8,0x2a9ac,0x2a9ae,0x2a9b0,0x2a9b2,0x2a9b4,0x2a9b6,0x2a9bc,0x2a9c2,0x2a9c6,0x2a9d0,0x2a9d6,0x2a9d8,0x2a9dc,0x2a9e0,0x2a9e6,0x2a9ec,0x2a9f2,0x2a9f6,0x2a9fc,0x2aa02,0x2aa06,0x2aa0c,0x2aa0e,0x2aa14,0x2aa18,0x2aa1c,0x2aa22,0x2aa26,0x2aa28,0x2aa2c,0x2aa32,0x2aa36,0x2aa3c,0x2aa40,0x2aa42,0x2aa44,0x2aa4a,0x2aa50,0x2aa52,0x2aa58,0x2aa5e,0x2aa64,0x2aa6a,0x2aa6e,0x2aa78,0x2aa7e,0x2aa80,0x2aa84,0x2aa86,0x2aa8a,0x2aa90,0x2aa96,0x2aa9a,0x2aa9e,0x2aaa2,0x2aaa6,0x2aaa8,0x2aaac,0x2aab2,0x2aab6,0x2aaba,0x2aabc,0x2aac2,0x2aac6,0x2aac8,0x2aace,0x2aad0,0x2aad2,0x2aad8,0x2aada,0x2aadc,0x2aae0,0x2aae4};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions78_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x23868:return 2;case 0x23874:return 2;case 0x2a7f0:return 2;case 0x2a7f8:return 2;case 0x2a802:return 2;case 0x2a824:return 2;case 0x2a850:return 2;case 0x2a876:return 2;case 0x2a8b8:return 2;case 0x2a8ce:return 2;case 0x2a902:return 2;case 0x2a928:return 2;case 0x2a98a:return 3;case 0x2a9b6:return 2;case 0x2a9d0:return 2;case 0x2a9d8:return 2;case 0x2a9e0:return 2;case 0x2a9f2:return 2;case 0x2aa02:return 2;case 0x2aa0e:return 2;case 0x2aa18:return 2;case 0x2aa36:return 2;case 0x2aa44:return 2;case 0x2aa4a:return 2;case 0x2aa52:return 2;case 0x2aa5e:return 2;case 0x2aa64:return 2;case 0x2aa78:return 2;case 0x2aaac:return 2;case 0x2aabc:return 2;case 0x2aac8:return 2;case 0x2aad2:return 2;default:return 0;}}
int umk3_native_actions78_step(unsigned pc){if(pc<0x23868||pc>0x2aae4)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x23868: { next=0x2386e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8a\x88",6))return 0;
uint32_t target=0x28a88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2386eu);
next=target;
slot=0;break;}
case 0x2386e: { next=0x23872;
if(memcmp(g_rom+pc,"\x0c\x41\x06\x32",4))return 0;
uint32_t b=0x632u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=1;break;}
case 0x23872: { next=0x23874;
if(memcmp(g_rom+pc,"\x67\xda",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2384eu:next;
slot=2;break;}
case 0x23874: { next=0x2387a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xf0",6))return 0;
uint32_t target=0x28df0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2387au);
next=target;
slot=3;break;}
case 0x2387a: { next=0x2387e;
if(memcmp(g_rom+pc,"\x64\x00\x35\xb0",4))return 0;
next=((g_cpu.SR&1)==0)?0x26e2cu:next;
slot=4;break;}
case 0x2a7e8: { next=0x2a7ea;
if(memcmp(g_rom+pc,"\x24\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[2]=value;
slot=5;break;}
case 0x2a7ea: { next=0x2a7f0;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x06\x32",6))return 0;
uint32_t value=0x632u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=6;break;}
case 0x2a7f0: { next=0x2a7f6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xbb\x16",6))return 0;
uint32_t target=0x2bb16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a7f6u);
next=target;
slot=7;break;}
case 0x2a7f6: { next=0x2a7f8;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=8;break;}
case 0x2a7f8: { next=0x2a7fe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x88",6))return 0;
uint32_t target=0x2da88u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a7feu);
next=target;
slot=9;break;}
case 0x2a7fe: { next=0x2a802;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x16",4))return 0;
uint32_t value=0x16u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=10;break;}
case 0x2a802: { next=0x2a808;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a808u);
next=target;
slot=11;break;}
case 0x2a808: { next=0x2a80a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=12;break;}
case 0x2a80a: { next=0x2a80e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a81au;
slot=13;break;}
case 0x2a80e: { next=0x2a810;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=14;break;}
case 0x2a810: { next=0x2a814;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=15;break;}
case 0x2a814: { next=0x2a81a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=16;break;}
case 0x2a81a: { next=0x2a824;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\xa9\x92\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x2a992u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=17;break;}
case 0x2a824: { next=0x2a82a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a82au);
next=target;
slot=18;break;}
case 0x2a82a: { next=0x2a830;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x32\x00\x3e",6))return 0;
uint32_t value=0x632u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=19;break;}
case 0x2a830: { next=0x2a834;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a840u;
slot=20;break;}
case 0x2a834: { next=0x2a836;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=21;break;}
case 0x2a836: { next=0x2a83a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=22;break;}
case 0x2a83a: { next=0x2a840;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xa8\x6e",6))return 0;
next=0x2a86eu;
slot=23;break;}
case 0x2a840: { next=0x2a846;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x11",6))return 0;
uint32_t value=0x11u & 0xffffffffu;
g_cpu.A[1]=value;
slot=24;break;}
case 0x2a846: { next=0x2a850;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=25;break;}
case 0x2a850: { next=0x2a856;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a856u);
next=target;
slot=26;break;}
case 0x2a856: { next=0x2a858;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=27;break;}
case 0x2a858: { next=0x2a85c;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2a868u;
slot=28;break;}
case 0x2a85c: { next=0x2a85e;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=29;break;}
case 0x2a85e: { next=0x2a862;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=30;break;}
case 0x2a862: { next=0x2a868;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=31;break;}
case 0x2a868: { next=0x2a86e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=32;break;}
case 0x2a86e: { next=0x2a874;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x30",6))return 0;
uint32_t value=0x30u & 0xffffffffu;
g_cpu.A[3]=value;
slot=33;break;}
case 0x2a874: { next=0x2a876;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=34;break;}
case 0x2a876: { next=0x2a87c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a87cu);
next=target;
slot=35;break;}
case 0x2a87c: { next=0x2a882;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\xf6\x28",6))return 0;
g_cpu.A[1]=0xfff628u;
slot=36;break;}
case 0x2a882: { next=0x2a886;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=37;break;}
case 0x2a886: { next=0x2a88c;
if(memcmp(g_rom+pc,"\xb0\xb9\x00\xff\xf2\x18",6))return 0;
uint32_t b=m68k_read32(0xfff218u);
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=38;break;}
case 0x2a88c: { next=0x2a890;
if(memcmp(g_rom+pc,"\x67\x00\x00\x04",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a892u:next;
slot=39;break;}
case 0x2a890: { next=0x2a892;
if(memcmp(g_rom+pc,"\x52\x49",2))return 0;
g_cpu.A[1]+=1;
slot=40;break;}
case 0x2a892: { next=0x2a894;
if(memcmp(g_rom+pc,"\x4a\x11",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (0)));
render_nz(value,1);
slot=41;break;}
case 0x2a894: { next=0x2a898;
if(memcmp(g_rom+pc,"\x66\x00\x00\x1a",4))return 0;
next=((g_cpu.SR&4)==0)?0x2a8b0u:next;
slot=42;break;}
case 0x2a898: { next=0x2a89a;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=43;break;}
case 0x2a89a: { next=0x2a89c;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=44;break;}
case 0x2a89c: { next=0x2a8a0;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd6",4))return 0;
next=((g_cpu.SR&4)==0)?0x2a874u:next;
slot=45;break;}
case 0x2a8b0: { next=0x2a8b6;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x50",6))return 0;
uint32_t value=0x50u & 0xffffffffu;
g_cpu.A[3]=value;
slot=46;break;}
case 0x2a8b6: { next=0x2a8b8;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=47;break;}
case 0x2a8b8: { next=0x2a8be;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a8beu);
next=target;
slot=48;break;}
case 0x2a8be: { next=0x2a8c2;
if(memcmp(g_rom+pc,"\x24\x6d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.A[2]=value;
slot=49;break;}
case 0x2a8c2: { next=0x2a8c6;
if(memcmp(g_rom+pc,"\x42\xaa\x00\x04",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[2] + (4)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=50;break;}
case 0x2a8c6: { next=0x2a8ca;
if(memcmp(g_rom+pc,"\x42\xaa\x00\x08",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[2] + (8)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=51;break;}
case 0x2a8ca: { next=0x2a8ce;
if(memcmp(g_rom+pc,"\x42\xaa\x00\x0c",4))return 0;
m68k_write32((uint32_t)(g_cpu.A[2] + (12)),(uint32_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=52;break;}
case 0x2a8ce: { next=0x2a8d4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb0\x94",6))return 0;
uint32_t target=0x1b094u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a8d4u);
next=target;
slot=53;break;}
case 0x2a8d4: { next=0x2a8d8;
if(memcmp(g_rom+pc,"\x08\x00\x00\x02",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<2))?0:4);
slot=54;break;}
case 0x2a8d8: { next=0x2a8dc;
if(memcmp(g_rom+pc,"\x67\x00\x00\x1a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a8f4u:next;
slot=55;break;}
case 0x2a8f4: { next=0x2a8f8;
if(memcmp(g_rom+pc,"\x08\x00\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=56;break;}
case 0x2a8f8: { next=0x2a8fc;
if(memcmp(g_rom+pc,"\x67\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a912u:next;
slot=57;break;}
case 0x2a8fc: { next=0x2a902;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x02\x80\x00",6))return 0;
uint32_t value=0x28000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=58;break;}
case 0x2a902: { next=0x2a906;
if(memcmp(g_rom+pc,"\x61\x00\x00\x6c",4))return 0;
uint32_t target=0x2a970u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a906u);
next=target;
slot=59;break;}
case 0x2a906: { next=0x2a90a;
if(memcmp(g_rom+pc,"\x65\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2a912u:next;
slot=60;break;}
case 0x2a90a: { next=0x2a912;
if(memcmp(g_rom+pc,"\x06\xaa\x00\x02\x80\x00\x00\x10",8))return 0;
uint32_t b=0x28000u & 0xffffffffu;
uint32_t a=m68k_read32((uint32_t)(g_cpu.A[2] + (16)));
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
m68k_write32((uint32_t)(g_cpu.A[2] + (16)),(uint32_t)(value));
slot=61;break;}
case 0x2a912: { next=0x2a916;
if(memcmp(g_rom+pc,"\x08\x00\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=62;break;}
case 0x2a916: { next=0x2a91a;
if(memcmp(g_rom+pc,"\x67\x00\x00\x30",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a948u:next;
slot=63;break;}
case 0x2a91a: { next=0x2a91e;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=64;break;}
case 0x2a91e: { next=0x2a922;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x04",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[5]);
g_cpu.A[7]=base;
slot=65;break;}
case 0x2a922: { next=0x2a924;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=66;break;}
case 0x2a924: { next=0x2a928;
if(memcmp(g_rom+pc,"\x2a\x6d\x00\x2e",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (46)));
g_cpu.A[5]=value;
slot=67;break;}
case 0x2a928: { next=0x2a92e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a92eu);
next=target;
slot=68;break;}
case 0x2a92e: { next=0x2a932;
if(memcmp(g_rom+pc,"\x0c\x40\x00\x92",4))return 0;
uint32_t b=0x92u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=69;break;}
case 0x2a932: { next=0x2a934;
if(memcmp(g_rom+pc,"\x6d\x08",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2a93cu:next;
slot=70;break;}
case 0x2a93c: { next=0x2a940;
if(memcmp(g_rom+pc,"\x4c\xdf\x20\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=71;break;}
case 0x2a940: { next=0x2a944;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=72;break;}
case 0x2a944: { next=0x2a948;
if(memcmp(g_rom+pc,"\x60\x00\x00\x12",4))return 0;
next=(1)?0x2a958u:next;
slot=73;break;}
case 0x2a948: { next=0x2a94c;
if(memcmp(g_rom+pc,"\x08\x00\x00\x00",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<0))?0:4);
slot=74;break;}
case 0x2a94c: { next=0x2a950;
if(memcmp(g_rom+pc,"\x67\x00\x00\x0a",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a958u:next;
slot=75;break;}
case 0x2a958: { next=0x2a95a;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=76;break;}
case 0x2a95a: { next=0x2a95c;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=77;break;}
case 0x2a95c: { next=0x2a960;
if(memcmp(g_rom+pc,"\x66\x00\xff\x58",4))return 0;
next=((g_cpu.SR&4)==0)?0x2a8b6u:next;
slot=78;break;}
case 0x2a960: { next=0x2a962;
if(memcmp(g_rom+pc,"\x40\xe7",2))return 0;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(g_cpu.SR));
slot=79;break;}
case 0x2a962: { next=0x2a964;
if(memcmp(g_rom+pc,"\x2e\x1c",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[4] + (0)));
g_cpu.A[4]+=4;
g_cpu.D[7]=value;
render_nz(value,4);
slot=80;break;}
case 0x2a964: { next=0x2a96a;
if(memcmp(g_rom+pc,"\x23\xc7\x00\xff\xc4\xa0",6))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=81;break;}
case 0x2a96a: { next=0x2a96c;
if(memcmp(g_rom+pc,"\x46\xdf",2))return 0;
uint32_t status=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.SR=(uint16_t)status;
slot=82;break;}
case 0x2a96c: { next=0x2a970;
if(memcmp(g_rom+pc,"\x4e\xf6\x78\x00",4))return 0;
next=(uint32_t)(g_cpu.A[6] + g_cpu.D[7] + (0));
slot=83;break;}
case 0x2a970: { next=0x2a974;
if(memcmp(g_rom+pc,"\xd4\xaa\x00\x10",4))return 0;
uint32_t b=m68k_read32((uint32_t)(g_cpu.A[2] + (16)));
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[2]=value;
slot=84;break;}
case 0x2a974: { next=0x2a976;
if(memcmp(g_rom+pc,"\x48\x42",2))return 0;
uint32_t value=g_cpu.D[2];
g_cpu.D[2]=(value>>16)|(value<<16);
render_nz(g_cpu.D[2],4);
slot=85;break;}
case 0x2a976: { next=0x2a97a;
if(memcmp(g_rom+pc,"\x32\x28\x00\x10",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (16)));
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=86;break;}
case 0x2a97a: { next=0x2a97c;
if(memcmp(g_rom+pc,"\x92\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=87;break;}
case 0x2a97c: { next=0x2a97e;
if(memcmp(g_rom+pc,"\x6a\x02",2))return 0;
next=((g_cpu.SR&8)==0)?0x2a980u:next;
slot=88;break;}
case 0x2a980: { next=0x2a984;
if(memcmp(g_rom+pc,"\x0c\x41\x01\x30",4))return 0;
uint32_t b=0x130u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=89;break;}
case 0x2a984: { next=0x2a986;
if(memcmp(g_rom+pc,"\x62\x06",2))return 0;
next=((g_cpu.SR&5)==0)?0x2a98cu:next;
slot=90;break;}
case 0x2a986: { next=0x2a98a;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=91;break;}
case 0x2a98a: { next=0x2a98c;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=92;break;}
case 0x2a992: { next=0x2a998;
if(memcmp(g_rom+pc,"\x31\x6d\x00\x04\x00\x2c",6))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[5] + (4)));
m68k_write16((uint32_t)(g_cpu.A[0] + (44)),(uint16_t)(value));
render_nz(value,2);
slot=93;break;}
case 0x2a998: { next=0x2a99e;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xff\xf6\x28",6))return 0;
g_cpu.A[1]=0xfff628u;
slot=94;break;}
case 0x2a99e: { next=0x2a9a2;
if(memcmp(g_rom+pc,"\x20\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[0]=value;
render_nz(value,4);
slot=95;break;}
case 0x2a9a2: { next=0x2a9a8;
if(memcmp(g_rom+pc,"\xb0\xb9\x00\xff\xf2\x18",6))return 0;
uint32_t b=m68k_read32(0xfff218u);
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=96;break;}
case 0x2a9a8: { next=0x2a9ac;
if(memcmp(g_rom+pc,"\x67\x00\x00\x04",4))return 0;
next=((g_cpu.SR&4)!=0)?0x2a9aeu:next;
slot=97;break;}
case 0x2a9ac: { next=0x2a9ae;
if(memcmp(g_rom+pc,"\x52\x49",2))return 0;
g_cpu.A[1]+=1;
slot=98;break;}
case 0x2a9ae: { next=0x2a9b0;
if(memcmp(g_rom+pc,"\x42\x11",2))return 0;
m68k_write8((uint32_t)(g_cpu.A[1] + (0)),(uint8_t)(0));
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=99;break;}
case 0x2a9b0: { next=0x2a9b2;
if(memcmp(g_rom+pc,"\x70\x58",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x58;
render_nz(g_cpu.D[0],4);
slot=100;break;}
case 0x2a9b2: { next=0x2a9b4;
if(memcmp(g_rom+pc,"\x72\xe8",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0xe8;
render_nz(g_cpu.D[1],4);
slot=101;break;}
case 0x2a9b4: { next=0x2a9b6;
if(memcmp(g_rom+pc,"\x2a\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.D[5]=value;
render_nz(value,4);
slot=102;break;}
case 0x2a9b6: { next=0x2a9bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x50",6))return 0;
uint32_t target=0x1c350u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a9bcu);
next=target;
slot=103;break;}
case 0x2a9bc: { next=0x2a9c2;
if(memcmp(g_rom+pc,"\x00\x68\x02\x00\x00\x20",6))return 0;
uint32_t b=0x200u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[0] + (32)));
uint32_t value=a|b;
m68k_write16((uint32_t)(g_cpu.A[0] + (32)),(uint16_t)(value));
render_nz(value,2);
slot=104;break;}
case 0x2a9c2: { next=0x2a9c6;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x16",4))return 0;
uint32_t value=0x16u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=105;break;}
case 0x2a9c6: { next=0x2a9d0;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=106;break;}
case 0x2a9d0: { next=0x2a9d6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a9d6u);
next=target;
slot=107;break;}
case 0x2a9d6: { next=0x2a9d8;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=108;break;}
case 0x2a9d8: { next=0x2a9dc;
if(memcmp(g_rom+pc,"\x61\x00\x00\xf6",4))return 0;
uint32_t target=0x2aad0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a9dcu);
next=target;
slot=109;break;}
case 0x2a9dc: { next=0x2a9de;
if(memcmp(g_rom+pc,"\x65\x02",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2a9e0u:next;
slot=110;break;}
case 0x2a9e0: { next=0x2a9e6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\xf0",6))return 0;
uint32_t target=0x2d9f0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a9e6u);
next=target;
slot=111;break;}
case 0x2a9e6: { next=0x2a9ec;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x3c\x00\x30",6))return 0;
uint32_t value=0x3c0030u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=112;break;}
case 0x2a9ec: { next=0x2a9f2;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x12\x00\x3a",6))return 0;
uint32_t value=0x12003au & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=113;break;}
case 0x2a9f2: { next=0x2a9f6;
if(memcmp(g_rom+pc,"\x61\x00\x00\xaa",4))return 0;
uint32_t target=0x2aa9eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2a9f6u);
next=target;
slot=114;break;}
case 0x2a9f6: { next=0x2a9fc;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x3c\x00\x28",6))return 0;
uint32_t value=0x3c0028u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=115;break;}
case 0x2a9fc: { next=0x2aa02;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x12\x00\x4a",6))return 0;
uint32_t value=0x12004au & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=116;break;}
case 0x2aa02: { next=0x2aa06;
if(memcmp(g_rom+pc,"\x61\x00\x00\x9a",4))return 0;
uint32_t target=0x2aa9eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa06u);
next=target;
slot=117;break;}
case 0x2aa06: { next=0x2aa0c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x08\x00\x00",6))return 0;
uint32_t value=0x80000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=118;break;}
case 0x2aa0c: { next=0x2aa0e;
if(memcmp(g_rom+pc,"\x72\x03",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[1],4);
slot=119;break;}
case 0x2aa0e: { next=0x2aa14;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd8\xc6",6))return 0;
uint32_t target=0x2d8c6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa14u);
next=target;
slot=120;break;}
case 0x2aa14: { next=0x2aa18;
if(memcmp(g_rom+pc,"\x36\x7c\x00\x1e",4))return 0;
uint32_t value=0x1eu & 0xffffu;
g_cpu.A[3]=(uint32_t)(int32_t)(int16_t)value;
slot=121;break;}
case 0x2aa18: { next=0x2aa1c;
if(memcmp(g_rom+pc,"\x61\x00\x00\xb6",4))return 0;
uint32_t target=0x2aad0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa1cu);
next=target;
slot=122;break;}
case 0x2aa1c: { next=0x2aa1e;
if(memcmp(g_rom+pc,"\x65\x04",2))return 0;
next=((g_cpu.SR&1)!=0)?0x2aa22u:next;
slot=123;break;}
case 0x2aa22: { next=0x2aa26;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2aa32u;
slot=124;break;}
case 0x2aa26: { next=0x2aa28;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=125;break;}
case 0x2aa28: { next=0x2aa2c;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=126;break;}
case 0x2aa2c: { next=0x2aa32;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xd7\x4e",6))return 0;
next=0x2d74eu;
slot=127;break;}
case 0x2aa32: { next=0x2aa36;
if(memcmp(g_rom+pc,"\x2f\x28\x00\x14",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[0] + (20)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=128;break;}
case 0x2aa36: { next=0x2aa3c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x97\x7c",6))return 0;
uint32_t target=0x2977cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa3cu);
next=target;
slot=129;break;}
case 0x2aa3c: { next=0x2aa40;
if(memcmp(g_rom+pc,"\x21\x5f\x00\x14",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
m68k_write32((uint32_t)(g_cpu.A[0] + (20)),(uint32_t)(value));
render_nz(value,4);
slot=130;break;}
case 0x2aa40: { next=0x2aa42;
if(memcmp(g_rom+pc,"\x70\xf6",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xf6;
render_nz(g_cpu.D[0],4);
slot=131;break;}
case 0x2aa42: { next=0x2aa44;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=132;break;}
case 0x2aa44: { next=0x2aa4a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa4au);
next=target;
slot=133;break;}
case 0x2aa4a: { next=0x2aa50;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xc8",6))return 0;
uint32_t target=0x289c8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa50u);
next=target;
slot=134;break;}
case 0x2aa50: { next=0x2aa52;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=135;break;}
case 0x2aa52: { next=0x2aa58;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa58u);
next=target;
slot=136;break;}
case 0x2aa58: { next=0x2aa5e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x16\x00\x17",6))return 0;
uint32_t value=0x160017u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=137;break;}
case 0x2aa5e: { next=0x2aa64;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\x72",6))return 0;
uint32_t target=0x28172u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa64u);
next=target;
slot=138;break;}
case 0x2aa64: { next=0x2aa6a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x3a",6))return 0;
uint32_t target=0x2d93au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa6au);
next=target;
slot=139;break;}
case 0x2aa6a: { next=0x2aa6e;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x16",4))return 0;
uint32_t value=0x16u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=140;break;}
case 0x2aa6e: { next=0x2aa78;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x04\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x4u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=141;break;}
case 0x2aa78: { next=0x2aa7e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aa7eu);
next=target;
slot=142;break;}
case 0x2aa7e: { next=0x2aa80;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=143;break;}
case 0x2aa80: { next=0x2aa84;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2aa90u;
slot=144;break;}
case 0x2aa84: { next=0x2aa86;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=145;break;}
case 0x2aa86: { next=0x2aa8a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=146;break;}
case 0x2aa8a: { next=0x2aa90;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=147;break;}
case 0x2aa90: { next=0x2aa96;
if(memcmp(g_rom+pc,"\x4a\xb9\x00\xff\xc4\xb0",6))return 0;
uint32_t value=m68k_read32(0xffc4b0u);
render_nz(value,4);
slot=148;break;}
case 0x2aa96: { next=0x2aa9a;
if(memcmp(g_rom+pc,"\x66\x00\x2d\xd8",4))return 0;
next=((g_cpu.SR&4)==0)?0x2d870u:next;
slot=149;break;}
case 0x2aa9a: { next=0x2aa9e;
if(memcmp(g_rom+pc,"\x60\x00\x2d\xd4",4))return 0;
next=(1)?0x2d870u:next;
slot=150;break;}
case 0x2aa9e: { next=0x2aaa2;
if(memcmp(g_rom+pc,"\x4c\xdf\x08\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=151;break;}
case 0x2aaa2: { next=0x2aaa6;
if(memcmp(g_rom+pc,"\x48\xe7\x00\x80",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.A[0]);
g_cpu.A[7]=base;
slot=152;break;}
case 0x2aaa6: { next=0x2aaa8;
if(memcmp(g_rom+pc,"\x20\x4a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffffffu;
g_cpu.A[0]=value;
slot=153;break;}
case 0x2aaa8: { next=0x2aaac;
if(memcmp(g_rom+pc,"\x48\xe7\x60\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
g_cpu.A[7]=base;
slot=154;break;}
case 0x2aaac: { next=0x2aab2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aab2u);
next=target;
slot=155;break;}
case 0x2aab2: { next=0x2aab6;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x06",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=156;break;}
case 0x2aab6: { next=0x2aaba;
if(memcmp(g_rom+pc,"\x4c\xdf\x01\x00",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=157;break;}
case 0x2aaba: { next=0x2aabc;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=158;break;}
case 0x2aabc: { next=0x2aac2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xda\x66",6))return 0;
uint32_t target=0x2da66u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aac2u);
next=target;
slot=159;break;}
case 0x2aac2: { next=0x2aac6;
if(memcmp(g_rom+pc,"\x65\x00\xff\x6e",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2aa32u:next;
slot=160;break;}
case 0x2aac6: { next=0x2aac8;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=161;break;}
case 0x2aac8: { next=0x2aace;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aaceu);
next=target;
slot=162;break;}
case 0x2aace: { next=0x2aad0;
if(memcmp(g_rom+pc,"\x4e\xd3",2))return 0;
next=(uint32_t)(g_cpu.A[3] + (0));
slot=163;break;}
case 0x2aad0: { next=0x2aad2;
if(memcmp(g_rom+pc,"\x2f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=164;break;}
case 0x2aad2: { next=0x2aad8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\x2a",6))return 0;
uint32_t target=0x2922au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2aad8u);
next=target;
slot=165;break;}
case 0x2aad8: { next=0x2aada;
if(memcmp(g_rom+pc,"\x32\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=166;break;}
case 0x2aada: { next=0x2aadc;
if(memcmp(g_rom+pc,"\x20\x1f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=167;break;}
case 0x2aadc: { next=0x2aae0;
if(memcmp(g_rom+pc,"\x04\x41\x00\x13",4))return 0;
uint32_t b=0x13u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=168;break;}
case 0x2aae0: { next=0x2aae4;
if(memcmp(g_rom+pc,"\x6f\x00\x2f\x70",4))return 0;
next=((g_cpu.SR&4) || (((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0x2da52u:next;
slot=169;break;}
case 0x2aae4: { next=0x2aae8;
if(memcmp(g_rom+pc,"\x60\x00\x2f\x66",4))return 0;
next=(1)?0x2da4cu:next;
slot=170;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions78_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions78_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions78_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
