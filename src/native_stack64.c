/* Host capsule bookkeeping for one proven nonlocal guest return discard.
 * Not a 68000 instruction translation, mechanic or timing change.
 * Applies equally to native and strict decoded execution. See STACK64_DESIGN.
 */
#include "genesis_runtime.h"
#include <string.h>
uint64_t umk3_stack64_unwinds;
int umk3_stack64_discarded_frame(unsigned pc,int depth){
 if(pc!=0x15b88u||depth<=0||g_cpu.A[6]!=0||g_cpu.D[6]!=0x15b7cu)return 0;
 uint32_t sp=g_cpu.A[7],bank=sp>>16,off=sp&65535u;
 if((bank!=0xffu&&bank!=0xffffu)||(sp&1u)||off>65532u)return 0;
 if(memcmp(g_rom+0x15b88,"\x4c\xdf\x00\x01\x4c\xdf\x00\x01",8)||
    memcmp(g_rom+0x1eda0,"\x4e\xb6\x68\x00",4))return 0;
 return m68k_read32(sp)==0x1eda4u;
}
