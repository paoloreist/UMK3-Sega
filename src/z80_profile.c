/* Opt-in observation only: direct RAM/ROM peeks, no MMIO reads. */
#include "genesis_runtime.h"
#include "genesis_machine.h"
#include "z80_profile.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int initialized,enabled;
static uint64_t total,halted_steps,unknown_windows,restores,overflow;
static uint64_t steps[65536],writes[8192][2],changed_after_window[8192];
static unsigned variants[65536];
static uint8_t seen[65536],first[65536][8],covered[8192],last_value[8192];
typedef struct{uint64_t count;uint16_t pc;uint8_t used,bytes[8];}Window;
static Window windows[65536];
static void dump(void){
 FILE*f=fopen("z80_pc.csv","wb");if(!f)return;
 fprintf(f,"pc,steps,window8_first,variants8\n");
 unsigned pcs=0,vc=0,covered_n=0,modified_n=0;
 for(unsigned p=0;p<65536;p++)if(steps[p]){pcs++;fprintf(f,"%04X,%llu,",p,(unsigned long long)steps[p]);for(unsigned i=0;i<8;i++)fprintf(f,"%02X",first[p][i]);fprintf(f,",%u\n",variants[p]);}fclose(f);
 f=fopen("z80_windows.csv","wb");if(!f)return;fprintf(f,"pc,window8,steps\n");for(unsigned k=0;k<65536;k++)if(windows[k].used){Window*w=&windows[k];vc++;fprintf(f,"%04X,",w->pc);for(unsigned i=0;i<8;i++)fprintf(f,"%02X",w->bytes[i]);fprintf(f,",%llu\n",(unsigned long long)w->count);}fclose(f);
 f=fopen("z80_writes.csv","wb");if(!f)return;fprintf(f,"physical_ram,write68k,writeZ80,ever_in_observed_window,changed_after_window,last\n");for(unsigned p=0;p<8192;p++){covered_n+=covered[p]!=0;modified_n+=changed_after_window[p]!=0;if(writes[p][0]||writes[p][1]||covered[p])fprintf(f,"%04X,%llu,%llu,%u,%llu,%02X\n",p,(unsigned long long)writes[p][0],(unsigned long long)writes[p][1],covered[p],(unsigned long long)changed_after_window[p],last_value[p]);}fclose(f);
 f=fopen("Z80_PROFILE.json","wb");if(!f)return;fprintf(f,"{\"total_step_boundaries\":%llu,\"halted_boundaries\":%llu,\"distinct_fetch_PCs\":%u,\"window_variants\":%u,\"unknown_window_boundaries\":%llu,\"window_table_overflow\":%llu,\"physical_RAM_in_8byte_windows\":%u,\"RAM_bytes_changed_after_window_seen\":%u,\"machine_restore_events\":%llu,\"scope\":\"8-byte windows are conservative, not decoded instructions; write observations exclude bulk state restores. Counters outside guest state. No extra MMIO reads.\"}\n",(unsigned long long)total,(unsigned long long)halted_steps,pcs,vc,(unsigned long long)unknown_windows,(unsigned long long)overflow,covered_n,modified_n,(unsigned long long)restores);fclose(f);
}
static int active(void){if(!initialized){enabled=getenv("UMK3_Z80_PROFILE")!=NULL;initialized=1;if(enabled)atexit(dump);}return enabled;}
static int peek(uint16_t a,uint8_t*out){if(a<0x4000){*out=g_machine.bus.z80_ram[a&8191];return 1;}if(a>=0x8000){uint32_t addr=((uint32_t)g_machine.bus.z80_bank<<15)+(a-0x8000u);if(addr<0x400000u){*out=g_rom[addr];return 1;}}return 0;}
void umk3_z80_profile_begin(uint16_t pc,int halted){
 if(!active())return;total++;if(halted){halted_steps++;return;}steps[pc]++;
 uint8_t b[8];for(unsigned i=0;i<8;i++)if(!peek((uint16_t)(pc+i),&b[i])){unknown_windows++;return;}
 if(!seen[pc]){seen[pc]=1;memcpy(first[pc],b,8);}for(unsigned i=0;i<8;i++){uint16_t a=(uint16_t)(pc+i);if(a<0x4000)covered[a&8191]=1;}
 uint32_t h=pc;for(unsigned i=0;i<8;i++)h=(h^b[i])*16777619u;
 for(unsigned probe=0;probe<65536;probe++){Window*w=&windows[(h+probe)&65535];if(!w->used){w->used=1;w->pc=pc;memcpy(w->bytes,b,8);variants[pc]++;w->count=1;return;}if(w->pc==pc&&!memcmp(w->bytes,b,8)){w->count++;return;}}overflow++;
}
void umk3_z80_profile_write(unsigned off,uint8_t old,uint8_t value,unsigned source){if(!active())return;off&=8191;writes[off][source?1:0]++;if(covered[off]&&old!=value)changed_after_window[off]++;last_value[off]=value;}
void umk3_z80_profile_restore(void){if(active())restores++;}

static FILE*frame_csv,*frame_data;
static uint8_t*frame_snapshot;static size_t frame_size;static uint64_t frame_ordinal;
static void close_frames(void){if(frame_csv)fclose(frame_csv);if(frame_data)fclose(frame_data);free(frame_snapshot);}
void umk3_machine_frame_observe(void){static int init,enabled;if(!init){enabled=getenv("UMK3_MACHINE_DIGEST")!=NULL;init=1;if(enabled){frame_size=machine_rb_save(NULL,0);frame_snapshot=malloc(frame_size);frame_csv=fopen("machine_frames.csv","wb");frame_data=fopen("machine_checkpoints.dat","wb");if(!frame_snapshot||!frame_csv||!frame_data)exit(48);fprintf(frame_csv,"ordinal,FNV64,bytes\n");atexit(close_frames);}}if(!enabled)return;
 if(machine_rb_save(frame_snapshot,frame_size)!=frame_size)exit(48);
 uint64_t h=14695981039346656037ull;for(size_t i=0;i<frame_size;i++){h^=frame_snapshot[i];h*=1099511628211ull;}
 fprintf(frame_csv,"%llu,%016llX,%llu\n",(unsigned long long)frame_ordinal,(unsigned long long)h,(unsigned long long)frame_size);
 if(frame_ordinal%300==0){uint32_t n=(uint32_t)frame_size;if(fwrite(&frame_ordinal,8,1,frame_data)!=1||fwrite(&n,4,1,frame_data)!=1||fwrite(frame_snapshot,frame_size,1,frame_data)!=1)exit(48);}frame_ordinal++;
}
