#pragma once
#include "z80.h"
#include <stdint.h>
typedef struct{uint16_t pc;uint8_t opcode,length,cycles;int16_t opcode2,opcode4;}Umk3Z80Site;
extern const Umk3Z80Site umk3_z80_sites[];
extern const unsigned umk3_z80_site_count;
int umk3_z80_native_body(z80*,void*codeRAM);
void umk3_z80_machine_step(z80*,const uint8_t*codeRAM);

typedef struct{
 uint64_t steps,native_bodies,body_fallbacks,halt_services,tail_checks,tail_fallbacks,ei_delays,nmi,im0_rst,im0_nop,im1,im2,invalid_modes;
}Umk3Z80BoundaryStats;
int umk3_z80_step_native(z80*,const uint8_t*codeRAM);
void umk3_z80_native_interrupt_tail(z80*);
Umk3Z80BoundaryStats umk3_z80_boundary_stats(void);
