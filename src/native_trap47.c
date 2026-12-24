/* Explicit-PC bridge for generated UMK3 TRAP #n sites. Native primitives
 * construct/pop real frames; the normal instruction driver runs the handler.
 * No wrapper RTE flag is fabricated. Other exception classes remain separate. */
#include "genesis_runtime.h"
#include "m68k_interp.h"
#include <stdio.h>
#include <stdlib.h>
extern int umk3_exception46_kind(uint32_t),umk3_terminal50_is_original(uint32_t);
uint64_t umk3_generated_trap47_calls;
static void fail(uint32_t pc, int status){
 fprintf(stderr,"[TRAP47] unsupported exception excursion pc=%06X status=%d\n",pc,status);abort();
}
void umk3_generated_trap47(uint8_t vector,uint32_t pc){
 pc&=0xffffffu;
 if(vector<32||vector>47||umk3_exception46_kind(pc)!=4||
    (m68k_read16(pc)&15u)!=(unsigned)(vector-32u)||!(g_cpu.SR&SR_S))fail(pc,-1);
 /* Generated code does not otherwise keep PC at every instruction. */
 g_cpu.PC=pc;umk3_generated_trap47_calls++;
 unsigned depth=0;
 for(unsigned guard=0;guard<1000000u;guard++){
  uint32_t at=g_cpu.PC&0xffffffu;int kind=umk3_exception46_kind(at);
  if(!(g_cpu.SR&SR_S))fail(at,-4);
  if(kind==5){
   uint32_t sp=g_cpu.A[7];if(sp&1u)fail(at,-5);
   for(unsigned j=0;j<6;j++)if(((sp+j)&0xffffffu)<RAM_BASE)fail(at,-5);
   unsigned saved=(g_ram[sp&65535u]<<8)|g_ram[(sp+1u)&65535u];
   if(!(saved&SR_S))fail(at,-4); /* no unsupported user-stack return */
  }
  M68kiStatus st=m68k_interp_step();if(st!=M68KI_OK)fail(at,(int)st);
  if(umk3_terminal50_is_original(at)&&g_cpu.PC==0xbebeu)guard=0;
  if(kind==4)depth++;
  else if(kind==5){if(!depth)fail(at,-2);if(!--depth)return;}
 }
 fail(g_cpu.PC,-3);
}
