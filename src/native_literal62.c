/* AUTO-GENERATED static C. See generate_literal62.py and LITERAL62_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_literal62_instructions;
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

static const unsigned pcs[]={0x15de2,0x1b5e4,0x1b69a,0x1b7fe,0x1e9aa,0x1e9b0,0x1e9b2,0x1e9b4,0x1e9b6,0x1e9b8,0x1e9bc,0x1e9c2,0x1e9c6,0x1e9ca,0x1e9cc,0x1e9d0,0x1ebc2,0x1ebe0,0x1f254,0x1f258,0x1f25a,0x1f25e,0x1f264,0x239ae,0x264e0,0x26b84,0x2bdb2,0x2bdb4,0x2bdb6,0x2bdb8,0x2bdba,0x2bdc0,0x2bdc6,0x2bdca,0x2bdcc,0x2bdd0,0x2bdd6,0x2bdd8,0x2de26,0x2ea0c,0x2ef7e,0x2ef82,0x2ef88,0x2ef8a,0x2ef8e,0x2ef90,0x2ef94,0x2ef9a,0x2efdc,0x2efde,0x2efe4,0x2efea,0x2eff0,0x2eff2,0x30cb4,0x56870};
static unsigned costs[sizeof(pcs)/sizeof(pcs[0])];static uint64_t hits[sizeof(pcs)/sizeof(pcs[0])];static int initialized,disabled;
static void initialize(void){if(!initialized){disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!disabled)for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
int umk3_literal62_control_kind(unsigned pc){initialize();if(disabled)return 0;switch(pc){case 0x2bdba:return 2;case 0x2bdd8:return 2;case 0x2ef82:return 2;case 0x2efde:return 2;case 0x2efe4:return 2;case 0x2efea:return 2;case 0x2eff2:return 2;default:return 0;}}
int umk3_native_literal62_step(unsigned pc){if(pc<0x15de2||pc>0x56870)return 0;initialize();if(disabled)return 0;unsigned next=pc,slot;switch(pc){
case 0x15de2: { next=0x15de8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\x89\x4e",6))return 0;
next=0x1894eu;
slot=0;break;}
case 0x1b5e4: { next=0x1b5e8;
if(memcmp(g_rom+pc,"\x60\x00\x00\xbc",4))return 0;
next=(1)?0x1b6a2u:next;
slot=1;break;}
case 0x1b69a: { next=0x1b6a0;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=2;break;}
case 0x1b7fe: { next=0x1b802;
if(memcmp(g_rom+pc,"\x60\x00\xfe\xa2",4))return 0;
next=(1)?0x1b6a2u:next;
slot=3;break;}
case 0x1e9aa: { next=0x1e9b0;
if(memcmp(g_rom+pc,"\x3b\x7c\x06\x09\x00\x3e",6))return 0;
uint32_t value=0x609u & 0xffffu;
m68k_write16((uint32_t)(g_cpu.A[5] + (62)),(uint16_t)(value));
render_nz(value,2);
slot=4;break;}
case 0x1e9b0: { next=0x1e9b2;
if(memcmp(g_rom+pc,"\x58\x89",2))return 0;
g_cpu.A[1]+=4;
slot=5;break;}
case 0x1e9b2: { next=0x1e9b4;
if(memcmp(g_rom+pc,"\x72\x00",2))return 0;
g_cpu.D[1]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[1],4);
slot=6;break;}
case 0x1e9b4: { next=0x1e9b6;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=7;break;}
case 0x1e9b6: { next=0x1e9b8;
if(memcmp(g_rom+pc,"\x76\x00",2))return 0;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[3],4);
slot=8;break;}
case 0x1e9b8: { next=0x1e9bc;
if(memcmp(g_rom+pc,"\x2b\x43\x00\x52",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[5] + (82)),(uint32_t)(value));
render_nz(value,4);
slot=9;break;}
case 0x1e9bc: { next=0x1e9c2;
if(memcmp(g_rom+pc,"\x26\x3c\x00\x00\xe0\x00",6))return 0;
uint32_t value=0xe000u & 0xffffffffu;
g_cpu.D[3]=value;
render_nz(value,4);
slot=10;break;}
case 0x1e9c2: { next=0x1e9c6;
if(memcmp(g_rom+pc,"\x21\x43\x00\x04",4))return 0;
uint32_t value=g_cpu.D[3] & 0xffffffffu;
m68k_write32((uint32_t)(g_cpu.A[0] + (4)),(uint32_t)(value));
render_nz(value,4);
slot=11;break;}
case 0x1e9c6: { next=0x1e9ca;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1e9d6u;
slot=12;break;}
case 0x1e9ca: { next=0x1e9cc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=13;break;}
case 0x1e9cc: { next=0x1e9d0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=14;break;}
case 0x1e9d0: { next=0x1e9d6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xed\x8e",6))return 0;
next=0x1ed8eu;
slot=15;break;}
case 0x1ebc2: { next=0x1ebc8;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=16;break;}
case 0x1ebe0: { next=0x1ebe6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=17;break;}
case 0x1f254: { next=0x1f258;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x1f264u;
slot=18;break;}
case 0x1f258: { next=0x1f25a;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=19;break;}
case 0x1f25a: { next=0x1f25e;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=20;break;}
case 0x1f25e: { next=0x1f264;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=21;break;}
case 0x1f264: { next=0x1f268;
if(memcmp(g_rom+pc,"\x60\x00\xd7\xa2",4))return 0;
next=(1)?0x1ca08u:next;
slot=22;break;}
case 0x239ae: { next=0x239b2;
if(memcmp(g_rom+pc,"\x60\x00\x32\x58",4))return 0;
next=(1)?0x26c08u:next;
slot=23;break;}
case 0x264e0: { next=0x264e4;
if(memcmp(g_rom+pc,"\x60\x00\x07\x26",4))return 0;
next=(1)?0x26c08u:next;
slot=24;break;}
case 0x26b84: { next=0x26b88;
if(memcmp(g_rom+pc,"\x60\x00\x02\xa6",4))return 0;
next=(1)?0x26e2cu:next;
slot=25;break;}
case 0x2bdb2: { next=0x2bdb4;
if(memcmp(g_rom+pc,"\x53\x8b",2))return 0;
g_cpu.A[3]-=1;
slot=26;break;}
case 0x2bdb4: { next=0x2bdb6;
if(memcmp(g_rom+pc,"\x2e\x0b",2))return 0;
uint32_t value=g_cpu.A[3] & 0xffffffffu;
g_cpu.D[7]=value;
render_nz(value,4);
slot=27;break;}
case 0x2bdb6: { next=0x2bdb8;
if(memcmp(g_rom+pc,"\x67\x26",2))return 0;
next=((g_cpu.SR&4)!=0)?0x2bddeu:next;
slot=28;break;}
case 0x2bdb8: { next=0x2bdba;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=29;break;}
case 0x2bdba: { next=0x2bdc0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bdc0u);
next=target;
slot=30;break;}
case 0x2bdc0: { next=0x2bdc6;
if(memcmp(g_rom+pc,"\x24\x7c\x00\x00\x00\x0c",6))return 0;
uint32_t value=0xcu & 0xffffffffu;
g_cpu.A[2]=value;
slot=31;break;}
case 0x2bdc6: { next=0x2bdca;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2bdd6u;
slot=32;break;}
case 0x2bdca: { next=0x2bdcc;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=33;break;}
case 0x2bdcc: { next=0x2bdd0;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=34;break;}
case 0x2bdd0: { next=0x2bdd6;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\xbe\x24",6))return 0;
next=0x2be24u;
slot=35;break;}
case 0x2bdd6: { next=0x2bdd8;
if(memcmp(g_rom+pc,"\x70\x08",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x8;
render_nz(g_cpu.D[0],4);
slot=36;break;}
case 0x2bdd8: { next=0x2bdde;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2bddeu);
next=target;
slot=37;break;}
case 0x2de26: { next=0x2de2c;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x02\x6c\x08",6))return 0;
next=0x26c08u;
slot=38;break;}
case 0x2ea0c: { next=0x2ea12;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\x54",6))return 0;
next=0x1f254u;
slot=39;break;}
case 0x2ef7e: { next=0x2ef82;
if(memcmp(g_rom+pc,"\x32\x7c\x00\x03",4))return 0;
uint32_t value=0x3u & 0xffffu;
g_cpu.A[1]=(uint32_t)(int32_t)(int16_t)value;
slot=40;break;}
case 0x2ef82: { next=0x2ef88;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbc\x9c",6))return 0;
uint32_t target=0x1bc9cu;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2ef88u);
next=target;
slot=41;break;}
case 0x2ef88: { next=0x2ef8a;
if(memcmp(g_rom+pc,"\x70\x03",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0x3;
render_nz(g_cpu.D[0],4);
slot=42;break;}
case 0x2ef8a: { next=0x2ef8e;
if(memcmp(g_rom+pc,"\x4d\xfa\x00\x0e",4))return 0;
g_cpu.A[6]=0x2ef9au;
slot=43;break;}
case 0x2ef8e: { next=0x2ef90;
if(memcmp(g_rom+pc,"\x29\x0e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[4]-=4;
m68k_write32((uint32_t)(g_cpu.A[4] + (0)),(uint32_t)(value));
render_nz(value,4);
slot=44;break;}
case 0x2ef90: { next=0x2ef94;
if(memcmp(g_rom+pc,"\x3c\x7c\x00\x00",4))return 0;
uint32_t value=0x0u & 0xffffu;
g_cpu.A[6]=(uint32_t)(int32_t)(int16_t)value;
slot=45;break;}
case 0x2ef94: { next=0x2ef9a;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xbf\xfc",6))return 0;
next=0x1bffcu;
slot=46;break;}
case 0x2ef9a: { next=0x2ef9e;
if(memcmp(g_rom+pc,"\x60\x00\x17\xbe",4))return 0;
next=(1)?0x3075au:next;
slot=47;break;}
case 0x2efdc: { next=0x2efde;
if(memcmp(g_rom+pc,"\x22\x4e",2))return 0;
uint32_t value=g_cpu.A[6] & 0xffffffffu;
g_cpu.A[1]=value;
slot=48;break;}
case 0x2efde: { next=0x2efe4;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x47\x8a",6))return 0;
uint32_t target=0x1478au;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2efe4u);
next=target;
slot=49;break;}
case 0x2efe4: { next=0x2efea;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\xbd\x38",6))return 0;
uint32_t target=0x1bd38u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2efeau);
next=target;
slot=50;break;}
case 0x2efea: { next=0x2eff0;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x02\x8b\x54",6))return 0;
uint32_t target=0x28b54u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eff0u);
next=target;
slot=51;break;}
case 0x2eff0: { next=0x2eff2;
if(memcmp(g_rom+pc,"\x70\x0a",2))return 0;
g_cpu.D[0]=(uint32_t)(int32_t)(int8_t)0xa;
render_nz(g_cpu.D[0],4);
slot=52;break;}
case 0x2eff2: { next=0x2eff8;
if(memcmp(g_rom+pc,"\x4e\xb9\x00\x01\x43\xe0",6))return 0;
uint32_t target=0x143e0u;
g_cpu.A[7]-=4;
m68k_write32(g_cpu.A[7],0x2eff8u);
next=target;
slot=53;break;}
case 0x30cb4: { next=0x30cba;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xf2\xa4",6))return 0;
next=0x1f2a4u;
slot=54;break;}
case 0x56870: { next=0x56876;
if(memcmp(g_rom+pc,"\x4e\xf9\x00\x01\xca\x08",6))return 0;
next=0x1ca08u;
slot=55;break;}
default:return 0;}unsigned cycles=costs[slot];g_cpu.PC=next&0xffffffu;umk3_trace_pc(pc);umk3_literal62_instructions++;hits[slot]++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;}
void umk3_literal62_summary(void){if(!getenv("UMK3_PROFILE"))return;FILE *f=fopen("literal62_native_pc.csv","wb");if(!f)abort();fputs("pc,instructions\n",f);for(unsigned j=0;j<sizeof(pcs)/sizeof(pcs[0]);j++)if(hits[j])fprintf(f,"%06X,%llu\n",pcs[j],(unsigned long long)hits[j]);if(fclose(f))abort();}
