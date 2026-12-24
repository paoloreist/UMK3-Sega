/* AUTO-GENERATED static C. See generate_action58.py and ACTION58_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_action58_instructions;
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

static const unsigned pcs[]={0x1e5c6,0x1e5c8,0x1e5cc,0x1e5ce,0x1e5d2,0x1e5d4,0x1e5d8,0x1e5da,0x1e5de,0x1e5e0,0x1e608,0x1e60a,0x1e60e,0x1e610,0x1e616,0x1e618,0x1e61e,0x1e620,0x1e626,0x1e628,0x1e62e,0x1e630,0x1e636,0x1e656,0x1e658,0x1e680,0x1e682,0x1e68c,0x1e68e,0x1e690,0x1e692,0x1e6a4,0x1e6a6,0x1e6a8,0x1e6aa,0x1e6b2,0x1e6b4,0x1e6b8,0x1e6ba,0x1e6be,0x1e6c0,0x1e6c4,0x1e6c6,0x1e6ca,0x1e6cc,0x1e6d0,0x1e6d2,0x1e6d6,0x1e6d8,0x1e6dc,0x1e6de,0x1e6e2,0x1e6e4,0x1e6f0,0x1e6f2,0x1e708,0x1e70a,0x1e75c,0x1e75e,0x1e768,0x1e76a,0x1e76e,0x1e770,0x1e772,0x1e774,0x1e776,0x1e778,0x1e77e,0x1e780,0x1e782,0x1e784,0x1e786,0x1e788,0x1e78a,0x1e78c,0x1e78e,0x1e790,0x1e794,0x1e796,0x1e79a,0x1e79c,0x1e7a0,0x1e7a2,0x1e7a6,0x1e7a8,0x1e7ac,0x1e7ae,0x1e7b2,0x1e7b4,0x1e7b8,0x1e7ba,0x1e7be,0x1e7c0,0x1e7c4,0x1e7c6,0x1e7ca,0x1e7cc,0x1e7d6,0x1e7d8,0x1e7dc,0x1e7de,0x1e7e2,0x1e7e4,0x1e7ee,0x1f012,0x1f018,0x1f01c,0x1f022,0x1f026,0x1f02c,0x1f03a,0x1f040,0x1f044,0x1f04a,0x1f04e,0x1f054,0x1f058,0x1f05e,0x1f062,0x1f068,0x1f086,0x1f08c,0x1f090,0x1f096,0x1f09a,0x1f0a0,0x1f0a4,0x1f0aa,0x1f0ae,0x1f0b4,0x1f0b8,0x1f0be,0x1f0cc,0x1f0d2,0x1f0d6,0x1f0dc,0x1f0ea,0x1f0f0,0x1f0f4,0x1f0f6,0x1f0fc,0x1f102,0x1f10a,0x1f110,0x1f116,0x1f11c,0x1f11e,0x1f124,0x1f126,0x1f12c,0x1f132,0x1f134,0x1f138,0x1f13a,0x1f13e,0x21eba,0x21ebc,0x21ebe,0x21ec0,0x21ec6,0x21eca,0x21ed2,0x21edc,0x21ee0,0x21ee4,0x21eea,0x21eee,0x21ef8,0x21efe,0x21f06,0x21f0e,0x5684e,0x56854,0x5685a,0x56860,0x56864,0x56866,0x5686a};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_action58_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x1f0f6:return 2;case 0x1f110:return 2;case 0x1f116:return 2;case 0x1f11e:return 2;case 0x1f126:return 2;case 0x1f12c:return 2;case 0x21ec0:return 2;case 0x21ee4:return 2;case 0x21ef8:return 2;case 0x5684e:return 2;case 0x56854:return 2;case 0x5685a:return 2;default:return 0;}}
int umk3_native_action58_step(unsigned pc){if(pc<0x1e5c6||pc>0x5686a)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x1e5c6: { next=0x1e5c8;
if(memcmp(g_rom+pc,"\x70\x1c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1c;
render_nz(g_cpu.D[0],4);
slot=0;break;}
case 0x1e5c8: { next=0x1e5cc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x6e",4))return 0;
next=(1)?0x1e638u:next;
slot=1;break;}
case 0x1e5cc: { next=0x1e5ce;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=2;break;}
case 0x1e5ce: { next=0x1e5d2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x68",4))return 0;
next=(1)?0x1e638u:next;
slot=3;break;}
case 0x1e5d2: { next=0x1e5d4;
if(memcmp(g_rom+pc,"\x70\x1a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[0],4);
slot=4;break;}
case 0x1e5d4: { next=0x1e5d8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x62",4))return 0;
next=(1)?0x1e638u:next;
slot=5;break;}
case 0x1e5d8: { next=0x1e5da;
if(memcmp(g_rom+pc,"\x70\x19",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x19;
render_nz(g_cpu.D[0],4);
slot=6;break;}
case 0x1e5da: { next=0x1e5de;
if(memcmp(g_rom+pc,"\x60\x00\x00\x5c",4))return 0;
next=(1)?0x1e638u:next;
slot=7;break;}
case 0x1e5de: { next=0x1e5e0;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=8;break;}
case 0x1e5e0: { next=0x1e5e2;
if(memcmp(g_rom+pc,"\x60\x56",2))return 0;
next=(1)?0x1e638u:next;
slot=9;break;}
case 0x1e608: { next=0x1e60a;
if(memcmp(g_rom+pc,"\x70\x0b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xb;
render_nz(g_cpu.D[0],4);
slot=10;break;}
case 0x1e60a: { next=0x1e60e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2c",4))return 0;
next=(1)?0x1e638u:next;
slot=11;break;}
case 0x1e60e: { next=0x1e610;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=12;break;}
case 0x1e610: { next=0x1e612;
if(memcmp(g_rom+pc,"\x60\x26",2))return 0;
next=(1)?0x1e638u:next;
slot=13;break;}
case 0x1e616: { next=0x1e618;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=14;break;}
case 0x1e618: { next=0x1e61a;
if(memcmp(g_rom+pc,"\x60\x1e",2))return 0;
next=(1)?0x1e638u:next;
slot=15;break;}
case 0x1e61e: { next=0x1e620;
if(memcmp(g_rom+pc,"\x70\x06",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x6;
render_nz(g_cpu.D[0],4);
slot=16;break;}
case 0x1e620: { next=0x1e622;
if(memcmp(g_rom+pc,"\x60\x16",2))return 0;
next=(1)?0x1e638u:next;
slot=17;break;}
case 0x1e626: { next=0x1e628;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=18;break;}
case 0x1e628: { next=0x1e62a;
if(memcmp(g_rom+pc,"\x60\x0e",2))return 0;
next=(1)?0x1e638u:next;
slot=19;break;}
case 0x1e62e: { next=0x1e630;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=20;break;}
case 0x1e630: { next=0x1e632;
if(memcmp(g_rom+pc,"\x60\x06",2))return 0;
next=(1)?0x1e638u:next;
slot=21;break;}
case 0x1e636: { next=0x1e638;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=22;break;}
case 0x1e656: { next=0x1e658;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=23;break;}
case 0x1e658: { next=0x1e65c;
if(memcmp(g_rom+pc,"\x60\x00\x00\x90",4))return 0;
next=(1)?0x1e6eau:next;
slot=24;break;}
case 0x1e680: { next=0x1e682;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=25;break;}
case 0x1e682: { next=0x1e684;
if(memcmp(g_rom+pc,"\x60\x66",2))return 0;
next=(1)?0x1e6eau:next;
slot=26;break;}
case 0x1e68c: { next=0x1e68e;
if(memcmp(g_rom+pc,"\x70\x0c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xc;
render_nz(g_cpu.D[0],4);
slot=27;break;}
case 0x1e68e: { next=0x1e690;
if(memcmp(g_rom+pc,"\x60\x5a",2))return 0;
next=(1)?0x1e6eau:next;
slot=28;break;}
case 0x1e690: { next=0x1e692;
if(memcmp(g_rom+pc,"\x70\x0d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xd;
render_nz(g_cpu.D[0],4);
slot=29;break;}
case 0x1e692: { next=0x1e694;
if(memcmp(g_rom+pc,"\x60\x56",2))return 0;
next=(1)?0x1e6eau:next;
slot=30;break;}
case 0x1e6a4: { next=0x1e6a6;
if(memcmp(g_rom+pc,"\x70\x12",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x12;
render_nz(g_cpu.D[0],4);
slot=31;break;}
case 0x1e6a6: { next=0x1e6a8;
if(memcmp(g_rom+pc,"\x60\x42",2))return 0;
next=(1)?0x1e6eau:next;
slot=32;break;}
case 0x1e6a8: { next=0x1e6aa;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=33;break;}
case 0x1e6aa: { next=0x1e6ac;
if(memcmp(g_rom+pc,"\x60\x3e",2))return 0;
next=(1)?0x1e6eau:next;
slot=34;break;}
case 0x1e6b2: { next=0x1e6b4;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=35;break;}
case 0x1e6b4: { next=0x1e6b8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x34",4))return 0;
next=(1)?0x1e6eau:next;
slot=36;break;}
case 0x1e6b8: { next=0x1e6ba;
if(memcmp(g_rom+pc,"\x70\x16",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[0],4);
slot=37;break;}
case 0x1e6ba: { next=0x1e6be;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2e",4))return 0;
next=(1)?0x1e6eau:next;
slot=38;break;}
case 0x1e6be: { next=0x1e6c0;
if(memcmp(g_rom+pc,"\x70\x17",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x17;
render_nz(g_cpu.D[0],4);
slot=39;break;}
case 0x1e6c0: { next=0x1e6c4;
if(memcmp(g_rom+pc,"\x60\x00\x00\x28",4))return 0;
next=(1)?0x1e6eau:next;
slot=40;break;}
case 0x1e6c4: { next=0x1e6c6;
if(memcmp(g_rom+pc,"\x70\x18",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x18;
render_nz(g_cpu.D[0],4);
slot=41;break;}
case 0x1e6c6: { next=0x1e6ca;
if(memcmp(g_rom+pc,"\x60\x00\x00\x22",4))return 0;
next=(1)?0x1e6eau:next;
slot=42;break;}
case 0x1e6ca: { next=0x1e6cc;
if(memcmp(g_rom+pc,"\x70\x19",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x19;
render_nz(g_cpu.D[0],4);
slot=43;break;}
case 0x1e6cc: { next=0x1e6d0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x1c",4))return 0;
next=(1)?0x1e6eau:next;
slot=44;break;}
case 0x1e6d0: { next=0x1e6d2;
if(memcmp(g_rom+pc,"\x70\x1a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[0],4);
slot=45;break;}
case 0x1e6d2: { next=0x1e6d6;
if(memcmp(g_rom+pc,"\x60\x00\x00\x16",4))return 0;
next=(1)?0x1e6eau:next;
slot=46;break;}
case 0x1e6d6: { next=0x1e6d8;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=47;break;}
case 0x1e6d8: { next=0x1e6dc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x10",4))return 0;
next=(1)?0x1e6eau:next;
slot=48;break;}
case 0x1e6dc: { next=0x1e6de;
if(memcmp(g_rom+pc,"\x70\x1c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1c;
render_nz(g_cpu.D[0],4);
slot=49;break;}
case 0x1e6de: { next=0x1e6e2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x0a",4))return 0;
next=(1)?0x1e6eau:next;
slot=50;break;}
case 0x1e6e2: { next=0x1e6e4;
if(memcmp(g_rom+pc,"\x70\x1d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1d;
render_nz(g_cpu.D[0],4);
slot=51;break;}
case 0x1e6e4: { next=0x1e6e8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x04",4))return 0;
next=(1)?0x1e6eau:next;
slot=52;break;}
case 0x1e6f0: { next=0x1e6f2;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=53;break;}
case 0x1e6f2: { next=0x1e6f6;
if(memcmp(g_rom+pc,"\x60\x00\x00\xfc",4))return 0;
next=(1)?0x1e7f0u:next;
slot=54;break;}
case 0x1e708: { next=0x1e70a;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=55;break;}
case 0x1e70a: { next=0x1e70e;
if(memcmp(g_rom+pc,"\x60\x00\x00\xe4",4))return 0;
next=(1)?0x1e7f0u:next;
slot=56;break;}
case 0x1e75c: { next=0x1e75e;
if(memcmp(g_rom+pc,"\x70\x12",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x12;
render_nz(g_cpu.D[0],4);
slot=57;break;}
case 0x1e75e: { next=0x1e762;
if(memcmp(g_rom+pc,"\x60\x00\x00\x90",4))return 0;
next=(1)?0x1e7f0u:next;
slot=58;break;}
case 0x1e768: { next=0x1e76a;
if(memcmp(g_rom+pc,"\x70\x14",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x14;
render_nz(g_cpu.D[0],4);
slot=59;break;}
case 0x1e76a: { next=0x1e76e;
if(memcmp(g_rom+pc,"\x60\x00\x00\x84",4))return 0;
next=(1)?0x1e7f0u:next;
slot=60;break;}
case 0x1e76e: { next=0x1e770;
if(memcmp(g_rom+pc,"\x70\x15",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x15;
render_nz(g_cpu.D[0],4);
slot=61;break;}
case 0x1e770: { next=0x1e772;
if(memcmp(g_rom+pc,"\x60\x7e",2))return 0;
next=(1)?0x1e7f0u:next;
slot=62;break;}
case 0x1e772: { next=0x1e774;
if(memcmp(g_rom+pc,"\x70\x16",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x16;
render_nz(g_cpu.D[0],4);
slot=63;break;}
case 0x1e774: { next=0x1e776;
if(memcmp(g_rom+pc,"\x60\x7a",2))return 0;
next=(1)?0x1e7f0u:next;
slot=64;break;}
case 0x1e776: { next=0x1e778;
if(memcmp(g_rom+pc,"\x70\x17",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x17;
render_nz(g_cpu.D[0],4);
slot=65;break;}
case 0x1e778: { next=0x1e77a;
if(memcmp(g_rom+pc,"\x60\x76",2))return 0;
next=(1)?0x1e7f0u:next;
slot=66;break;}
case 0x1e77e: { next=0x1e780;
if(memcmp(g_rom+pc,"\x70\x19",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x19;
render_nz(g_cpu.D[0],4);
slot=67;break;}
case 0x1e780: { next=0x1e782;
if(memcmp(g_rom+pc,"\x60\x6e",2))return 0;
next=(1)?0x1e7f0u:next;
slot=68;break;}
case 0x1e782: { next=0x1e784;
if(memcmp(g_rom+pc,"\x70\x1a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1a;
render_nz(g_cpu.D[0],4);
slot=69;break;}
case 0x1e784: { next=0x1e786;
if(memcmp(g_rom+pc,"\x60\x6a",2))return 0;
next=(1)?0x1e7f0u:next;
slot=70;break;}
case 0x1e786: { next=0x1e788;
if(memcmp(g_rom+pc,"\x70\x1b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1b;
render_nz(g_cpu.D[0],4);
slot=71;break;}
case 0x1e788: { next=0x1e78a;
if(memcmp(g_rom+pc,"\x60\x66",2))return 0;
next=(1)?0x1e7f0u:next;
slot=72;break;}
case 0x1e78a: { next=0x1e78c;
if(memcmp(g_rom+pc,"\x70\x1c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1c;
render_nz(g_cpu.D[0],4);
slot=73;break;}
case 0x1e78c: { next=0x1e78e;
if(memcmp(g_rom+pc,"\x60\x62",2))return 0;
next=(1)?0x1e7f0u:next;
slot=74;break;}
case 0x1e78e: { next=0x1e790;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=75;break;}
case 0x1e790: { next=0x1e794;
if(memcmp(g_rom+pc,"\x60\x00\x00\x5e",4))return 0;
next=(1)?0x1e7f0u:next;
slot=76;break;}
case 0x1e794: { next=0x1e796;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=77;break;}
case 0x1e796: { next=0x1e79a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x58",4))return 0;
next=(1)?0x1e7f0u:next;
slot=78;break;}
case 0x1e79a: { next=0x1e79c;
if(memcmp(g_rom+pc,"\x70\x21",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x21;
render_nz(g_cpu.D[0],4);
slot=79;break;}
case 0x1e79c: { next=0x1e7a0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x52",4))return 0;
next=(1)?0x1e7f0u:next;
slot=80;break;}
case 0x1e7a0: { next=0x1e7a2;
if(memcmp(g_rom+pc,"\x70\x22",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x22;
render_nz(g_cpu.D[0],4);
slot=81;break;}
case 0x1e7a2: { next=0x1e7a6;
if(memcmp(g_rom+pc,"\x60\x00\x00\x4c",4))return 0;
next=(1)?0x1e7f0u:next;
slot=82;break;}
case 0x1e7a6: { next=0x1e7a8;
if(memcmp(g_rom+pc,"\x70\x23",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x23;
render_nz(g_cpu.D[0],4);
slot=83;break;}
case 0x1e7a8: { next=0x1e7ac;
if(memcmp(g_rom+pc,"\x60\x00\x00\x46",4))return 0;
next=(1)?0x1e7f0u:next;
slot=84;break;}
case 0x1e7ac: { next=0x1e7ae;
if(memcmp(g_rom+pc,"\x70\x24",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x24;
render_nz(g_cpu.D[0],4);
slot=85;break;}
case 0x1e7ae: { next=0x1e7b2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x40",4))return 0;
next=(1)?0x1e7f0u:next;
slot=86;break;}
case 0x1e7b2: { next=0x1e7b4;
if(memcmp(g_rom+pc,"\x70\x25",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x25;
render_nz(g_cpu.D[0],4);
slot=87;break;}
case 0x1e7b4: { next=0x1e7b8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x3a",4))return 0;
next=(1)?0x1e7f0u:next;
slot=88;break;}
case 0x1e7b8: { next=0x1e7ba;
if(memcmp(g_rom+pc,"\x70\x26",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x26;
render_nz(g_cpu.D[0],4);
slot=89;break;}
case 0x1e7ba: { next=0x1e7be;
if(memcmp(g_rom+pc,"\x60\x00\x00\x34",4))return 0;
next=(1)?0x1e7f0u:next;
slot=90;break;}
case 0x1e7be: { next=0x1e7c0;
if(memcmp(g_rom+pc,"\x70\x27",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x27;
render_nz(g_cpu.D[0],4);
slot=91;break;}
case 0x1e7c0: { next=0x1e7c4;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2e",4))return 0;
next=(1)?0x1e7f0u:next;
slot=92;break;}
case 0x1e7c4: { next=0x1e7c6;
if(memcmp(g_rom+pc,"\x70\x28",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x28;
render_nz(g_cpu.D[0],4);
slot=93;break;}
case 0x1e7c6: { next=0x1e7ca;
if(memcmp(g_rom+pc,"\x60\x00\x00\x28",4))return 0;
next=(1)?0x1e7f0u:next;
slot=94;break;}
case 0x1e7ca: { next=0x1e7cc;
if(memcmp(g_rom+pc,"\x70\x29",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x29;
render_nz(g_cpu.D[0],4);
slot=95;break;}
case 0x1e7cc: { next=0x1e7d0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x22",4))return 0;
next=(1)?0x1e7f0u:next;
slot=96;break;}
case 0x1e7d6: { next=0x1e7d8;
if(memcmp(g_rom+pc,"\x70\x2b",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2b;
render_nz(g_cpu.D[0],4);
slot=97;break;}
case 0x1e7d8: { next=0x1e7dc;
if(memcmp(g_rom+pc,"\x60\x00\x00\x16",4))return 0;
next=(1)?0x1e7f0u:next;
slot=98;break;}
case 0x1e7dc: { next=0x1e7de;
if(memcmp(g_rom+pc,"\x70\x2c",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2c;
render_nz(g_cpu.D[0],4);
slot=99;break;}
case 0x1e7de: { next=0x1e7e2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x10",4))return 0;
next=(1)?0x1e7f0u:next;
slot=100;break;}
case 0x1e7e2: { next=0x1e7e4;
if(memcmp(g_rom+pc,"\x70\x2d",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2d;
render_nz(g_cpu.D[0],4);
slot=101;break;}
case 0x1e7e4: { next=0x1e7e8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x0a",4))return 0;
next=(1)?0x1e7f0u:next;
slot=102;break;}
case 0x1e7ee: { next=0x1e7f0;
if(memcmp(g_rom+pc,"\x70\x2f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2f;
render_nz(g_cpu.D[0],4);
slot=103;break;}
case 0x1f012: { next=0x1f018;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x17",6))return 0;
uint32_t value=0x17u & 0xffffffffu;
g_cpu.A[1]=value;
slot=104;break;}
case 0x1f018: { next=0x1f01c;
if(memcmp(g_rom+pc,"\x60\x00\x00\xf0",4))return 0;
next=(1)?0x1f10au:next;
slot=105;break;}
case 0x1f01c: { next=0x1f022;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x18",6))return 0;
uint32_t value=0x18u & 0xffffffffu;
g_cpu.A[1]=value;
slot=106;break;}
case 0x1f022: { next=0x1f026;
if(memcmp(g_rom+pc,"\x60\x00\x00\xe6",4))return 0;
next=(1)?0x1f10au:next;
slot=107;break;}
case 0x1f026: { next=0x1f02c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0f",6))return 0;
uint32_t value=0xfu & 0xffffffffu;
g_cpu.A[1]=value;
slot=108;break;}
case 0x1f02c: { next=0x1f030;
if(memcmp(g_rom+pc,"\x60\x00\x00\xdc",4))return 0;
next=(1)?0x1f10au:next;
slot=109;break;}
case 0x1f03a: { next=0x1f040;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x11",6))return 0;
uint32_t value=0x11u & 0xffffffffu;
g_cpu.A[1]=value;
slot=110;break;}
case 0x1f040: { next=0x1f044;
if(memcmp(g_rom+pc,"\x60\x00\x00\xc8",4))return 0;
next=(1)?0x1f10au:next;
slot=111;break;}
case 0x1f044: { next=0x1f04a;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x12",6))return 0;
uint32_t value=0x12u & 0xffffffffu;
g_cpu.A[1]=value;
slot=112;break;}
case 0x1f04a: { next=0x1f04e;
if(memcmp(g_rom+pc,"\x60\x00\x00\xbe",4))return 0;
next=(1)?0x1f10au:next;
slot=113;break;}
case 0x1f04e: { next=0x1f054;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x13",6))return 0;
uint32_t value=0x13u & 0xffffffffu;
g_cpu.A[1]=value;
slot=114;break;}
case 0x1f054: { next=0x1f058;
if(memcmp(g_rom+pc,"\x60\x00\x00\xb4",4))return 0;
next=(1)?0x1f10au:next;
slot=115;break;}
case 0x1f058: { next=0x1f05e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x14",6))return 0;
uint32_t value=0x14u & 0xffffffffu;
g_cpu.A[1]=value;
slot=116;break;}
case 0x1f05e: { next=0x1f062;
if(memcmp(g_rom+pc,"\x60\x00\x00\xaa",4))return 0;
next=(1)?0x1f10au:next;
slot=117;break;}
case 0x1f062: { next=0x1f068;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x15",6))return 0;
uint32_t value=0x15u & 0xffffffffu;
g_cpu.A[1]=value;
slot=118;break;}
case 0x1f068: { next=0x1f06c;
if(memcmp(g_rom+pc,"\x60\x00\x00\xa0",4))return 0;
next=(1)?0x1f10au:next;
slot=119;break;}
case 0x1f086: { next=0x1f08c;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x02",6))return 0;
uint32_t value=0x2u & 0xffffffffu;
g_cpu.A[1]=value;
slot=120;break;}
case 0x1f08c: { next=0x1f090;
if(memcmp(g_rom+pc,"\x60\x00\x00\x7c",4))return 0;
next=(1)?0x1f10au:next;
slot=121;break;}
case 0x1f090: { next=0x1f096;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x03",6))return 0;
uint32_t value=0x3u & 0xffffffffu;
g_cpu.A[1]=value;
slot=122;break;}
case 0x1f096: { next=0x1f09a;
if(memcmp(g_rom+pc,"\x60\x00\x00\x72",4))return 0;
next=(1)?0x1f10au:next;
slot=123;break;}
case 0x1f09a: { next=0x1f0a0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[1]=value;
slot=124;break;}
case 0x1f0a0: { next=0x1f0a4;
if(memcmp(g_rom+pc,"\x60\x00\x00\x68",4))return 0;
next=(1)?0x1f10au:next;
slot=125;break;}
case 0x1f0a4: { next=0x1f0aa;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x05",6))return 0;
uint32_t value=0x5u & 0xffffffffu;
g_cpu.A[1]=value;
slot=126;break;}
case 0x1f0aa: { next=0x1f0ae;
if(memcmp(g_rom+pc,"\x60\x00\x00\x5e",4))return 0;
next=(1)?0x1f10au:next;
slot=127;break;}
case 0x1f0ae: { next=0x1f0b4;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x06",6))return 0;
uint32_t value=0x6u & 0xffffffffu;
g_cpu.A[1]=value;
slot=128;break;}
case 0x1f0b4: { next=0x1f0b8;
if(memcmp(g_rom+pc,"\x60\x00\x00\x54",4))return 0;
next=(1)?0x1f10au:next;
slot=129;break;}
case 0x1f0b8: { next=0x1f0be;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x07",6))return 0;
uint32_t value=0x7u & 0xffffffffu;
g_cpu.A[1]=value;
slot=130;break;}
case 0x1f0be: { next=0x1f0c2;
if(memcmp(g_rom+pc,"\x60\x00\x00\x4a",4))return 0;
next=(1)?0x1f10au:next;
slot=131;break;}
case 0x1f0cc: { next=0x1f0d2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x09",6))return 0;
uint32_t value=0x9u & 0xffffffffu;
g_cpu.A[1]=value;
slot=132;break;}
case 0x1f0d2: { next=0x1f0d6;
if(memcmp(g_rom+pc,"\x60\x00\x00\x36",4))return 0;
next=(1)?0x1f10au:next;
slot=133;break;}
case 0x1f0d6: { next=0x1f0dc;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[1]=value;
slot=134;break;}
case 0x1f0dc: { next=0x1f0e0;
if(memcmp(g_rom+pc,"\x60\x00\x00\x2c",4))return 0;
next=(1)?0x1f10au:next;
slot=135;break;}
case 0x1f0ea: { next=0x1f0f0;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0d",6))return 0;
uint32_t value=0xdu & 0xffffffffu;
g_cpu.A[1]=value;
slot=136;break;}
case 0x1f0f0: { next=0x1f0f4;
if(memcmp(g_rom+pc,"\x60\x00\x00\x18",4))return 0;
next=(1)?0x1f10au:next;
slot=137;break;}
case 0x1f0f4: { next=0x1f0f6;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=138;break;}
case 0x1f0f6: { next=0x1f0fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x03\x1c\x3e",6))return 0;
uint32_t target=0x31c3eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f0fcu);
next=target;
slot=139;break;}
case 0x1f0fc: { next=0x1f102;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0e",6))return 0;
uint32_t value=0xeu & 0xffffffffu;
g_cpu.A[1]=value;
slot=140;break;}
case 0x1f102: { next=0x1f106;
if(memcmp(g_rom+pc,"\x60\x00\x00\x06",4))return 0;
next=(1)?0x1f10au:next;
slot=141;break;}
case 0x1f10a: { next=0x1f110;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x00\x04\x01",6))return 0;
uint32_t value=0x401u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=142;break;}
case 0x1f110: { next=0x1f116;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xf1\x94",6))return 0;
uint32_t target=0x1f194u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f116u);
next=target;
slot=143;break;}
case 0x1f116: { next=0x1f11c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f11cu);
next=target;
slot=144;break;}
case 0x1f11c: { next=0x1f11e;
if(memcmp(g_rom+pc,"\x70\x04",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x4;
render_nz(g_cpu.D[0],4);
slot=145;break;}
case 0x1f11e: { next=0x1f124;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x81\xa4",6))return 0;
uint32_t target=0x281a4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f124u);
next=target;
slot=146;break;}
case 0x1f124: { next=0x1f126;
if(memcmp(g_rom+pc,"\x29\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=147;break;}
case 0x1f126: { next=0x1f12c;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x7e",6))return 0;
uint32_t target=0x1477eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f12cu);
next=target;
slot=148;break;}
case 0x1f12c: { next=0x1f132;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x1f132u);
next=target;
slot=149;break;}
case 0x1f132: { next=0x1f134;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=150;break;}
case 0x1f134: { next=0x1f138;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1f144u;
slot=151;break;}
case 0x1f138: { next=0x1f13a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=152;break;}
case 0x1f13a: { next=0x1f13e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=153;break;}
case 0x1f13e: { next=0x1f144;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=154;break;}
case 0x21eba: { next=0x21ebc;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=155;break;}
case 0x21ebc: { next=0x21ebe;
if(memcmp(g_rom+pc,"\x46\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
g_cpu.D[1]=~value;
render_nz(~value,4);
slot=156;break;}
case 0x21ebe: { next=0x21ec0;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=157;break;}
case 0x21ec0: { next=0x21ec6;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x45\x6a",6))return 0;
uint32_t target=0x1456au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21ec6u);
next=target;
slot=158;break;}
case 0x21ec6: { next=0x21eca;
if(memcmp(g_rom+pc,"\x67\x00\xff\xec",4))return 0;
next=((g_cpu.SR&4)!=0)?0x21eb4u:next;
slot=159;break;}
case 0x21eca: { next=0x21ed2;
if(memcmp(g_rom+pc,"\x23\xf6\x08\x1c\x00\xff\xc4\xa0",8))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (28)));
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=160;break;}
case 0x21ed2: { next=0x21edc;
if(memcmp(g_rom+pc,"\x0c\xb9\x00\x01\x29\xac\x00\xff\xc4\xa0",10))return 0;
uint32_t b=0x129acu & 0xffffffffu;
uint32_t a=m68k_read32(0xffc4a0u);
uint32_t value=a-b;
render_arith(a,b,value,4,0,1);
slot=161;break;}
case 0x21edc: { next=0x21ee0;
if(memcmp(g_rom+pc,"\x66\x00\xff\xd6",4))return 0;
next=((g_cpu.SR&4)==0)?0x21eb4u:next;
slot=162;break;}
case 0x21ee0: { next=0x21ee4;
if(memcmp(g_rom+pc,"\x60\x00\xff\xcc",4))return 0;
next=(1)?0x21eaeu:next;
slot=163;break;}
case 0x21ee4: { next=0x21eea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x1e\xba",6))return 0;
uint32_t target=0x21ebau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21eeau);
next=target;
slot=164;break;}
case 0x21eea: { next=0x21eee;
if(memcmp(g_rom+pc,"\x64\x00\x66\xdc",4))return 0;
next=((g_cpu.SR&1)==0)?0x285c8u:next;
slot=165;break;}
case 0x21eee: { next=0x21ef8;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x05\x67\x4e\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x5674eu & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=166;break;}
case 0x21ef8: { next=0x21efe;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x95\xba",6))return 0;
uint32_t target=0x295bau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x21efeu);
next=target;
slot=167;break;}
case 0x21efe: { next=0x21f06;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x03\x00\xff\xf5\x1e",8))return 0;
uint32_t value=0x3u & 0xffffu;
m68k_write16(0xfff51eu,(uint16_t)(value));
render_nz(value,2);
slot=168;break;}
case 0x21f06: { next=0x21f0e;
if(memcmp(g_rom+pc,"\x33\xfc\x00\x01\x00\xff\xf5\xb8",8))return 0;
uint32_t value=0x1u & 0xffffu;
m68k_write16(0xfff5b8u,(uint16_t)(value));
render_nz(value,2);
slot=169;break;}
case 0x21f0e: { next=0x21f14;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x05\x68\x4e",6))return 0;
next=0x5684eu;
slot=170;break;}
case 0x5684e: { next=0x56854;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x92\xde",6))return 0;
uint32_t target=0x292deu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56854u);
next=target;
slot=171;break;}
case 0x56854: { next=0x5685a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x5685au);
next=target;
slot=172;break;}
case 0x5685a: { next=0x56860;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xb8\xb0",6))return 0;
uint32_t target=0x1b8b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56860u);
next=target;
slot=173;break;}
case 0x56860: { next=0x56864;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x56870u;
slot=174;break;}
case 0x56864: { next=0x56866;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=175;break;}
case 0x56866: { next=0x5686a;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=176;break;}
case 0x5686a: { next=0x56870;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x8c\x22",6))return 0;
next=0x28c22u;
slot=177;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_action58_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_action58_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("action58_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
