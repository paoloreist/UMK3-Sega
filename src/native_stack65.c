/* Two proven nested JSR frames discarded by triple MOVEM.D0 sequences.
 * Account one host frame AFTER each corresponding guest pop, preserving
 * instruction/IRQ boundaries. The third pop is saved A2 data, not a call.
 * Source/opcode/WRAM/return guards are deliberately bounded, not global.
 */
#include "genesis_runtime.h"
#include <string.h>
uint64_t umk3_stack65_unwinds;
int umk3_stack65_discarded_frame(unsigned pc,int depth){
 unsigned start,target,first;
 if(pc==0x156a0u||pc==0x156a4u){start=0x156a0u;target=0x15696u;}
 else if(pc==0x15b0au||pc==0x15b0eu){start=0x15b0au;target=0x15b52u;}
 else return 0;
 first=pc==start;
 if(depth<(first?2:1)||g_cpu.A[6]!=0||g_cpu.D[6]!=target)return 0;
 uint32_t sp=g_cpu.A[7],bank=sp>>16,off=sp&65535u;
 if((bank!=0xffu&&bank!=0xffffu)||(sp&1u)||off>(first?65528u:65532u))return 0;
 if(memcmp(g_rom+start,"\x4c\xdf\x00\x01\x4c\xdf\x00\x01\x4c\xdf\x00\x01",12)||
    memcmp(g_rom+0x1af0e,"\x4e\xb6\x68\x00",4)||
    memcmp(g_rom+0x1eda0,"\x4e\xb6\x68\x00",4))return 0;
 return first?(m68k_read32(sp)==0x1af12u&&m68k_read32(sp+4u)==0x1eda4u):m68k_read32(sp)==0x1eda4u;
}
