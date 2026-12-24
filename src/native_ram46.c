/* AUTO-GENERATED static C. See generate_native_ram46.py and RAM46_MAP.json.
 * No live decoder/exec_one or runtime effective-address opcode evaluation.
 * Each case retires ONE original instruction, preserving IRQ/yield sites. */
#include "genesis_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t pc);
extern void umk3_trace_pc(uint32_t pc);
uint64_t umk3_ram_instructions;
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

static uint16_t ram_word(uint32_t a){return (uint16_t)((g_ram[a&65535u]<<8)|g_ram[(a+1u)&65535u]);}
static const unsigned char sig0[]={48,60,135,5,192,249,0,255,0,20,6,64,54,25,51,192,0,255,0,20,78,117};
static const unsigned char mask0[]={255,255,0,0,255,255,255,255,255,255,255,255,0,0,255,255,255,255,255,255,255,255};
static unsigned costs0[5];
static int step0(uint32_t base,unsigned off){ uint32_t next=0;unsigned slot=0;switch(off){
case 0: { /* move.w #$8705, d0 */ next=base+4;
uint32_t value=ram_word(base+2u) & 0xffffu;
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=0;break;}
case 4: { /* mulu.w $ff0014.l, d0 */ next=base+10;
uint32_t value=m68k_read16(0xff0014u);
g_cpu.D[0]=(uint32_t)(uint16_t)g_cpu.D[0]*value;
render_nz(g_cpu.D[0],4);
slot=1;break;}
case 10: { /* addi.w #$3619, d0 */ next=base+14;
uint32_t b=ram_word(base+12u) & 0xffffu;
uint32_t a=g_cpu.D[0] & 0xffffu;
uint32_t value=a+b;
render_arith(a,b,value,2,1,0);
g_cpu.D[0]=(g_cpu.D[0]&0xffff0000u)|(uint16_t)(value);
slot=2;break;}
case 14: { /* move.w d0, $ff0014.l */ next=base+20;
uint32_t value=g_cpu.D[0] & 0xffffu;
m68k_write16(0xff0014u,(uint16_t)(value));
render_nz(value,2);
slot=3;break;}
case 20: { /* rts  */ next=base+22;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=4;break;}
default:return 0;}
 g_cpu.PC=next&0xffffffu;umk3_trace_pc(base+off);umk3_ram_instructions++;g_native_insn_count++;
 g_cycle_accumulator+=costs0[slot];g_audio_cycle_counter+=costs0[slot];
 if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(costs0[slot]);return 1;}
static const unsigned char sig1[]={118,0,120,0,122,0,67,249,0,0,244,208,52,60,0,5,22,25,24,24,9,0,103,0,0,6,9,128,7,197,81,202,255,240,128,133,78,117};
static const unsigned char mask1[]={255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255};
static unsigned costs1[14];
static int step1(uint32_t base,unsigned off){ uint32_t next=0;unsigned slot=0;switch(off){
case 0: { /* moveq #$0, d3 */ next=base+2;
g_cpu.D[3]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[3],4);
slot=0;break;}
case 2: { /* moveq #$0, d4 */ next=base+4;
g_cpu.D[4]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[4],4);
slot=1;break;}
case 4: { /* moveq #$0, d5 */ next=base+6;
g_cpu.D[5]=(uint32_t)(int32_t)(int8_t)0x0;
render_nz(g_cpu.D[5],4);
slot=2;break;}
case 6: { /* lea.l $f4d0.l, a1 */ next=base+12;
g_cpu.A[1]=0xf4d0u;
slot=3;break;}
case 12: { /* move.w #$5, d2 */ next=base+16;
uint32_t value=0x5u & 0xffffu;
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
render_nz(value,2);
slot=4;break;}
case 16: { /* move.b (a1)+, d3 */ next=base+18;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[1] + (0)));
g_cpu.A[1]+=1;
g_cpu.D[3]=(g_cpu.D[3]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=5;break;}
case 18: { /* move.b (a0)+, d4 */ next=base+20;
uint32_t value=m68k_read8((uint32_t)(g_cpu.A[0] + (0)));
g_cpu.A[0]+=1;
g_cpu.D[4]=(g_cpu.D[4]&0xffffff00u)|(uint8_t)(value);
render_nz(value,1);
slot=6;break;}
case 20: { /* btst.l d4, d0 */ next=base+22;
uint32_t tested=g_cpu.D[0] & 0xffffffffu;
g_cpu.SR=(g_cpu.SR&~4u)|((tested&(1u<<(g_cpu.D[4]&31u)))?0:4);
slot=7;break;}
case 22: { /* beq.w $f49a */ next=base+26;
next=((g_cpu.SR&4)!=0)?(base+0x1eu):next;
slot=8;break;}
case 26: { /* bclr.b d4, d0 */ next=base+28;
uint32_t mask=1u<<(g_cpu.D[4]&31u);
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[0]&mask)?0:4);
g_cpu.D[0]&=~mask;
slot=9;break;}
case 28: { /* bset.b d3, d5 */ next=base+30;
uint32_t mask=1u<<(g_cpu.D[3]&31u);
g_cpu.SR=(g_cpu.SR&~4u)|((g_cpu.D[5]&mask)?0:4);
g_cpu.D[5]|=mask;
slot=10;break;}
case 30: { /* dbra d2, $f48c */ next=base+34;
uint32_t value=(uint16_t)(g_cpu.D[2]-1);
g_cpu.D[2]=(g_cpu.D[2]&0xffff0000u)|(uint16_t)(value);
if(value!=65535)next=(base+0x10u);
slot=11;break;}
case 34: { /* or.l d5, d0 */ next=base+36;
uint32_t b=g_cpu.D[5] & 0xffffffffu;
uint32_t a=g_cpu.D[0] & 0xffffffffu;
uint32_t value=a|b;
g_cpu.D[0]=value;
render_nz(value,4);
slot=12;break;}
case 36: { /* rts  */ next=base+38;
next=m68k_read32(g_cpu.A[7]);
g_cpu.A[7]+=4;
slot=13;break;}
default:return 0;}
 g_cpu.PC=next&0xffffffu;umk3_trace_pc(base+off);umk3_ram_instructions++;g_native_insn_count++;
 g_cycle_accumulator+=costs1[slot];g_audio_cycle_counter+=costs1[slot];
 if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(costs1[slot]);return 1;}
static int initialized,disabled,last_id=-1;static uint32_t last_base;
static void init_ram(void){if(initialized)return;initialized=1;disabled=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;
costs0[0]=umk3_baseline_instruction_cycles(0xe794);
costs0[1]=umk3_baseline_instruction_cycles(0xe798);
costs0[2]=umk3_baseline_instruction_cycles(0xe79e);
costs0[3]=umk3_baseline_instruction_cycles(0xe7a2);
costs0[4]=umk3_baseline_instruction_cycles(0xe7a8);
costs1[0]=umk3_baseline_instruction_cycles(0xf47c);
costs1[1]=umk3_baseline_instruction_cycles(0xf47e);
costs1[2]=umk3_baseline_instruction_cycles(0xf480);
costs1[3]=umk3_baseline_instruction_cycles(0xf482);
costs1[4]=umk3_baseline_instruction_cycles(0xf488);
costs1[5]=umk3_baseline_instruction_cycles(0xf48c);
costs1[6]=umk3_baseline_instruction_cycles(0xf48e);
costs1[7]=umk3_baseline_instruction_cycles(0xf490);
costs1[8]=umk3_baseline_instruction_cycles(0xf492);
costs1[9]=umk3_baseline_instruction_cycles(0xf496);
costs1[10]=umk3_baseline_instruction_cycles(0xf498);
costs1[11]=umk3_baseline_instruction_cycles(0xf49a);
costs1[12]=umk3_baseline_instruction_cycles(0xf49e);
costs1[13]=umk3_baseline_instruction_cycles(0xf4a0);
}
static int matches(int id,uint32_t base){if(base<0xff0000u||(base&1u))return 0;const unsigned char *sig,*mask;unsigned size;switch(id){
case 0:sig=sig0;mask=mask0;size=sizeof(sig0);break;
case 1:sig=sig1;mask=mask1;size=sizeof(sig1);break;
default:return 0;}if(base+size>0x1000000u)return 0;for(unsigned i=0;i<size;i++)if((g_ram[(base+i)&65535u]&mask[i])!=(sig[i]&mask[i]))return 0;return 1;}
static int site_kind(int id,unsigned off){switch(id){
case 0:switch(off){case 0:return 1;case 4:return 1;case 10:return 1;case 14:return 1;case 20:return 3;default:return 0;}
case 1:switch(off){case 0:return 1;case 2:return 1;case 4:return 1;case 6:return 1;case 12:return 1;case 16:return 1;case 18:return 1;case 20:return 1;case 22:return 1;case 26:return 1;case 28:return 1;case 30:return 1;case 34:return 1;case 36:return 3;default:return 0;}
default:return 0;}}
static int locate(uint32_t pc,uint32_t *base){init_ram();pc&=0xffffffu;if(disabled||pc<0xff0000u||(pc&1u))return -1;
 if(last_id>=0&&site_kind(last_id,pc-last_base)&&matches(last_id,last_base)){*base=last_base;return last_id;}
if(pc>=0u&&matches(0,pc-0u)){last_id=0;last_base=pc-0u;*base=last_base;return 0;}
if(pc>=4u&&matches(0,pc-4u)){last_id=0;last_base=pc-4u;*base=last_base;return 0;}
if(pc>=10u&&matches(0,pc-10u)){last_id=0;last_base=pc-10u;*base=last_base;return 0;}
if(pc>=14u&&matches(0,pc-14u)){last_id=0;last_base=pc-14u;*base=last_base;return 0;}
if(pc>=20u&&matches(0,pc-20u)){last_id=0;last_base=pc-20u;*base=last_base;return 0;}
if(pc>=0u&&matches(1,pc-0u)){last_id=1;last_base=pc-0u;*base=last_base;return 1;}
if(pc>=2u&&matches(1,pc-2u)){last_id=1;last_base=pc-2u;*base=last_base;return 1;}
if(pc>=4u&&matches(1,pc-4u)){last_id=1;last_base=pc-4u;*base=last_base;return 1;}
if(pc>=6u&&matches(1,pc-6u)){last_id=1;last_base=pc-6u;*base=last_base;return 1;}
if(pc>=12u&&matches(1,pc-12u)){last_id=1;last_base=pc-12u;*base=last_base;return 1;}
if(pc>=16u&&matches(1,pc-16u)){last_id=1;last_base=pc-16u;*base=last_base;return 1;}
if(pc>=18u&&matches(1,pc-18u)){last_id=1;last_base=pc-18u;*base=last_base;return 1;}
if(pc>=20u&&matches(1,pc-20u)){last_id=1;last_base=pc-20u;*base=last_base;return 1;}
if(pc>=22u&&matches(1,pc-22u)){last_id=1;last_base=pc-22u;*base=last_base;return 1;}
if(pc>=26u&&matches(1,pc-26u)){last_id=1;last_base=pc-26u;*base=last_base;return 1;}
if(pc>=28u&&matches(1,pc-28u)){last_id=1;last_base=pc-28u;*base=last_base;return 1;}
if(pc>=30u&&matches(1,pc-30u)){last_id=1;last_base=pc-30u;*base=last_base;return 1;}
if(pc>=34u&&matches(1,pc-34u)){last_id=1;last_base=pc-34u;*base=last_base;return 1;}
if(pc>=36u&&matches(1,pc-36u)){last_id=1;last_base=pc-36u;*base=last_base;return 1;}
return -1;}
int umk3_native_ram_control_kind(uint32_t pc){uint32_t base;int id=locate(pc,&base);return id<0?0:(site_kind(id,(pc&0xffffffu)-base)==3?3:0);}
int umk3_native_ram_step(uint32_t pc){uint32_t base;int id=locate(pc,&base);if(id<0)return 0;switch(id){
case 0:return step0(base,(pc&0xffffffu)-base);
case 1:return step1(base,(pc&0xffffffu)-base);
default:return 0;}}
