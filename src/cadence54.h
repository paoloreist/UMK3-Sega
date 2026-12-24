#ifndef UMK3_CADENCE54_H
#define UMK3_CADENCE54_H
#include <stdint.h>
extern int umk3_cadence54_enabled;
extern unsigned umk3_cadence55_main_divisor;
void umk3_cadence54_init(void);
void umk3_cadence54_pc(uint32_t pc);
void umk3_cadence55_observe(uint32_t pc);
void umk3_cadence54_frame(uint32_t frame,uint32_t simulation_us,uint32_t interval_us);
#endif
