/* AUTO-GENERATED static C. See generate_error49.py and ERROR49_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_error49_instructions;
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

extern void umk3_terminal50_tick(uint32_t);

static const unsigned pcs[]={0xbda6,0xbdaa,0xbdb0,0xbdb4,0xbdba,0xbdbe,0xbdc0,0xbdc2,0xbdc6,0xbdca,0xbdcc,0xbdce,0xbdd0,0xbdd4,0xbdda,0xbdde,0xbde0,0xbde4,0xbde6,0xbdea,0xbdec,0xbdf0,0xbdf4,0xbdf8,0xbdfc,0xbdfe,0xbe02,0xbe06,0xbe0a,0xbe0c,0xbe10,0xbe14,0xbe16,0xbe1a,0xbe20,0xbe22,0xbe26,0xbe28,0xbe2c,0xbe32,0xbe34,0xbe38,0xbe3a,0xbe3e,0xbe42,0xbe46,0xbe48,0xbe4a,0xbe4e,0xbe52,0xbe56,0xbe5a,0xbe5c,0xbe5e,0xbe64,0xbe6a,0xbe6c,0xbe6e,0xbe70,0xbe74,0xbe78,0xbe7a,0xbe7e,0xbe82,0xbe86,0xbe88,0xbe8a,0xbe8e,0xbe92,0xbe94,0xbe9a,0xbe9e,0xbea0,0xbea2,0xbea8,0xbeaa,0xbeb0,0xbeb2,0xbeb4,0xbeb6,0xbeb8,0xbebc,0xbebe,0xbff0,0xbff4,0xbff6,0xbffa,0xbffc,0xbffe,0xc002,0xc006,0xc008,0xc00a,0xc00e,0xc010,0xc012,0xc014,0xc018,0xc01a,0xc01e,0xc022,0xc024,0xc026,0xc02a,0xc02e,0xc032,0xc034,0xc036,0xc038,0xc03c,0xc040,0xc042,0xc044,0xc046,0xc04a,0xc04e,0xc050,0xc054,0xc056,0xc058,0xc05a,0xc05c,0xc060,0xc062,0xc066,0xc068,0xc06a,0xc06c,0xc06e,0xc072,0xc074,0xc078,0xc07a,0xc07e,0xc082,0xc086,0xc088,0xc08c,0xc08e,0xc092,0xc094,0xc096,0xc098,0xc09a,0xc09e,0xc0a0,0xc0a2,0xc0a4,0xc0a6,0xc0a8,0xc0aa,0xc0ae,0xc0b0,0xc0b4,0xc0b6,0xc0b8,0xc0ba,0xc0bc,0xc0c0,0xc0c2,0xc0c6,0xc0c8,0xc0ca,0xc0cc,0xc0ce,0xc0d2,0xc0d4,0xc0d8,0xc0dc,0xc0e0,0xc0e2,0xc0e6,0xc0f8,0xc0fc,0xc0fe,0xc102,0xc104,0xc108,0xc10a,0xc10e,0xc114,0xc116,0xc11c,0xc11e,0xc120,0xc124,0xc126,0xc128,0xc12a,0xc12e,0xc130,0xc136,0xc13a,0xc13c,0xc140,0xc142,0xc144,0xc14a,0xc14c,0xc14e,0xc152,0xc154,0xc156,0xc15a,0xc15e,0xc160,0xc162,0xc164,0xc166,0xc16c,0xc170,0xc172,0xc174,0xc178,0xc17e,0xc182,0xc184,0xc186,0xc188,0xc18c,0xc190,0xc1a6,0xc1a8,0xc1ae,0xc1b4,0xc1ba,0xc1be,0xc1c0,0xc1c4,0xc1ca,0xc1cc,0xc1ce,0xc1d2,0xc1d8,0xc1da,0xc1dc,0xc1e0,0xc1e2,0xc1ec,0xc1f6,0xc200,0xc208,0xc212,0xc21a,0xc224,0xc22c,0xc22e,0xc238,0xc23c,0xc240,0xc246,0xc248,0xc24a,0xc24c,0xc24e,0xc250,0xc252,0xc256,0xc25a,0xc25c,0xc260};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_error49_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0xbda6:return 2;case 0xbdda:return 2;case 0xbdf8:return 2;case 0xbe42:return 2;case 0xbe56:return 2;case 0xbe74:return 2;case 0xbe8e:return 2;case 0xc014:return 2;case 0xc026:return 2;case 0xc036:return 2;case 0xc044:return 2;case 0xc08c:return 2;case 0xc098:return 3;case 0xc0a2:return 2;case 0xc0a8:return 2;case 0xc0ae:return 3;case 0xc0b6:return 2;case 0xc0ba:return 2;case 0xc0c0:return 3;case 0xc0c8:return 2;case 0xc0cc:return 2;case 0xc0d2:return 3;case 0xc0e0:return 2;case 0xc0e6:return 3;case 0xc152:return 3;case 0xc154:return 2;case 0xc156:return 2;case 0xc15a:return 2;case 0xc15e:return 3;case 0xc160:return 2;case 0xc162:return 2;case 0xc164:return 3;case 0xc190:return 3;case 0xc1e0:return 3;case 0xc22c:return 3;case 0xc260:return 3;default:return 0;}}
int umk3_native_error49_step(unsigned pc){if(pc<0xbda6||pc>=0xc262)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0xbda6: { next=0xbdaa;
if(memcmp(g_rom+pc,"\x61\x00\x03\xac",4))return 0;
uint32_t target=0xc154u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbdaau);
next=target;
slot=0;break;}
case 0xbdaa: { next=0xbdb0;
if(memcmp(g_rom+pc,"\x4c\xee\x00\xff\x00\x22",6))return 0;
uint32_t location=g_cpu.A[6]+34;
g_cpu.D[0]=m68k_read32(location+0);
g_cpu.D[1]=m68k_read32(location+4);
g_cpu.D[2]=m68k_read32(location+8);
g_cpu.D[3]=m68k_read32(location+12);
g_cpu.D[4]=m68k_read32(location+16);
g_cpu.D[5]=m68k_read32(location+20);
g_cpu.D[6]=m68k_read32(location+24);
g_cpu.D[7]=m68k_read32(location+28);
slot=1;break;}
case 0xbdb0: { next=0xbdb4;
if(memcmp(g_rom+pc,"\x48\xe7\xff\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[7]);
base-=4;
m68k_write32(base,g_cpu.D[6]);
base-=4;
m68k_write32(base,g_cpu.D[5]);
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=2;break;}
case 0xbdb4: { next=0xbdba;
if(memcmp(g_rom+pc,"\x4c\xee\x00\xff\x00\x02",6))return 0;
uint32_t location=g_cpu.A[6]+2;
g_cpu.D[0]=m68k_read32(location+0);
g_cpu.D[1]=m68k_read32(location+4);
g_cpu.D[2]=m68k_read32(location+8);
g_cpu.D[3]=m68k_read32(location+12);
g_cpu.D[4]=m68k_read32(location+16);
g_cpu.D[5]=m68k_read32(location+20);
g_cpu.D[6]=m68k_read32(location+24);
g_cpu.D[7]=m68k_read32(location+28);
slot=3;break;}
case 0xbdba: { next=0xbdbe;
if(memcmp(g_rom+pc,"\x48\xe7\xff\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[7]);
base-=4;
m68k_write32(base,g_cpu.D[6]);
base-=4;
m68k_write32(base,g_cpu.D[5]);
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[3]);
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[1]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=4;break;}
case 0xbdbe: { next=0xbdc0;
if(memcmp(g_rom+pc,"\x30\x16",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=5;break;}
case 0xbdc0: { next=0xbdc2;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=6;break;}
case 0xbdc2: { next=0xbdc6;
if(memcmp(g_rom+pc,"\x41\xfa\x07\xea",4))return 0;
g_cpu.A[0]=0xc5aeu;
slot=7;break;}
case 0xbdc6: { next=0xbdca;
if(memcmp(g_rom+pc,"\xd0\xf0\x00\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=8;break;}
case 0xbdca: { next=0xbdcc;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=9;break;}
case 0xbdcc: { next=0xbdce;
if(memcmp(g_rom+pc,"\xe2\x48",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t carry=(a>>0)&1;
uint32_t value=(a>>1)&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=10;break;}
case 0xbdce: { next=0xbdd0;
if(memcmp(g_rom+pc,"\x3f\x00",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=11;break;}
case 0xbdd0: { next=0xbdd4;
if(memcmp(g_rom+pc,"\x41\xfa\x00\xee",4))return 0;
g_cpu.A[0]=0xbec0u;
slot=12;break;}
case 0xbdd4: { next=0xbdda;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\xc0\x00",6))return 0;
uint32_t value=0xc000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=13;break;}
case 0xbdda: { next=0xbdde;
if(memcmp(g_rom+pc,"\x61\x00\x02\x14",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbddeu);
next=target;
slot=14;break;}
case 0xbdde: { next=0xbde0;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=15;break;}
case 0xbde0: { next=0xbde4;
if(memcmp(g_rom+pc,"\x0c\x56\x00\x02",4))return 0;
uint32_t b=0x2u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=16;break;}
case 0xbde4: { next=0xbde6;
if(memcmp(g_rom+pc,"\x67\x06",2))return 0;
next=((g_cpu.SR&4)!=0)?0xbdecu:next;
slot=17;break;}
case 0xbde6: { next=0xbdea;
if(memcmp(g_rom+pc,"\x0c\x56\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
uint32_t value=a-b;
render_arith(a,b,value,2,0,1);
slot=18;break;}
case 0xbdea: { next=0xbdec;
if(memcmp(g_rom+pc,"\x66\x5e",2))return 0;
next=((g_cpu.SR&4)==0)?0xbe4au:next;
slot=19;break;}
case 0xbdec: { next=0xbdf0;
if(memcmp(g_rom+pc,"\x3f\x2e\x00\x4a",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (74)));
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=20;break;}
case 0xbdf0: { next=0xbdf4;
if(memcmp(g_rom+pc,"\x2f\x2e\x00\x4c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (76)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=21;break;}
case 0xbdf4: { next=0xbdf8;
if(memcmp(g_rom+pc,"\x41\xfa\x01\x55",4))return 0;
g_cpu.A[0]=0xbf4bu;
slot=22;break;}
case 0xbdf8: { next=0xbdfc;
if(memcmp(g_rom+pc,"\x61\x00\x01\xf6",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbdfcu);
next=target;
slot=23;break;}
case 0xbdfc: { next=0xbdfe;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=24;break;}
case 0xbdfe: { next=0xbe02;
if(memcmp(g_rom+pc,"\x3f\x2e\x00\x48",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (72)));
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=25;break;}
case 0xbe02: { next=0xbe06;
if(memcmp(g_rom+pc,"\x10\x2e\x00\x43",4))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[6] + (67)));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=26;break;}
case 0xbe06: { next=0xbe0a;
if(memcmp(g_rom+pc,"\x02\x40\x00\x07",4))return 0;
uint32_t b=0x7u & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=27;break;}
case 0xbe0a: { next=0xbe0c;
if(memcmp(g_rom+pc,"\xd0\x40",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=28;break;}
case 0xbe0c: { next=0xbe10;
if(memcmp(g_rom+pc,"\x41\xfa\x07\x4c",4))return 0;
g_cpu.A[0]=0xc55au;
slot=29;break;}
case 0xbe10: { next=0xbe14;
if(memcmp(g_rom+pc,"\xd0\xf0\x00\x00",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[0] + (int32_t)(int16_t)g_cpu.D[0] + (0)));
g_cpu.A[0]+=(uint32_t)(int32_t)(int16_t)value;
slot=30;break;}
case 0xbe14: { next=0xbe16;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=31;break;}
case 0xbe16: { next=0xbe1a;
if(memcmp(g_rom+pc,"\x41\xfa\x01\xd1",4))return 0;
g_cpu.A[0]=0xbfe9u;
slot=32;break;}
case 0xbe1a: { next=0xbe20;
if(memcmp(g_rom+pc,"\x08\x2e\x00\x03\x00\x43",6))return 0;
uint32_t tested=m68k_read8((uint32_t)(g_cpu.A[6] + (67)));
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<3))?0:4);
slot=33;break;}
case 0xbe20: { next=0xbe22;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0xbe26u:next;
slot=34;break;}
case 0xbe22: { next=0xbe26;
if(memcmp(g_rom+pc,"\x41\xfa\x01\xc1",4))return 0;
g_cpu.A[0]=0xbfe5u;
slot=35;break;}
case 0xbe26: { next=0xbe28;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=36;break;}
case 0xbe28: { next=0xbe2c;
if(memcmp(g_rom+pc,"\x41\xfa\x01\xb5",4))return 0;
g_cpu.A[0]=0xbfdfu;
slot=37;break;}
case 0xbe2c: { next=0xbe32;
if(memcmp(g_rom+pc,"\x08\x2e\x00\x04\x00\x43",6))return 0;
uint32_t tested=m68k_read8((uint32_t)(g_cpu.A[6] + (67)));
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<4))?0:4);
slot=38;break;}
case 0xbe32: { next=0xbe34;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0xbe38u:next;
slot=39;break;}
case 0xbe34: { next=0xbe38;
if(memcmp(g_rom+pc,"\x41\xfa\x01\xa4",4))return 0;
g_cpu.A[0]=0xbfdau;
slot=40;break;}
case 0xbe38: { next=0xbe3a;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=41;break;}
case 0xbe3a: { next=0xbe3e;
if(memcmp(g_rom+pc,"\x2f\x2e\x00\x44",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (68)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=42;break;}
case 0xbe3e: { next=0xbe42;
if(memcmp(g_rom+pc,"\x41\xfa\x01\x27",4))return 0;
g_cpu.A[0]=0xbf67u;
slot=43;break;}
case 0xbe42: { next=0xbe46;
if(memcmp(g_rom+pc,"\x61\x00\x01\xac",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbe46u);
next=target;
slot=44;break;}
case 0xbe46: { next=0xbe48;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=45;break;}
case 0xbe48: { next=0xbe4a;
if(memcmp(g_rom+pc,"\x60\x12",2))return 0;
next=(1)?0xbe5cu:next;
slot=46;break;}
case 0xbe4a: { next=0xbe4e;
if(memcmp(g_rom+pc,"\x3f\x2e\x00\x42",4))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (66)));
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=47;break;}
case 0xbe4e: { next=0xbe52;
if(memcmp(g_rom+pc,"\x2f\x2e\x00\x44",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (68)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=48;break;}
case 0xbe52: { next=0xbe56;
if(memcmp(g_rom+pc,"\x41\xfa\x00\xf7",4))return 0;
g_cpu.A[0]=0xbf4bu;
slot=49;break;}
case 0xbe56: { next=0xbe5a;
if(memcmp(g_rom+pc,"\x61\x00\x01\x98",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbe5au);
next=target;
slot=50;break;}
case 0xbe5a: { next=0xbe5c;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=51;break;}
case 0xbe5c: { next=0xbe5e;
if(memcmp(g_rom+pc,"\x20\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=52;break;}
case 0xbe5e: { next=0xbe64;
if(memcmp(g_rom+pc,"\x06\x80\x00\x00\x00\x42",6))return 0;
uint32_t b=0x42u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a+b;
render_arith(a,b,value,4,1,0);
g_cpu.D[0]=value;
slot=53;break;}
case 0xbe64: { next=0xbe6a;
if(memcmp(g_rom+pc,"\x02\x80\xff\xff\xff\xf0",6))return 0;
uint32_t b=0xfffffff0u & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=54;break;}
case 0xbe6a: { next=0xbe6c;
if(memcmp(g_rom+pc,"\x22\x40",2))return 0;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
g_cpu.A[1]=value;
slot=55;break;}
case 0xbe6c: { next=0xbe6e;
if(memcmp(g_rom+pc,"\x72\x01",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x1;
render_nz(g_cpu.D[1],4);
slot=56;break;}
case 0xbe6e: { next=0xbe70;
if(memcmp(g_rom+pc,"\x2f\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=57;break;}
case 0xbe70: { next=0xbe74;
if(memcmp(g_rom+pc,"\x41\xfa\x01\x4f",4))return 0;
g_cpu.A[0]=0xbfc1u;
slot=58;break;}
case 0xbe74: { next=0xbe78;
if(memcmp(g_rom+pc,"\x61\x00\x01\x7a",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbe78u);
next=target;
slot=59;break;}
case 0xbe78: { next=0xbe7a;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=60;break;}
case 0xbe7a: { next=0xbe7e;
if(memcmp(g_rom+pc,"\x2f\x29\x00\x0c",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (12)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=61;break;}
case 0xbe7e: { next=0xbe82;
if(memcmp(g_rom+pc,"\x2f\x29\x00\x08",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (8)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=62;break;}
case 0xbe82: { next=0xbe86;
if(memcmp(g_rom+pc,"\x2f\x29\x00\x04",4))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (4)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=63;break;}
case 0xbe86: { next=0xbe88;
if(memcmp(g_rom+pc,"\x2f\x11",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=64;break;}
case 0xbe88: { next=0xbe8a;
if(memcmp(g_rom+pc,"\x3f\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=65;break;}
case 0xbe8a: { next=0xbe8e;
if(memcmp(g_rom+pc,"\x41\xfa\x01\x3c",4))return 0;
g_cpu.A[0]=0xbfc8u;
slot=66;break;}
case 0xbe8e: { next=0xbe92;
if(memcmp(g_rom+pc,"\x61\x00\x01\x60",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xbe92u);
next=target;
slot=67;break;}
case 0xbe92: { next=0xbe94;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=68;break;}
case 0xbe94: { next=0xbe9a;
if(memcmp(g_rom+pc,"\xd3\xfc\x00\x00\x00\x10",6))return 0;
uint32_t value=0x10u & 0xffffffffu;
g_cpu.A[1]+=value;
slot=69;break;}
case 0xbe9a: { next=0xbe9e;
if(memcmp(g_rom+pc,"\x0c\x02\x00\x1b",4))return 0;
uint32_t b=0x1bu & 0xffu;
uint32_t a=g_cpu.D[2] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=70;break;}
case 0xbe9e: { next=0xbea0;
if(memcmp(g_rom+pc,"\x6c\x14",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)==0)?0xbeb4u:next;
slot=71;break;}
case 0xbea0: { next=0xbea2;
if(memcmp(g_rom+pc,"\x20\x09",2))return 0;
uint32_t value=g_cpu.A[1] & 0xffffffffu;
g_cpu.D[0]=value;
render_nz(value,4);
slot=72;break;}
case 0xbea2: { next=0xbea8;
if(memcmp(g_rom+pc,"\x02\x80\x00\xff\xff\xff",6))return 0;
uint32_t b=0xffffffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=73;break;}
case 0xbea8: { next=0xbeaa;
if(memcmp(g_rom+pc,"\x67\x0a",2))return 0;
next=((g_cpu.SR&4)!=0)?0xbeb4u:next;
slot=74;break;}
case 0xbeaa: { next=0xbeb0;
if(memcmp(g_rom+pc,"\x02\x80\x00\x00\x00\xff",6))return 0;
uint32_t b=0xffu & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=75;break;}
case 0xbeb0: { next=0xbeb2;
if(memcmp(g_rom+pc,"\x67\xbc",2))return 0;
next=((g_cpu.SR&4)!=0)?0xbe6eu:next;
slot=76;break;}
case 0xbeb2: { next=0xbeb4;
if(memcmp(g_rom+pc,"\x60\xc6",2))return 0;
next=(1)?0xbe7au:next;
slot=77;break;}
case 0xbeb4: { next=0xbeb6;
if(memcmp(g_rom+pc,"\x2e\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[7]=value;
slot=78;break;}
case 0xbeb6: { next=0xbeb8;
if(memcmp(g_rom+pc,"\x54\x8f",2))return 0;
g_cpu.A[7]+=2;
slot=79;break;}
case 0xbeb8: { next=0xbebc;
if(memcmp(g_rom+pc,"\x4c\xdf\x7f\xff",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[1]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.D[3]=m68k_read32(base);
base+=4;
g_cpu.D[4]=m68k_read32(base);
base+=4;
g_cpu.D[5]=m68k_read32(base);
base+=4;
g_cpu.D[6]=m68k_read32(base);
base+=4;
g_cpu.D[7]=m68k_read32(base);
base+=4;
g_cpu.A[0]=m68k_read32(base);
base+=4;
g_cpu.A[1]=m68k_read32(base);
base+=4;
g_cpu.A[2]=m68k_read32(base);
base+=4;
g_cpu.A[3]=m68k_read32(base);
base+=4;
g_cpu.A[4]=m68k_read32(base);
base+=4;
g_cpu.A[5]=m68k_read32(base);
base+=4;
g_cpu.A[6]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=80;break;}
case 0xbebc: { next=0xbebe;
if(memcmp(g_rom+pc,"\x58\x8f",2))return 0;
g_cpu.A[7]+=4;
slot=81;break;}
case 0xbebe: { next=0xbec0;
if(memcmp(g_rom+pc,"\x60\xfe",2))return 0;
next=(1)?0xbebeu:next;
slot=82;break;}
case 0xbff0: { next=0xbff4;
if(memcmp(g_rom+pc,"\x4e\x56\xff\xfe",4))return 0;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],g_cpu.A[6]);
g_cpu.A[6]=g_cpu.A[7];
g_cpu.A[7]-=2;
slot=83;break;}
case 0xbff4: { next=0xbff6;
if(memcmp(g_rom+pc,"\x1e\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[7] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=84;break;}
case 0xbff6: { next=0xbffa;
if(memcmp(g_rom+pc,"\x1f\x42\x00\x01",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[7] + (1)),(uint8_t)(value));
render_nz(value,1);
slot=85;break;}
case 0xbffa: { next=0xbffc;
if(memcmp(g_rom+pc,"\x50\x8e",2))return 0;
g_cpu.A[6]+=8;
slot=86;break;}
case 0xbffc: { next=0xbffe;
if(memcmp(g_rom+pc,"\x10\x18",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=87;break;}
case 0xbffe: { next=0xc002;
if(memcmp(g_rom+pc,"\x67\x00\x00\x92",4))return 0;
next=((g_cpu.SR&4)!=0)?0xc092u:next;
slot=88;break;}
case 0xc002: { next=0xc006;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x25",4))return 0;
uint32_t b=0x25u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=89;break;}
case 0xc006: { next=0xc008;
if(memcmp(g_rom+pc,"\x66\x42",2))return 0;
next=((g_cpu.SR&4)==0)?0xc04au:next;
slot=90;break;}
case 0xc008: { next=0xc00a;
if(memcmp(g_rom+pc,"\x10\x18",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=91;break;}
case 0xc00a: { next=0xc00e;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x73",4))return 0;
uint32_t b=0x73u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=92;break;}
case 0xc00e: { next=0xc010;
if(memcmp(g_rom+pc,"\x66\x0e",2))return 0;
next=((g_cpu.SR&4)==0)?0xc01eu:next;
slot=93;break;}
case 0xc010: { next=0xc012;
if(memcmp(g_rom+pc,"\x2f\x08",2))return 0;
uint32_t value=g_cpu.A[0] & 0xffffffffu;
g_cpu.A[7]-=4;
m68k_write32((uint32_t)(g_cpu.A[7] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=94;break;}
case 0xc012: { next=0xc014;
if(memcmp(g_rom+pc,"\x20\x5e",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.A[6]+=4;
g_cpu.A[0]=value;
slot=95;break;}
case 0xc014: { next=0xc018;
if(memcmp(g_rom+pc,"\x61\x00\xff\xda",4))return 0;
uint32_t target=0xbff0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc018u);
next=target;
slot=96;break;}
case 0xc018: { next=0xc01a;
if(memcmp(g_rom+pc,"\x20\x5f",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=4;
g_cpu.A[0]=value;
slot=97;break;}
case 0xc01a: { next=0xc01e;
if(memcmp(g_rom+pc,"\x60\x00\xff\xe0",4))return 0;
next=(1)?0xbffcu:next;
slot=98;break;}
case 0xc01e: { next=0xc022;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x62",4))return 0;
uint32_t b=0x62u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=99;break;}
case 0xc022: { next=0xc024;
if(memcmp(g_rom+pc,"\x66\x0a",2))return 0;
next=((g_cpu.SR&4)==0)?0xc02eu:next;
slot=100;break;}
case 0xc024: { next=0xc026;
if(memcmp(g_rom+pc,"\x30\x1e",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.A[6]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=101;break;}
case 0xc026: { next=0xc02a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x9a",4))return 0;
uint32_t target=0xc0c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc02au);
next=target;
slot=102;break;}
case 0xc02a: { next=0xc02e;
if(memcmp(g_rom+pc,"\x60\x00\xff\xd0",4))return 0;
next=(1)?0xbffcu:next;
slot=103;break;}
case 0xc02e: { next=0xc032;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x77",4))return 0;
uint32_t b=0x77u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=104;break;}
case 0xc032: { next=0xc034;
if(memcmp(g_rom+pc,"\x66\x08",2))return 0;
next=((g_cpu.SR&4)==0)?0xc03cu:next;
slot=105;break;}
case 0xc034: { next=0xc036;
if(memcmp(g_rom+pc,"\x30\x1e",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.A[6]+=2;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=106;break;}
case 0xc036: { next=0xc038;
if(memcmp(g_rom+pc,"\x61\x78",2))return 0;
uint32_t target=0xc0b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc038u);
next=target;
slot=107;break;}
case 0xc038: { next=0xc03c;
if(memcmp(g_rom+pc,"\x60\x00\xff\xc2",4))return 0;
next=(1)?0xbffcu:next;
slot=108;break;}
case 0xc03c: { next=0xc040;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x6c",4))return 0;
uint32_t b=0x6cu & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=109;break;}
case 0xc040: { next=0xc042;
if(memcmp(g_rom+pc,"\x66\x08",2))return 0;
next=((g_cpu.SR&4)==0)?0xc04au:next;
slot=110;break;}
case 0xc042: { next=0xc044;
if(memcmp(g_rom+pc,"\x20\x1e",2))return 0;
uint32_t value=m68k_read32((uint32_t)(g_cpu.A[6] + (0)));
g_cpu.A[6]+=4;
g_cpu.D[0]=value;
render_nz(value,4);
slot=111;break;}
case 0xc044: { next=0xc046;
if(memcmp(g_rom+pc,"\x61\x54",2))return 0;
uint32_t target=0xc09au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc046u);
next=target;
slot=112;break;}
case 0xc046: { next=0xc04a;
if(memcmp(g_rom+pc,"\x60\x00\xff\xb4",4))return 0;
next=(1)?0xbffcu:next;
slot=113;break;}
case 0xc04a: { next=0xc04e;
if(memcmp(g_rom+pc,"\x08\x00\x00\x07",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<7))?0:4);
slot=114;break;}
case 0xc04e: { next=0xc050;
if(memcmp(g_rom+pc,"\x67\x3c",2))return 0;
next=((g_cpu.SR&4)!=0)?0xc08cu:next;
slot=115;break;}
case 0xc050: { next=0xc054;
if(memcmp(g_rom+pc,"\x0c\x00\x00\xf1",4))return 0;
uint32_t b=0xf1u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=116;break;}
case 0xc054: { next=0xc056;
if(memcmp(g_rom+pc,"\x66\x0c",2))return 0;
next=((g_cpu.SR&4)==0)?0xc062u:next;
slot=117;break;}
case 0xc056: { next=0xc058;
if(memcmp(g_rom+pc,"\x12\x18",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=118;break;}
case 0xc058: { next=0xc05a;
if(memcmp(g_rom+pc,"\x14\x18",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[2]=(g_cpu.D[2]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=119;break;}
case 0xc05a: { next=0xc05c;
if(memcmp(g_rom+pc,"\x1e\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[7] + (0)),(uint8_t)(value));
render_nz(value,1);
slot=120;break;}
case 0xc05c: { next=0xc060;
if(memcmp(g_rom+pc,"\x1f\x42\x00\x01",4))return 0;
uint32_t value=g_cpu.D[2] & 0xffu;
m68k_write8((uint32_t)(g_cpu.A[7] + (1)),(uint8_t)(value));
render_nz(value,1);
slot=121;break;}
case 0xc060: { next=0xc062;
if(memcmp(g_rom+pc,"\x60\x9a",2))return 0;
next=(1)?0xbffcu:next;
slot=122;break;}
case 0xc062: { next=0xc066;
if(memcmp(g_rom+pc,"\x0c\x00\x00\xf0",4))return 0;
uint32_t b=0xf0u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=123;break;}
case 0xc066: { next=0xc068;
if(memcmp(g_rom+pc,"\x66\x06",2))return 0;
next=((g_cpu.SR&4)==0)?0xc06eu:next;
slot=124;break;}
case 0xc068: { next=0xc06a;
if(memcmp(g_rom+pc,"\x12\x17",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=125;break;}
case 0xc06a: { next=0xc06c;
if(memcmp(g_rom+pc,"\x52\x02",2))return 0;
uint32_t b=0x1u & 0xffu;
uint32_t a=g_cpu.D[2] & 0xffu;
uint32_t value=a+b;
render_arith(a,b,value,1,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffffff00u)|(uint8_t)(value);
slot=126;break;}
case 0xc06c: { next=0xc06e;
if(memcmp(g_rom+pc,"\x60\x8e",2))return 0;
next=(1)?0xbffcu:next;
slot=127;break;}
case 0xc06e: { next=0xc072;
if(memcmp(g_rom+pc,"\x0c\x00\x00\xf2",4))return 0;
uint32_t b=0xf2u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=128;break;}
case 0xc072: { next=0xc074;
if(memcmp(g_rom+pc,"\x65\x18",2))return 0;
next=((g_cpu.SR&1)!=0)?0xc08cu:next;
slot=129;break;}
case 0xc074: { next=0xc078;
if(memcmp(g_rom+pc,"\x0c\x00\x00\xf5",4))return 0;
uint32_t b=0xf5u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=130;break;}
case 0xc078: { next=0xc07a;
if(memcmp(g_rom+pc,"\x62\x12",2))return 0;
next=((g_cpu.SR&5)==0)?0xc08cu:next;
slot=131;break;}
case 0xc07a: { next=0xc07e;
if(memcmp(g_rom+pc,"\x04\x00\x00\xf2",4))return 0;
uint32_t b=0xf2u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=132;break;}
case 0xc07e: { next=0xc082;
if(memcmp(g_rom+pc,"\x02\x00\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=133;break;}
case 0xc082: { next=0xc086;
if(memcmp(g_rom+pc,"\x02\x43\xff\xf8",4))return 0;
uint32_t b=0xfff8u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=134;break;}
case 0xc086: { next=0xc088;
if(memcmp(g_rom+pc,"\x86\x00",2))return 0;
uint32_t b=g_cpu.D[0] & 0xffu;
uint32_t a=g_cpu.D[3] & 0xffu;
uint32_t value=a|b;
g_cpu.D[3]=(g_cpu.D[3]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=135;break;}
case 0xc088: { next=0xc08c;
if(memcmp(g_rom+pc,"\x60\x00\xff\x72",4))return 0;
next=(1)?0xbffcu:next;
slot=136;break;}
case 0xc08c: { next=0xc08e;
if(memcmp(g_rom+pc,"\x61\x6a",2))return 0;
uint32_t target=0xc0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc08eu);
next=target;
slot=137;break;}
case 0xc08e: { next=0xc092;
if(memcmp(g_rom+pc,"\x60\x00\xff\x6c",4))return 0;
next=(1)?0xbffcu:next;
slot=138;break;}
case 0xc092: { next=0xc094;
if(memcmp(g_rom+pc,"\x2c\x4f",2))return 0;
uint32_t value=g_cpu.A[7] & 0xffffffffu;
g_cpu.A[6]=value;
slot=139;break;}
case 0xc094: { next=0xc096;
if(memcmp(g_rom+pc,"\x54\x8e",2))return 0;
g_cpu.A[6]+=2;
slot=140;break;}
case 0xc096: { next=0xc098;
if(memcmp(g_rom+pc,"\x4e\x5e",2))return 0;
g_cpu.A[7]=g_cpu.A[6];
g_cpu.A[6]=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=141;break;}
case 0xc098: { next=0xc09a;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=142;break;}
case 0xc09a: { next=0xc09e;
if(memcmp(g_rom+pc,"\x48\xe7\x88\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[4]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=143;break;}
case 0xc09e: { next=0xc0a0;
if(memcmp(g_rom+pc,"\x78\x10",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[4],4);
slot=144;break;}
case 0xc0a0: { next=0xc0a2;
if(memcmp(g_rom+pc,"\xe9\xb8",2))return 0;
uint32_t count=g_cpu.D[4]&63u;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
uint32_t carry=0;
for(unsigned step=0;step<count;step++){carry=(value>>31)&1u;value=((value<<1)|carry)&0xffffffffu;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR|=carry;
slot=145;break;}
case 0xc0a2: { next=0xc0a4;
if(memcmp(g_rom+pc,"\x61\x0c",2))return 0;
uint32_t target=0xc0b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0a4u);
next=target;
slot=146;break;}
case 0xc0a4: { next=0xc0a6;
if(memcmp(g_rom+pc,"\x78\x10",2))return 0;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x10;
render_nz(g_cpu.D[4],4);
slot=147;break;}
case 0xc0a6: { next=0xc0a8;
if(memcmp(g_rom+pc,"\xe9\xb8",2))return 0;
uint32_t count=g_cpu.D[4]&63u;
uint32_t value=g_cpu.D[0] & 0xffffffffu;
uint32_t carry=0;
for(unsigned step=0;step<count;step++){carry=(value>>31)&1u;value=((value<<1)|carry)&0xffffffffu;}
g_cpu.D[0]=value;
render_nz(value,4);
g_cpu.SR|=carry;
slot=148;break;}
case 0xc0a8: { next=0xc0aa;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0xc0b0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0aau);
next=target;
slot=149;break;}
case 0xc0aa: { next=0xc0ae;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x11",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[4]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=150;break;}
case 0xc0ae: { next=0xc0b0;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=151;break;}
case 0xc0b0: { next=0xc0b4;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=152;break;}
case 0xc0b4: { next=0xc0b6;
if(memcmp(g_rom+pc,"\xe1\x58",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=((a<<8)|(a>>8))&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR|=value&1u;
slot=153;break;}
case 0xc0b6: { next=0xc0b8;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0xc0c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0b8u);
next=target;
slot=154;break;}
case 0xc0b8: { next=0xc0ba;
if(memcmp(g_rom+pc,"\xe1\x58",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=((a<<8)|(a>>8))&0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR|=value&1u;
slot=155;break;}
case 0xc0ba: { next=0xc0bc;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0xc0c2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0bcu);
next=target;
slot=156;break;}
case 0xc0bc: { next=0xc0c0;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=157;break;}
case 0xc0c0: { next=0xc0c2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=158;break;}
case 0xc0c2: { next=0xc0c6;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=159;break;}
case 0xc0c6: { next=0xc0c8;
if(memcmp(g_rom+pc,"\xe9\x18",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=((a<<4)|(a>>4))&0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
g_cpu.SR|=value&1u;
slot=160;break;}
case 0xc0c8: { next=0xc0ca;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0xc0d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0cau);
next=target;
slot=161;break;}
case 0xc0ca: { next=0xc0cc;
if(memcmp(g_rom+pc,"\xe9\x18",2))return 0;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=((a<<4)|(a>>4))&0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
g_cpu.SR|=value&1u;
slot=162;break;}
case 0xc0cc: { next=0xc0ce;
if(memcmp(g_rom+pc,"\x61\x06",2))return 0;
uint32_t target=0xc0d4u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0ceu);
next=target;
slot=163;break;}
case 0xc0ce: { next=0xc0d2;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=164;break;}
case 0xc0d2: { next=0xc0d4;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=165;break;}
case 0xc0d4: { next=0xc0d8;
if(memcmp(g_rom+pc,"\x48\xe7\x80\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=166;break;}
case 0xc0d8: { next=0xc0dc;
if(memcmp(g_rom+pc,"\x02\x40\x00\x0f",4))return 0;
uint32_t b=0xfu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=167;break;}
case 0xc0dc: { next=0xc0e0;
if(memcmp(g_rom+pc,"\x10\x3b\x00\x0a",4))return 0;
uint32_t value=m68k_read8((uint32_t)(0xc0e8u + (int32_t)(int16_t)g_cpu.D[0]));
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=168;break;}
case 0xc0e0: { next=0xc0e2;
if(memcmp(g_rom+pc,"\x61\x16",2))return 0;
uint32_t target=0xc0f8u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc0e2u);
next=target;
slot=169;break;}
case 0xc0e2: { next=0xc0e6;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x01",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=170;break;}
case 0xc0e6: { next=0xc0e8;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=171;break;}
case 0xc0f8: { next=0xc0fc;
if(memcmp(g_rom+pc,"\x48\xe7\xa0\x00",4))return 0;
uint32_t base=g_cpu.A[7];
base-=4;
m68k_write32(base,g_cpu.D[2]);
base-=4;
m68k_write32(base,g_cpu.D[0]);
g_cpu.A[7]=base;
slot=172;break;}
case 0xc0fc: { next=0xc0fe;
if(memcmp(g_rom+pc,"\x3f\x03",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffu;
g_cpu.A[7]-=2;
m68k_write16((uint32_t)(g_cpu.A[7] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=173;break;}
case 0xc0fe: { next=0xc102;
if(memcmp(g_rom+pc,"\x04\x00\x00\x20",4))return 0;
uint32_t b=0x20u & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
slot=174;break;}
case 0xc102: { next=0xc104;
if(memcmp(g_rom+pc,"\x6b\x06",2))return 0;
next=((g_cpu.SR&8)!=0)?0xc10au:next;
slot=175;break;}
case 0xc104: { next=0xc108;
if(memcmp(g_rom+pc,"\x0c\x00\x00\x5f",4))return 0;
uint32_t b=0x5fu & 0xffu;
uint32_t a=g_cpu.D[0] & 0xffu;
uint32_t value=a-b;
render_arith(a,b,value,1,0,1);
slot=176;break;}
case 0xc108: { next=0xc10a;
if(memcmp(g_rom+pc,"\x6d\x04",2))return 0;
next=((((g_cpu.SR>>3)^(g_cpu.SR>>1))&1)!=0)?0xc10eu:next;
slot=177;break;}
case 0xc10a: { next=0xc10e;
if(memcmp(g_rom+pc,"\x10\x3c\x00\x1f",4))return 0;
uint32_t value=0x1fu & 0xffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=178;break;}
case 0xc10e: { next=0xc114;
if(memcmp(g_rom+pc,"\x02\x82\x00\x00\x00\xff",6))return 0;
uint32_t b=0xffu & 0xffffffffu;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[2]=value;
render_nz(value,4);
slot=179;break;}
case 0xc114: { next=0xc116;
if(memcmp(g_rom+pc,"\xed\x8a",2))return 0;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t carry=(a>>26)&1;
uint32_t value=(a<<6)&0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=180;break;}
case 0xc116: { next=0xc11c;
if(memcmp(g_rom+pc,"\x02\x81\x00\x00\x00\xff",6))return 0;
uint32_t b=0xffu & 0xffffffffu;
uint32_t a=g_cpu.D[1] & 0xffffffffu;
uint32_t value=a&b;
g_cpu.D[1]=value;
render_nz(value,4);
slot=181;break;}
case 0xc11c: { next=0xc11e;
if(memcmp(g_rom+pc,"\xd4\x41",2))return 0;
uint32_t b=g_cpu.D[1] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=182;break;}
case 0xc11e: { next=0xc120;
if(memcmp(g_rom+pc,"\xd4\x42",2))return 0;
uint32_t b=g_cpu.D[2] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=183;break;}
case 0xc120: { next=0xc124;
if(memcmp(g_rom+pc,"\x02\x43\xff\xf8",4))return 0;
uint32_t b=0xfff8u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=184;break;}
case 0xc124: { next=0xc126;
if(memcmp(g_rom+pc,"\xd4\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
slot=185;break;}
case 0xc126: { next=0xc128;
if(memcmp(g_rom+pc,"\xe5\x8a",2))return 0;
uint32_t a=g_cpu.D[2] & 0xffffffffu;
uint32_t carry=(a>>30)&1;
uint32_t value=(a<<2)&0xffffffffu;
g_cpu.D[2]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=186;break;}
case 0xc128: { next=0xc12a;
if(memcmp(g_rom+pc,"\xe4\x4a",2))return 0;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t carry=(a>>1)&1;
uint32_t value=(a>>2)&0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=187;break;}
case 0xc12a: { next=0xc12e;
if(memcmp(g_rom+pc,"\x00\x42\x40\x00",4))return 0;
uint32_t b=0x4000u & 0xffffu;
uint32_t a=g_cpu.D[2] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=188;break;}
case 0xc12e: { next=0xc130;
if(memcmp(g_rom+pc,"\x48\x42",2))return 0;
uint32_t value=g_cpu.D[2];
g_cpu.D[2]=(value>>16)|(value<<16);
render_nz(g_cpu.D[2],4);
slot=189;break;}
case 0xc130: { next=0xc136;
if(memcmp(g_rom+pc,"\x23\xc2\x00\xc0\x00\x04",6))return 0;
uint32_t value=g_cpu.D[2] & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=190;break;}
case 0xc136: { next=0xc13a;
if(memcmp(g_rom+pc,"\x02\x40\x00\xff",4))return 0;
uint32_t b=0xffu & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=191;break;}
case 0xc13a: { next=0xc13c;
if(memcmp(g_rom+pc,"\x36\x17",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=192;break;}
case 0xc13c: { next=0xc140;
if(memcmp(g_rom+pc,"\x02\x43\x00\x03",4))return 0;
uint32_t b=0x3u & 0xffffu;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=a&b;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=193;break;}
case 0xc140: { next=0xc142;
if(memcmp(g_rom+pc,"\xe6\x5b",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffu;
uint32_t value=((a>>3)|(a<<13))&0xffffu;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
g_cpu.SR|=(value>>15)&1u;
slot=194;break;}
case 0xc142: { next=0xc144;
if(memcmp(g_rom+pc,"\x80\x43",2))return 0;
uint32_t b=g_cpu.D[3] & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a|b;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=195;break;}
case 0xc144: { next=0xc14a;
if(memcmp(g_rom+pc,"\x33\xc0\x00\xc0\x00\x00",6))return 0;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=196;break;}
case 0xc14a: { next=0xc14c;
if(memcmp(g_rom+pc,"\x52\x41",2))return 0;
uint32_t b=0x1u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=197;break;}
case 0xc14c: { next=0xc14e;
if(memcmp(g_rom+pc,"\x36\x1f",2))return 0;
uint32_t value=m68k_read16((uint32_t)(g_cpu.A[7] + (0)));
g_cpu.A[7]+=2;
g_cpu.D[3]=(g_cpu.D[3]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=198;break;}
case 0xc14e: { next=0xc152;
if(memcmp(g_rom+pc,"\x4c\xdf\x00\x05",4))return 0;
uint32_t base=g_cpu.A[7];
g_cpu.D[0]=m68k_read32(base);
base+=4;
g_cpu.D[2]=m68k_read32(base);
base+=4;
g_cpu.A[7]=base;
slot=199;break;}
case 0xc152: { next=0xc154;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=200;break;}
case 0xc154: { next=0xc156;
if(memcmp(g_rom+pc,"\x61\x0a",2))return 0;
uint32_t target=0xc160u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc156u);
next=target;
slot=201;break;}
case 0xc156: { next=0xc15a;
if(memcmp(g_rom+pc,"\x61\x00\x00\x8a",4))return 0;
uint32_t target=0xc1e2u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc15au);
next=target;
slot=202;break;}
case 0xc15a: { next=0xc15e;
if(memcmp(g_rom+pc,"\x61\x00\x00\xd2",4))return 0;
uint32_t target=0xc22eu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc15eu);
next=target;
slot=203;break;}
case 0xc15e: { next=0xc160;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=204;break;}
case 0xc160: { next=0xc162;
if(memcmp(g_rom+pc,"\x61\x04",2))return 0;
uint32_t target=0xc166u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc162u);
next=target;
slot=205;break;}
case 0xc162: { next=0xc164;
if(memcmp(g_rom+pc,"\x61\x42",2))return 0;
uint32_t target=0xc1a6u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0xc164u);
next=target;
slot=206;break;}
case 0xc164: { next=0xc166;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=207;break;}
case 0xc166: { next=0xc16c;
if(memcmp(g_rom+pc,"\x30\x39\x00\xc0\x00\x04",6))return 0;
uint32_t value=m68k_read16(0xc00004u);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=208;break;}
case 0xc16c: { next=0xc170;
if(memcmp(g_rom+pc,"\x08\x00\x00\x01",4))return 0;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<1))?0:4);
slot=209;break;}
case 0xc170: { next=0xc172;
if(memcmp(g_rom+pc,"\x66\xf4",2))return 0;
next=((g_cpu.SR&4)==0)?0xc166u:next;
slot=210;break;}
case 0xc172: { next=0xc174;
if(memcmp(g_rom+pc,"\x70\x12",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x12;
render_nz(g_cpu.D[0],4);
slot=211;break;}
case 0xc174: { next=0xc178;
if(memcmp(g_rom+pc,"\x41\xfa\x00\x1c",4))return 0;
g_cpu.A[0]=0xc192u;
slot=212;break;}
case 0xc178: { next=0xc17e;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xc0\x00\x04",6))return 0;
g_cpu.A[1]=0xc00004u;
slot=213;break;}
case 0xc17e: { next=0xc182;
if(memcmp(g_rom+pc,"\x32\x3c\x80\x00",4))return 0;
uint32_t value=0x8000u & 0xffffu;
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=214;break;}
case 0xc182: { next=0xc184;
if(memcmp(g_rom+pc,"\x12\x18",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=215;break;}
case 0xc184: { next=0xc186;
if(memcmp(g_rom+pc,"\x32\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[1] + (0)),(uint16_t)(value));
render_nz(value,2);
slot=216;break;}
case 0xc186: { next=0xc188;
if(memcmp(g_rom+pc,"\x42\x01",2))return 0;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(0);
g_cpu.SR=(g_cpu.SR&~15u)|4;
slot=217;break;}
case 0xc188: { next=0xc18c;
if(memcmp(g_rom+pc,"\x06\x41\x01\x00",4))return 0;
uint32_t b=0x100u & 0xffffu;
uint32_t a=g_cpu.D[1] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[1]=(g_cpu.D[1]&0xffff0000u)|(uint16_t)(value);
slot=218;break;}
case 0xc18c: { next=0xc190;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xf4",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0xc182u;
slot=219;break;}
case 0xc190: { next=0xc192;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=220;break;}
case 0xc1a6: { next=0xc1a8;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=221;break;}
case 0xc1a8: { next=0xc1ae;
if(memcmp(g_rom+pc,"\x41\xf9\x00\xc0\x00\x04",6))return 0;
g_cpu.A[0]=0xc00004u;
slot=222;break;}
case 0xc1ae: { next=0xc1b4;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xc0\x00\x00",6))return 0;
g_cpu.A[1]=0xc00000u;
slot=223;break;}
case 0xc1b4: { next=0xc1ba;
if(memcmp(g_rom+pc,"\x20\xbc\x40\x00\x00\x00",6))return 0;
uint32_t value=0x40000000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=224;break;}
case 0xc1ba: { next=0xc1be;
if(memcmp(g_rom+pc,"\x30\x3c\x3f\xff",4))return 0;
uint32_t value=0x3fffu & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=225;break;}
case 0xc1be: { next=0xc1c0;
if(memcmp(g_rom+pc,"\x22\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=226;break;}
case 0xc1c0: { next=0xc1c4;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0xc1beu;
slot=227;break;}
case 0xc1c4: { next=0xc1ca;
if(memcmp(g_rom+pc,"\x20\xbc\xc0\x00\x00\x00",6))return 0;
uint32_t value=0xc0000000u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=228;break;}
case 0xc1ca: { next=0xc1cc;
if(memcmp(g_rom+pc,"\x70\x1f",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x1f;
render_nz(g_cpu.D[0],4);
slot=229;break;}
case 0xc1cc: { next=0xc1ce;
if(memcmp(g_rom+pc,"\x22\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=230;break;}
case 0xc1ce: { next=0xc1d2;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0xc1ccu;
slot=231;break;}
case 0xc1d2: { next=0xc1d8;
if(memcmp(g_rom+pc,"\x20\xbc\x40\x00\x00\x10",6))return 0;
uint32_t value=0x40000010u & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=232;break;}
case 0xc1d8: { next=0xc1da;
if(memcmp(g_rom+pc,"\x70\x13",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x13;
render_nz(g_cpu.D[0],4);
slot=233;break;}
case 0xc1da: { next=0xc1dc;
if(memcmp(g_rom+pc,"\x22\x81",2))return 0;
uint32_t value=g_cpu.D[1] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=234;break;}
case 0xc1dc: { next=0xc1e0;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xfc",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0xc1dau;
slot=235;break;}
case 0xc1e0: { next=0xc1e2;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=236;break;}
case 0xc1e2: { next=0xc1ec;
if(memcmp(g_rom+pc,"\x23\xfc\xc0\x00\x00\x00\x00\xc0\x00\x04",10))return 0;
uint32_t value=0xc0000000u & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=237;break;}
case 0xc1ec: { next=0xc1f6;
if(memcmp(g_rom+pc,"\x23\xfc\x08\x00\x0e\xee\x00\xc0\x00\x00",10))return 0;
uint32_t value=0x8000eeeu & 0xffffffffu;
m68k_write32(0xc00000u,(uint32_t)(value));
render_nz(value,4);
slot=238;break;}
case 0xc1f6: { next=0xc200;
if(memcmp(g_rom+pc,"\x23\xfc\xc0\x22\x00\x00\x00\xc0\x00\x04",10))return 0;
uint32_t value=0xc0220000u & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=239;break;}
case 0xc200: { next=0xc208;
if(memcmp(g_rom+pc,"\x33\xfc\x00\xe0\x00\xc0\x00\x00",8))return 0;
uint32_t value=0xe0u & 0xffffu;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=240;break;}
case 0xc208: { next=0xc212;
if(memcmp(g_rom+pc,"\x23\xfc\xc0\x42\x00\x00\x00\xc0\x00\x04",10))return 0;
uint32_t value=0xc0420000u & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=241;break;}
case 0xc212: { next=0xc21a;
if(memcmp(g_rom+pc,"\x33\xfc\x00\xee\x00\xc0\x00\x00",8))return 0;
uint32_t value=0xeeu & 0xffffu;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=242;break;}
case 0xc21a: { next=0xc224;
if(memcmp(g_rom+pc,"\x23\xfc\xc0\x62\x00\x00\x00\xc0\x00\x04",10))return 0;
uint32_t value=0xc0620000u & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=243;break;}
case 0xc224: { next=0xc22c;
if(memcmp(g_rom+pc,"\x33\xfc\x02\x6e\x00\xc0\x00\x00",8))return 0;
uint32_t value=0x26eu & 0xffffu;
m68k_write16(0xc00000u,(uint16_t)(value));
render_nz(value,2);
slot=244;break;}
case 0xc22c: { next=0xc22e;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=245;break;}
case 0xc22e: { next=0xc238;
if(memcmp(g_rom+pc,"\x23\xfc\x40\x20\x00\x00\x00\xc0\x00\x04",10))return 0;
uint32_t value=0x40200000u & 0xffffffffu;
m68k_write32(0xc00004u,(uint32_t)(value));
render_nz(value,4);
slot=246;break;}
case 0xc238: { next=0xc23c;
if(memcmp(g_rom+pc,"\x30\x3c\x02\xf7",4))return 0;
uint32_t value=0x2f7u & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=247;break;}
case 0xc23c: { next=0xc240;
if(memcmp(g_rom+pc,"\x41\xfa\x00\x24",4))return 0;
g_cpu.A[0]=0xc262u;
slot=248;break;}
case 0xc240: { next=0xc246;
if(memcmp(g_rom+pc,"\x43\xf9\x00\xc0\x00\x00",6))return 0;
g_cpu.A[1]=0xc00000u;
slot=249;break;}
case 0xc246: { next=0xc248;
if(memcmp(g_rom+pc,"\x12\x18",2))return 0;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[1]=(g_cpu.D[1]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=250;break;}
case 0xc248: { next=0xc24a;
if(memcmp(g_rom+pc,"\x74\x07",2))return 0;
g_cpu.D[2]=(uint32_t)(int32_t)(int8_t)0x7;
render_nz(g_cpu.D[2],4);
slot=251;break;}
case 0xc24a: { next=0xc24c;
if(memcmp(g_rom+pc,"\x76\x00",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[3],4);
slot=252;break;}
case 0xc24c: { next=0xc24e;
if(memcmp(g_rom+pc,"\xe9\x8b",2))return 0;
uint32_t a=g_cpu.D[3] & 0xffffffffu;
uint32_t carry=(a>>28)&1;
uint32_t value=(a<<4)&0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
g_cpu.SR=(g_cpu.SR&~17u)|(carry?17:0);
slot=253;break;}
case 0xc24e: { next=0xc250;
if(memcmp(g_rom+pc,"\x05\x01",2))return 0;
uint32_t tested=g_cpu.D[1] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<(g_cpu.D[2]&31u)))?0:4);
slot=254;break;}
case 0xc250: { next=0xc252;
if(memcmp(g_rom+pc,"\x67\x04",2))return 0;
next=((g_cpu.SR&4)!=0)?0xc256u:next;
slot=255;break;}
case 0xc252: { next=0xc256;
if(memcmp(g_rom+pc,"\x08\xc3\x00\x00",4))return 0;
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[3]&(1u<<0))?0:4);
g_cpu.D[3]|=(1u<<0);
slot=256;break;}
case 0xc256: { next=0xc25a;
if(memcmp(g_rom+pc,"\x51\xca\xff\xf4",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[2]-1);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0xc24cu;
slot=257;break;}
case 0xc25a: { next=0xc25c;
if(memcmp(g_rom+pc,"\x22\x83",2))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[1] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=258;break;}
case 0xc25c: { next=0xc260;
if(memcmp(g_rom+pc,"\x51\xc8\xff\xe8",4))return 0;
uint32_t value=(uint16_t)(g_cpu.D[0]-1);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=0xc246u;
slot=259;break;}
case 0xc260: { next=0xc262;
if(memcmp(g_rom+pc,"\x4e\x75",2))return 0;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=260;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_error49_instructions++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);if(pc==0xbebeu)umk3_terminal50_tick(pc);return 1;}
