/* AUTO-GENERATED static C. See generate_actions82.py and ACTION82_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_actions82_instructions;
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

static const unsigned pcs[]={0x18cd4,0x18cd8,0x18cdc,0x18cde,0x18ce4,0x18ce8,0x18cea,0x18cec,0x18cf2,0x18cf4,0x18cf8,0x18cfa,0x18cfe,0x19d60,0x19d66,0x1a286,0x1a61a,0x238a2,0x24152,0x24154,0x2415a,0x2415e,0x24162,0x24168,0x2416c,0x24172,0x24178,0x2417c,0x2417e,0x24184,0x2418a,0x24190,0x24196,0x24198,0x2419e,0x241a0,0x241a2,0x241a6,0x241ac,0x241ae,0x241b0,0x241b2,0x241b4,0x241b6,0x241bc,0x241c2,0x241c6,0x241ca,0x241cc,0x241d0,0x241d2,0x241d4,0x241d8,0x241dc,0x241e0,0x241e4,0x241e8,0x241ec,0x241f0,0x241f2,0x241f6,0x24314,0x24464,0x24466,0x2446a,0x2446c,0x24470,0x24814,0x24864,0x249be,0x249c4,0x249ca,0x249ce,0x24a28,0x24a2e,0x24a34,0x24a38,0x24b66,0x24bd6,0x25324,0x254cc,0x255f6,0x255fc,0x25602,0x25606,0x2560c,0x25610,0x2574c,0x25752,0x25758,0x2575e,0x25764,0x25768,0x2576a,0x2576e,0x2582e,0x25b5e,0x25bb4,0x25c0a,0x25c6c,0x25d00,0x25dce,0x261e0,0x2635a,0x29da4,0x29dae,0x29db4,0x29db8,0x29dba,0x29dc0,0x29dc2,0x29dc6,0x29dc8,0x29dcc,0x2e108,0x2e1d8,0x2e1de,0x2e1e2,0x2e1e4,0x2e1e8,0x30138,0x3013e,0x30144,0x3014a,0x3014c,0x30152,0x30158,0x3015e,0x30162,0x30164,0x30168,0x4a2b2,0x4a2b4,0x4a2ba,0x4a2bc,0x4a2c2,0x4a2cc,0x4a2d2,0x4a2d4,0x4a2d6,0x4a2d8,0x4a2da,0x4a2de,0x4a2e0,0x4a2e4,0x4e9a6,0x56c28,0x56c2e,0x56c34};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_actions82_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x18cd4:return 2;case 0x18cde:return 2;case 0x18cec:return 2;case 0x24154:return 2;case 0x24172:return 2;case 0x2417e:return 2;case 0x24198:return 2;case 0x241b6:return 2;case 0x241bc:return 2;case 0x241f0:return 3;case 0x241f6:return 3;case 0x249be:return 2;case 0x249c4:return 2;case 0x24a28:return 2;case 0x24a2e:return 2;case 0x255f6:return 2;case 0x255fc:return 2;case 0x25758:return 2;case 0x29dae:return 2;case 0x29dba:return 2;case 0x3013e:return 2;case 0x30144:return 2;case 0x4a2b4:return 2;case 0x4a2cc:return 2;case 0x56c2e:return 2;default:return 0;}}
int umk3_native_actions82_step(unsigned pc){if(pc<0x18cd4||pc>0x56c34)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x18cd4: { next=0x18cd8;
if(memcmp(g_rom+pc,"\x61\x00\x10\x8a",4))return 0;
uint32_t target=0x19d60u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18cd8u);
next=target;
slot=0;break;}
case 0x18cd8: { next=0x18cdc;
if(memcmp(g_rom+pc,"\x65\x00\x1a\x28",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a702u:next;
slot=1;break;}
case 0x18cdc: { next=0x18cde;
if(memcmp(g_rom+pc,"\x70\x64",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x64;
render_nz(g_cpu.D[0],4);
slot=2;break;}
case 0x18cde: { next=0x18ce4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xae",6))return 0;
uint32_t target=0x289aeu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18ce4u);
next=target;
slot=3;break;}
case 0x18ce4: { next=0x18ce8;
if(memcmp(g_rom+pc,"\x65\x00\x1a\x1c",4))return 0;
next=((g_cpu.SR&1)!=0)?0x1a702u:next;
slot=4;break;}
case 0x18ce8: { next=0x18cea;
if(memcmp(g_rom+pc,"\x70\x20",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[0],4);
slot=5;break;}
case 0x18cea: { next=0x18cec;
if(memcmp(g_rom+pc,"\x72\x20",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x20;
render_nz(g_cpu.D[1],4);
slot=6;break;}
case 0x18cec: { next=0x18cf2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x89\xda",6))return 0;
uint32_t target=0x289dau;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x18cf2u);
next=target;
slot=7;break;}
case 0x18cf2: { next=0x18cf4;
if(memcmp(g_rom+pc,"\x24\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[2]=value;
slot=8;break;}
case 0x18cf4: { next=0x18cf8;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x18d04u;
slot=9;break;}
case 0x18cf8: { next=0x18cfa;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=10;break;}
case 0x18cfa: { next=0x18cfe;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=11;break;}
case 0x18cfe: { next=0x18d04;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x57\xee",6))return 0;
next=0x157eeu;
slot=12;break;}
case 0x19d60: { next=0x19d66;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x01\x9d\x6c",6))return 0;
uint32_t value=0x19d6cu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=13;break;}
case 0x19d66: { next=0x19d6c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x98\xd4",6))return 0;
next=0x298d4u;
slot=14;break;}
case 0x1a286: { next=0x1a28c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=15;break;}
case 0x1a61a: { next=0x1a620;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=16;break;}
case 0x238a2: { next=0x238a8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=17;break;}
case 0x24152: { next=0x24154;
if(memcmp(g_rom+pc,"\x7c\x00",2))return 0;
g_cpu.D[6]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[6],4);
slot=18;break;}
case 0x24154: { next=0x2415a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2415au);
next=target;
slot=19;break;}
case 0x2415a: { next=0x2415e;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xf0",4))return 0;
uint32_t b=0xf0u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=20;break;}
case 0x2415e: { next=0x24162;
if(memcmp(g_rom+pc,"\x62\x00\x00\x08",4))return 0;
next=((g_cpu.SR&5)==0)?0x24168u:next;
slot=21;break;}
case 0x24162: { next=0x24168;
if(memcmp(g_rom+pc,"\x2c\x3c\xff\xff\x00\x00",6))return 0;
uint32_t value=0xffff0000u & 0xffffffffu;
g_cpu.D[6]=value;
render_nz(value,4);
slot=22;break;}
case 0x24168: { next=0x2416c;
if(memcmp(g_rom+pc,"\x21\x46\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[6] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=23;break;}
case 0x2416c: { next=0x24172;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=24;break;}
case 0x24172: { next=0x24178;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x41\xdc",6))return 0;
uint32_t target=0x241dcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24178u);
next=target;
slot=25;break;}
case 0x24178: { next=0x2417c;
if(memcmp(g_rom+pc,"\x65\x00\x00\x04",4))return 0;
next=((g_cpu.SR&1)!=0)?0x2417eu:next;
slot=26;break;}
case 0x2417c: { next=0x2417e;
if(memcmp(g_rom+pc,"\x44\x80",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[0]=value;
slot=27;break;}
case 0x2417e: { next=0x24184;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xdc",6))return 0;
uint32_t target=0x1afdcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24184u);
next=target;
slot=28;break;}
case 0x24184: { next=0x2418a;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x03",6))return 0;
uint32_t value=0x3u & 0xffffffffu;
g_cpu.A[2]=value;
slot=29;break;}
case 0x2418a: { next=0x24190;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x04",6))return 0;
uint32_t value=0x4u & 0xffffffffu;
g_cpu.A[1]=value;
slot=30;break;}
case 0x24190: { next=0x24196;
if(memcmp(g_rom+pc,"\x26\x7c\x00\x00\x00\x40",6))return 0;
uint32_t value=0x40u & 0xffffffffu;
g_cpu.A[3]=value;
slot=31;break;}
case 0x24196: { next=0x24198;
if(memcmp(g_rom+pc,"\x70\x01",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[0],4);
slot=32;break;}
case 0x24198: { next=0x2419e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2419eu);
next=target;
slot=33;break;}
case 0x2419e: { next=0x241a0;
if(memcmp(g_rom+pc,"\x53\x4a",2))return 0;
g_cpu.A[2]-=1;
slot=34;break;}
case 0x241a0: { next=0x241a2;
if(memcmp(g_rom+pc,"\x3e\x0a",2))return 0;
uint32_t value=g_cpu.A[2] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=35;break;}
case 0x241a2: { next=0x241a6;
if(memcmp(g_rom+pc,"\x66\x00\x00\x18",4))return 0;
next=((g_cpu.SR&4)==0)?0x241bcu:next;
slot=36;break;}
case 0x241a6: { next=0x241ac;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x03",6))return 0;
uint32_t value=0x3u & 0xffffffffu;
g_cpu.A[2]=value;
slot=37;break;}
case 0x241ac: { next=0x241ae;
if(memcmp(g_rom+pc,"\x2e\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=38;break;}
case 0x241ae: { next=0x241b0;
if(memcmp(g_rom+pc,"\x44\x87",2))return 0;
uint32_t b=g_cpu.D[7] & 0xffffffffu;
uint32_t a=0;
uint32_t value=a-b;
render_arith(a,b,value,4,0,0);
g_cpu.D[7]=value;
slot=39;break;}
case 0x241b0: { next=0x241b2;
if(memcmp(g_rom+pc,"\x22\x47",2))return 0;
uint32_t value=g_cpu.D[7] & 0xffffffffu;
g_cpu.A[1]=value;
slot=40;break;}
case 0x241b2: { next=0x241b4;
if(memcmp(g_rom+pc,"\x20\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=41;break;}
case 0x241b4: { next=0x241b6;
if(memcmp(g_rom+pc,"\x22\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=42;break;}
case 0x241b6: { next=0x241bc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xc3\x5e",6))return 0;
uint32_t target=0x1c35eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x241bcu);
next=target;
slot=43;break;}
case 0x241bc: { next=0x241c2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x8c",6))return 0;
uint32_t target=0x2918cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x241c2u);
next=target;
slot=44;break;}
case 0x241c2: { next=0x241c6;
if(memcmp(g_rom+pc,"\x0c\x40\x00\xf0",4))return 0;
uint32_t b=0xf0u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=45;break;}
case 0x241c6: { next=0x241ca;
if(memcmp(g_rom+pc,"\x63\x00\x00\x08",4))return 0;
next=((g_cpu.SR&5)!=0)?0x241d0u:next;
slot=46;break;}
case 0x241ca: { next=0x241cc;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=47;break;}
case 0x241cc: { next=0x241d0;
if(memcmp(g_rom+pc,"\x21\x40\x00\x0c",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (12)),(uint32_t)(value));
render_nz(value,4);
slot=48;break;}
case 0x241d0: { next=0x241d2;
if(memcmp(g_rom+pc,"\x53\x4b",2))return 0;
g_cpu.A[3]-=1;
slot=49;break;}
case 0x241d2: { next=0x241d4;
if(memcmp(g_rom+pc,"\x3e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffu;
g_cpu.D[7]=(g_cpu.D[7]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=50;break;}
case 0x241d4: { next=0x241d8;
if(memcmp(g_rom+pc,"\x66\x00\xff\xc0",4))return 0;
next=((g_cpu.SR&4)==0)?0x24196u:next;
slot=51;break;}
case 0x241d8: { next=0x241dc;
if(memcmp(g_rom+pc,"\x60\x00\x2c\x52",4))return 0;
next=(1)?0x26e2cu:next;
slot=52;break;}
case 0x241dc: { next=0x241e0;
if(memcmp(g_rom+pc,"\x28\x2d\x00\x28",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[5] + (40)));
g_cpu.D[4]=value;
render_nz(value,4);
slot=53;break;}
case 0x241e0: { next=0x241e4;
if(memcmp(g_rom+pc,"\x38\x36\x48\x1e",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + g_cpu.D[4] + (30)));
g_cpu.D[4]=(g_cpu.D[4]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=54;break;}
case 0x241e4: { next=0x241e8;
if(memcmp(g_rom+pc,"\x08\x04\x00\x03",4))return 0;
uint32_t tested=g_cpu.D[4] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=55;break;}
case 0x241e8: { next=0x241ec;
if(memcmp(g_rom+pc,"\x67\x00\x00\x08",4))return 0;
next=((g_cpu.SR&4)!=0)?0x241f2u:next;
slot=56;break;}
case 0x241ec: { next=0x241f0;
if(memcmp(g_rom+pc,"\x02\x3c\x00\xfe",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR&0xfeu)&31);
slot=57;break;}
case 0x241f0: { next=0x241f2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=58;break;}
case 0x241f2: { next=0x241f6;
if(memcmp(g_rom+pc,"\x00\x3c\x00\x01",4))return 0;
g_cpu.SR=(g_cpu.SR&0xffe0u)|((g_cpu.SR|0x1u)&31);
slot=59;break;}
case 0x241f6: { next=0x241f8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=60;break;}
case 0x24314: { next=0x24318;
if(memcmp(g_rom+pc,"\x60\x00\x2b\x16",4))return 0;
next=(1)?0x26e2cu:next;
slot=61;break;}
case 0x24464: { next=0x24466;
if(memcmp(g_rom+pc,"\x70\x02",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[0],4);
slot=62;break;}
case 0x24466: { next=0x2446a;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x24476u;
slot=63;break;}
case 0x2446a: { next=0x2446c;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=64;break;}
case 0x2446c: { next=0x24470;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=65;break;}
case 0x24470: { next=0x24476;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=66;break;}
case 0x24814: { next=0x24818;
if(memcmp(g_rom+pc,"\x60\x00\x23\xc6",4))return 0;
next=(1)?0x26bdcu:next;
slot=67;break;}
case 0x24864: { next=0x24868;
if(memcmp(g_rom+pc,"\x60\x00\x23\x76",4))return 0;
next=(1)?0x26bdcu:next;
slot=68;break;}
case 0x249be: { next=0x249c4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249c4u);
next=target;
slot=69;break;}
case 0x249c4: { next=0x249ca;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x249cau);
next=target;
slot=70;break;}
case 0x249ca: { next=0x249ce;
if(memcmp(g_rom+pc,"\x64\x00\x24\x7a",4))return 0;
next=((g_cpu.SR&1)==0)?0x26e46u:next;
slot=71;break;}
case 0x249ce: { next=0x249d2;
if(memcmp(g_rom+pc,"\x60\x00\x24\x5c",4))return 0;
next=(1)?0x26e2cu:next;
slot=72;break;}
case 0x24a28: { next=0x24a2e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a2eu);
next=target;
slot=73;break;}
case 0x24a2e: { next=0x24a34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8e\x16",6))return 0;
uint32_t target=0x28e16u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x24a34u);
next=target;
slot=74;break;}
case 0x24a34: { next=0x24a38;
if(memcmp(g_rom+pc,"\x64\x00\x24\x10",4))return 0;
next=((g_cpu.SR&1)==0)?0x26e46u:next;
slot=75;break;}
case 0x24a38: { next=0x24a3c;
if(memcmp(g_rom+pc,"\x60\x00\x23\xf2",4))return 0;
next=(1)?0x26e2cu:next;
slot=76;break;}
case 0x24b66: { next=0x24b6a;
if(memcmp(g_rom+pc,"\x60\x00\x20\x74",4))return 0;
next=(1)?0x26bdcu:next;
slot=77;break;}
case 0x24bd6: { next=0x24bda;
if(memcmp(g_rom+pc,"\x60\x00\x20\x04",4))return 0;
next=(1)?0x26bdcu:next;
slot=78;break;}
case 0x25324: { next=0x25328;
if(memcmp(g_rom+pc,"\x60\x00\x1b\x06",4))return 0;
next=(1)?0x26e2cu:next;
slot=79;break;}
case 0x254cc: { next=0x254d0;
if(memcmp(g_rom+pc,"\x60\x00\x17\x3a",4))return 0;
next=(1)?0x26c08u:next;
slot=80;break;}
case 0x255f6: { next=0x255fc;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xaf\xd0",6))return 0;
uint32_t target=0x1afd0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x255fcu);
next=target;
slot=81;break;}
case 0x255fc: { next=0x25602;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8d\xfc",6))return 0;
uint32_t target=0x28dfcu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x25602u);
next=target;
slot=82;break;}
case 0x25602: { next=0x25606;
if(memcmp(g_rom+pc,"\x65\x00\x18\x28",4))return 0;
next=((g_cpu.SR&1)!=0)?0x26e2cu:next;
slot=83;break;}
case 0x25606: { next=0x2560c;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x06\x20",6))return 0;
uint32_t value=0x620u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=84;break;}
case 0x2560c: { next=0x25610;
if(memcmp(g_rom+pc,"\x3b\x40\x00\x3e",4))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=85;break;}
case 0x25610: { next=0x25614;
if(memcmp(g_rom+pc,"\x60\x00\x01\x3a",4))return 0;
next=(1)?0x2574cu:next;
slot=86;break;}
case 0x2574c: { next=0x25752;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x20\x00\x3e",6))return 0;
uint32_t value=0x620u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=87;break;}
case 0x25752: { next=0x25758;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x25",6))return 0;
uint32_t value=0x25u & 0xffffffffu;
g_cpu.A[1]=value;
slot=88;break;}
case 0x25758: { next=0x2575e;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2575eu);
next=target;
slot=89;break;}
case 0x2575e: { next=0x25764;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x05\x00\x10",6))return 0;
uint32_t value=0x50010u & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=90;break;}
case 0x25764: { next=0x25768;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x25774u;
slot=91;break;}
case 0x25768: { next=0x2576a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=92;break;}
case 0x2576a: { next=0x2576e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=93;break;}
case 0x2576e: { next=0x25774;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xc0\x7c",6))return 0;
next=0x1c07cu;
slot=94;break;}
case 0x2582e: { next=0x25832;
if(memcmp(g_rom+pc,"\x60\x00\x15\xfc",4))return 0;
next=(1)?0x26e2cu:next;
slot=95;break;}
case 0x25b5e: { next=0x25b62;
if(memcmp(g_rom+pc,"\x60\x00\x10\xa8",4))return 0;
next=(1)?0x26c08u:next;
slot=96;break;}
case 0x25bb4: { next=0x25bb8;
if(memcmp(g_rom+pc,"\x60\x00\x10\x52",4))return 0;
next=(1)?0x26c08u:next;
slot=97;break;}
case 0x25c0a: { next=0x25c0e;
if(memcmp(g_rom+pc,"\x60\x00\x0f\xfc",4))return 0;
next=(1)?0x26c08u:next;
slot=98;break;}
case 0x25c6c: { next=0x25c70;
if(memcmp(g_rom+pc,"\x60\x00\x0f\x9a",4))return 0;
next=(1)?0x26c08u:next;
slot=99;break;}
case 0x25d00: { next=0x25d06;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=100;break;}
case 0x25dce: { next=0x25dd2;
if(memcmp(g_rom+pc,"\x60\x00\x0e\x38",4))return 0;
next=(1)?0x26c08u:next;
slot=101;break;}
case 0x261e0: { next=0x261e4;
if(memcmp(g_rom+pc,"\x60\x00\x0c\x4a",4))return 0;
next=(1)?0x26e2cu:next;
slot=102;break;}
case 0x2635a: { next=0x2635e;
if(memcmp(g_rom+pc,"\x60\x00\x08\x80",4))return 0;
next=(1)?0x26bdcu:next;
slot=103;break;}
case 0x29da4: { next=0x29dae;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x02\x9d\xd6\x00\xff\xc4\xa0",10))return 0;
uint32_t value=0x29dd6u & 0xffffffffu;
m68k_write32(0xffc4a0u,(uint32_t)(value));
render_nz(value,4);
slot=104;break;}
case 0x29dae: { next=0x29db4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\xd9\x04",6))return 0;
uint32_t target=0x2d904u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29db4u);
next=target;
slot=105;break;}
case 0x29db4: { next=0x29db8;
if(memcmp(g_rom+pc,"\x2d\x88\x08\x08",4))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[6] + g_cpu.D[0] + (8)),(uint32_t)(value));
render_nz(value,4);
slot=106;break;}
case 0x29db8: { next=0x29dba;
if(memcmp(g_rom+pc,"\x70\x05",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x5;
render_nz(g_cpu.D[0],4);
slot=107;break;}
case 0x29dba: { next=0x29dc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x29dc0u);
next=target;
slot=108;break;}
case 0x29dc0: { next=0x29dc2;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=109;break;}
case 0x29dc2: { next=0x29dc6;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x29dd2u;
slot=110;break;}
case 0x29dc6: { next=0x29dc8;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=111;break;}
case 0x29dc8: { next=0x29dcc;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=112;break;}
case 0x29dcc: { next=0x29dd2;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=113;break;}
case 0x2e108: { next=0x2e10e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\x54",6))return 0;
next=0x1f254u;
slot=114;break;}
case 0x2e1d8: { next=0x2e1de;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x03\x00\x04",6))return 0;
uint32_t value=0x30004u & 0xffffffffu;
g_cpu.A[1]=value;
slot=115;break;}
case 0x2e1de: { next=0x2e1e2;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2e1eeu;
slot=116;break;}
case 0x2e1e2: { next=0x2e1e4;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=117;break;}
case 0x2e1e4: { next=0x2e1e8;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=118;break;}
case 0x2e1e8: { next=0x2e1ee;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\x44",6))return 0;
next=0x1bf44u;
slot=119;break;}
case 0x30138: { next=0x3013e;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x01\x00\x16",6))return 0;
uint32_t value=0x10016u & 0xffffffffu;
g_cpu.A[1]=value;
slot=120;break;}
case 0x3013e: { next=0x30144;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbf\x7e",6))return 0;
uint32_t target=0x1bf7eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x30144u);
next=target;
slot=121;break;}
case 0x30144: { next=0x3014a;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x91\x48",6))return 0;
uint32_t target=0x29148u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x3014au);
next=target;
slot=122;break;}
case 0x3014a: { next=0x3014c;
if(memcmp(g_rom+pc,"\x70\x00",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[0],4);
slot=123;break;}
case 0x3014c: { next=0x30152;
if(memcmp(g_rom+pc,"\x22\x3c\x00\x02\x00\x00",6))return 0;
uint32_t value=0x20000u & 0xffffffffu;
g_cpu.D[1]=value;
render_nz(value,4);
slot=124;break;}
case 0x30152: { next=0x30158;
if(memcmp(g_rom+pc,"\x24\x3c\x00\x00\x80\x00",6))return 0;
uint32_t value=0x8000u & 0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
slot=125;break;}
case 0x30158: { next=0x3015e;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\x0f\xff",6))return 0;
uint32_t value=0xfffu & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=126;break;}
case 0x3015e: { next=0x30162;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x3016eu;
slot=127;break;}
case 0x30162: { next=0x30164;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=128;break;}
case 0x30164: { next=0x30168;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=129;break;}
case 0x30168: { next=0x3016e;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x0c",6))return 0;
next=0x1ed0cu;
slot=130;break;}
case 0x4a2b2: { next=0x4a2b4;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=131;break;}
case 0x4a2b4: { next=0x4a2ba;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x7e\xc0",6))return 0;
uint32_t target=0x27ec0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a2bau);
next=target;
slot=132;break;}
case 0x4a2ba: { next=0x4a2bc;
if(memcmp(g_rom+pc,"\x2f\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=133;break;}
case 0x4a2bc: { next=0x4a2c2;
if(memcmp(g_rom+pc,"\x22\x7c\x00\x00\x00\x0a",6))return 0;
uint32_t value=0xau & 0xffffffffu;
g_cpu.A[1]=value;
slot=134;break;}
case 0x4a2c2: { next=0x4a2cc;
if(memcmp(g_rom+pc,"\x23\xfc\x00\x00\x00\x03\x00\xff\xc4\xa4",10))return 0;
uint32_t value=0x3u & 0xffffffffu;
m68k_write32(0xffc4a4u,(uint32_t)(value));
render_nz(value,4);
slot=135;break;}
case 0x4a2cc: { next=0x4a2d2;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\xd6",6))return 0;
uint32_t target=0x1bcd6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x4a2d2u);
next=target;
slot=136;break;}
case 0x4a2d2: { next=0x4a2d4;
if(memcmp(g_rom+pc,"\x26\x49",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[3]=value;
slot=137;break;}
case 0x4a2d4: { next=0x4a2d6;
if(memcmp(g_rom+pc,"\x22\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[1]=value;
slot=138;break;}
case 0x4a2d6: { next=0x4a2d8;
if(memcmp(g_rom+pc,"\x70\x1e",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1e;
render_nz(g_cpu.D[0],4);
slot=139;break;}
case 0x4a2d8: { next=0x4a2da;
if(memcmp(g_rom+pc,"\x72\x02",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x2;
render_nz(g_cpu.D[1],4);
slot=140;break;}
case 0x4a2da: { next=0x4a2de;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x4a2eau;
slot=141;break;}
case 0x4a2de: { next=0x4a2e0;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=142;break;}
case 0x4a2e0: { next=0x4a2e4;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=143;break;}
case 0x4a2e4: { next=0x4a2ea;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xa3\x82",6))return 0;
next=0x4a382u;
slot=144;break;}
case 0x4e9a6: { next=0x4e9ac;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x04\xe9\x8c",6))return 0;
next=0x4e98cu;
slot=145;break;}
case 0x56c28: { next=0x56c2e;
if(memcmp(g_rom+pc,"\x20\x3c\x00\x00\x05\x1e",6))return 0;
uint32_t value=0x51eu & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=146;break;}
case 0x56c2e: { next=0x56c34;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x56c34u);
next=target;
slot=147;break;}
case 0x56c34: { next=0x56c3a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x44\x2c",6))return 0;
next=0x1442cu;
slot=148;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_actions82_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_actions82_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("actions82_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
