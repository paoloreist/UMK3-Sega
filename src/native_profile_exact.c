/* Opt-in diagnostic counters. No guest writes, timing charges or I/O reads. */
#include "genesis_runtime.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
static uint32_t *all_pc,*screen_pc;
static uint64_t outside_rom,odd_pc;
void umk3_profile_exact_hit(uint32_t pc){
 if(pc>=0x400000u){outside_rom++;return;}
 if(pc&1u){odd_pc++;return;}
 if(!all_pc){
  all_pc=calloc(0x200000u,sizeof(*all_pc));screen_pc=calloc(0x200000u,sizeof(*screen_pc));
  if(!all_pc||!screen_pc)abort();
 }
 unsigned slot=pc>>1;
 if(all_pc[slot]==UINT32_MAX)abort();all_pc[slot]++;
 if(g_ram[0x14c]==0 && g_ram[0x14d]==0x12){
  if(screen_pc[slot]==UINT32_MAX)abort();screen_pc[slot]++;
 }
}
void umk3_profile_exact_summary(void){
 if(!all_pc)return;
 FILE *f=fopen("interpreter_exact.csv","wb");if(!f)abort();
 fputs("pc,instructions,screen_0012_instructions\n",f);
 uint64_t total=0,fight=0;unsigned sites=0;
 for(unsigned i=0;i<0x200000u;i++)if(all_pc[i]){
  fprintf(f,"%06X,%u,%u\n",i<<1,all_pc[i],screen_pc[i]);
  total+=all_pc[i];fight+=screen_pc[i];sites++;
 }
 if(fclose(f))abort();
 fprintf(stderr,"PORT_EXACT_PROFILE sites=%u ROM=%" PRIu64 " screen_0012=%" PRIu64 " outside=%" PRIu64 " odd=%" PRIu64 "\n",sites,total,fight,outside_rom,odd_pc);
 free(all_pc);free(screen_pc);all_pc=screen_pc=NULL;
}
