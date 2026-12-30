/* Optional host-only diagnostic. Bounded RAM ring; no file I/O during play. */
#include "cadence54.h"
#include "genesis_runtime.h"
#include <stdlib.h>
#include <stdio.h>
#define CAP54 18000
typedef struct {uint32_t frame,sim,interval,submit,drain,pc,p1pc,p2pc,divisor;uint16_t mode,tick,p1action,p2action,p1x,p2x,p1y,p2y,hp1,hp2;uint8_t mailbox;} Row54;
static Row54 rows[CAP54];static uint32_t used,submit,drain,lastsubmit,lastdrain;
int umk3_cadence54_enabled;
unsigned umk3_cadence55_main_divisor=1;
static uint16_t check_words[CAP54][43];
static void dump54(void){
 if(getenv("LNG_TEST_HIDDEN")){
  FILE *w=fopen("verificacion.bin","wb");
  if(w){fwrite(check_words,sizeof(check_words[0]),used,w);fclose(w);}
 }
 const char *path=getenv("UMK3_CADENCE54_FILE");if(!path||!*path)path="cadence54.csv";
 FILE *f=fopen(path,"wb");if(!f)return;
 fputs("host_frame,simulation_us,present_interval_us,submit_mailbox_instructions,clear_mailbox_instructions,PC,stage_or_screen014C,A018,tick9F70,p1PC,p2PC,p1action,p2action,p1x,p2x,p1y,p2y,hp1,hp2,main_cpu_divisor\n",f);
 for(unsigned i=0;i<used;i++){Row54*r=&rows[i];fprintf(f,"%u,%u,%u,%u,%u,%06X,%u,%u,%u,%06X,%06X,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",r->frame,r->sim,r->interval,r->submit,r->drain,r->pc,r->mode,r->mailbox,r->tick,r->p1pc,r->p2pc,r->p1action,r->p2action,r->p1x,r->p2x,r->p1y,r->p2y,r->hp1,r->hp2,r->divisor);}
 fclose(f);
}
void umk3_cadence54_init(void){static int initialized;if(initialized)return;initialized=1;umk3_cadence54_enabled=getenv("UMK3_CADENCE54")!=NULL;if(umk3_cadence54_enabled)atexit(dump54);}
void umk3_cadence54_pc(uint32_t pc){
 /* Exact original instructions setting A018=1, and clearing it at FF4A.
  * Counts are mailbox operations, NOT certified game/animation FPS. */
 switch(pc){case 0xfae2:case 0x5fa38:case 0x619ec:case 0x63856:case 0x6512e:submit++;break;case 0xff4a:drain++;break;default:break;}
}
/* Selected writes are all native and never branch to themselves. The IRQ
 * capsule emits an entry trace too: count only the native post-retirement
 * trace (PC already advanced), not both visits. Reference/native-off traces
 * are outside this diagnostic contract. */
void umk3_cadence55_observe(uint32_t pc){
 if(umk3_cadence54_enabled && g_cpu.PC!=pc)umk3_cadence54_pc(pc);
}
void umk3_cadence54_frame(uint32_t frame,uint32_t simulation_us,uint32_t interval_us){
 if(!umk3_cadence54_enabled)return;
 if(used<CAP54){Row54*r=&rows[used++];r->frame=frame;r->sim=simulation_us;r->interval=interval_us;r->submit=submit-lastsubmit;r->drain=drain-lastdrain;r->pc=g_cpu.PC;r->divisor=umk3_cadence55_main_divisor;r->mode=((unsigned)g_ram[0x14c]<<8)|g_ram[0x14d];r->mailbox=g_ram[0xa018];
  /* Read WRAM bytes directly: avoid MMIO/bus-observer side effects. */
  #define W54(at) (((uint16_t)g_ram[((at)&65535)]<<8)|g_ram[(((at)+1)&65535)])
  #define L54(at) (((uint32_t)W54(at)<<16)|W54((at)+2))
  uint32_t p1=L54(0xf220),p2=L54(0xf392),o1=L54(0xf218),o2=L54(0xf38a);
  r->tick=W54(0x9f70);r->p1pc=L54(p1+0x1c);r->p2pc=L54(p2+0x1c);r->p1action=W54(p1+0x3e);r->p2action=W54(p2+0x3e);
  r->p1x=W54(o1+0x10);r->p2x=W54(o2+0x10);r->p1y=W54(o1+0x14);r->p2y=W54(o2+0x14);r->hp1=W54(0xf228);r->hp2=W54(0xf39a);
  /* Same sample as the cadence record, direct WRAM only. */
  static const uint16_t offsets[43]={0x14c,0x14e,0x9f70,0x9f8a,0xa018,0x132,0x146,0xf228,0xf39a,0xc512,0xc55e,0xc4e4,0xc530,0xc4e8,0xc534,0xc50c,0xc558,0x126,0x128,0xc4e6,0xc532,0xc4ea,0xc536,0xc502,0xc54e,0xc504,0xc550,0xa142,0xa1fc,0xa01c,0xa052,0xa144,0xa1fe,0xf21a,0xf38c,0xf222,0xf394,0xc514,0xc560,0xc50a,0xc556,0xc50e,0xc55a};
  for(unsigned j=0;j<43;j++)check_words[used-1][j]=W54(offsets[j]);
  #undef W54
  #undef L54
 }
 lastsubmit=submit;lastdrain=drain;
}
