/* Static translation of original BD94..BDA5, one instruction per step.
 * PC's high byte is architectural data here: BSR saves it; CLR.B removes it.
 * Preserve it only through these diagnosed sites. No CPU layout change. */
#include "genesis_runtime.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
extern unsigned umk3_baseline_instruction_cycles(uint32_t);
extern uint32_t umk3_startup_prepare(uint32_t);
extern void umk3_trace_pc(uint32_t);
uint64_t umk3_panic48_instructions;
static const unsigned pcs[]={0xbd94,0xbd96,0xbd98,0xbd9a,0xbd9c,0xbda0,0xbda2,0xbda4};
static unsigned costs[8];static int initialized,off;
int umk3_panic48_contains(uint32_t pc){pc&=0xffffffu;for(unsigned j=0;j<8;j++)if(pcs[j]==pc)return 1;return 0;}
uint32_t umk3_panic48_pc(uint32_t pc){return umk3_panic48_contains(pc)?pc:pc&0xffffffu;}
uint32_t umk3_panic48_prepare(uint32_t raw){uint32_t pc=umk3_startup_prepare(raw&0xffffffu);return pc==(raw&0xffffffu)?umk3_panic48_pc(raw):pc;}
static void initialize(void){if(!initialized){off=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;if(!off)for(unsigned j=0;j<8;j++)costs[j]=umk3_baseline_instruction_cycles(pcs[j]);initialized=1;}}
static int signature(void){static const unsigned char bytes[]={0x70,0,0x10,0x17,0x42,0x17,0x4e,0x75,0x48,0xe7,0xff,0xff,0x61,0xf2,0x3f,0,0x2c,0x4f};return !memcmp(g_rom+0xbd94,bytes,sizeof bytes);}
int umk3_panic48_control_kind(uint32_t pc){initialize();if(off||!signature())return 0;pc&=0xffffffu;return pc==0xbda0?2:pc==0xbd9a?3:0;}
static void nz(unsigned value,unsigned size){unsigned mask=size==1?255:size==2?65535:~0u,sign=size==1?128:size==2?32768:0x80000000u;value&=mask;g_cpu.SR=(g_cpu.SR&~15u)|(!value?4u:0u)|((value&sign)?8u:0u);}
int umk3_native_panic48_step(uint32_t raw){
 unsigned pc=raw&0xffffffu;if(!umk3_panic48_contains(pc))return 0;initialize();if(off||!signature())return 0;
 uint32_t next=raw+2;unsigned slot;
 switch(pc){
 case 0xbd94:g_cpu.D[0]=0;nz(0,4);slot=0;break;
 case 0xbd96:{unsigned value=m68k_read8(g_cpu.A[7]);g_cpu.D[0]=(g_cpu.D[0]&0xffffff00u)|value;nz(value,1);slot=1;break;}
 case 0xbd98:m68k_write8(g_cpu.A[7],0);nz(0,1);slot=2;break;
 case 0xbd9a:next=m68k_read32(g_cpu.A[7]);g_cpu.A[7]+=4;slot=3;break;
 case 0xbd9c:{
  uint32_t saved[16],sp=g_cpu.A[7];memcpy(saved,g_cpu.D,32);memcpy(saved+8,g_cpu.A,32);
  /* MC68000 stores the original base register, not its decremented value. */
  for(int j=15;j>=0;j--){sp-=4;m68k_write32(sp,saved[j]);}g_cpu.A[7]=sp;next=raw+4;slot=4;break;
 }
 case 0xbda0:g_cpu.A[7]-=4;m68k_write32(g_cpu.A[7],raw+2);next=raw-12;slot=5;break;
 case 0xbda2:g_cpu.A[7]-=2;m68k_write16(g_cpu.A[7],(uint16_t)g_cpu.D[0]);nz(g_cpu.D[0],2);slot=6;break;
 case 0xbda4:g_cpu.A[6]=g_cpu.A[7];slot=7;break;
 default:return 0;
 }
 unsigned cycles=costs[slot];g_cpu.PC=umk3_panic48_pc(next);umk3_trace_pc(pc);umk3_panic48_instructions++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);return 1;
}
