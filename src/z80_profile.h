#pragma once
#include <stdint.h>
void umk3_z80_profile_begin(uint16_t pc,int halted);
void umk3_z80_profile_write(unsigned off,uint8_t old,uint8_t value,unsigned source);
void umk3_z80_profile_restore(void);
void umk3_machine_frame_observe(void);
