/* Original fatal BRA.B BEBE remains a real retired guest instruction.
 * The existing host cycle-budget yield keeps video/events alive without
 * changing CPU, stack, SR, memory or the 10-cycle instruction charge. */
#include "genesis_runtime.h"
#include "m68k_interp.h"
#include <stdio.h>
#include <stdlib.h>
extern void umk3_terminal50_host_budget(void);
extern uint64_t g_frame_count;
uint64_t umk3_terminal50_instructions;
static uint64_t trace_frame=~0ull;
static void trace(void){
 if(!getenv("UMK3_QA_TERMINAL50_TRACE")||trace_frame==g_frame_count)return;
 trace_frame=g_frame_count;uint64_t h=14695981039346656037ull;
 uint32_t words[19];for(unsigned j=0;j<8;j++){words[j]=g_cpu.D[j];words[8+j]=g_cpu.A[j];}words[16]=g_cpu.SR;words[17]=g_cpu.PC;words[18]=g_cpu.USP;
 for(unsigned j=0;j<19;j++)for(unsigned k=0;k<4;k++){h^=(words[j]>>(8*k))&255u;h*=1099511628211ull;}
 for(unsigned j=0;j<65536;j++){h^=g_ram[j];h*=1099511628211ull;}
 FILE *f=fopen("terminal50_frames.csv",umk3_terminal50_instructions==1?"wb":"ab");if(!f)abort();
 fprintf(f,"%llu,%llu,%016llX,%06X,%08X,%04X\n",(unsigned long long)g_frame_count,(unsigned long long)umk3_terminal50_instructions,(unsigned long long)h,g_cpu.PC,g_cpu.A[7],g_cpu.SR);fclose(f);
}
int umk3_terminal50_is_original(uint32_t pc){return(pc&0xffffffu)==0xbebeu&&g_rom[0xbebe]==0x60&&g_rom[0xbebf]==0xfe;}
void umk3_terminal50_tick(uint32_t pc){
 if(!umk3_terminal50_is_original(pc)||g_cpu.PC!=0xbebeu)return;
 umk3_terminal50_instructions++;
 /* No new guest state. Native and reference dispatcher limits start fresh
  * only at the verified original self-loop, never at arbitrary busy loops. */
 g_m68ki_insn_count=0;
 trace();
 umk3_terminal50_host_budget();
}
void umk3_terminal50_summary(void){fprintf(stderr,"PORT_TERMINAL50 instructions=%llu PC=%06X SP=%08X SR=%04X\n",(unsigned long long)umk3_terminal50_instructions,g_cpu.PC,g_cpu.A[7],g_cpu.SR);}
