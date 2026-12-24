/* Opt-in QA only. Use the existing bus observer; no alternate I/O model. */
#include "genesis_runtime.h"
#include "genesis_machine.h"
#include "m68k_interp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void (*g_mem_write_trace_fn)(uint32_t,uint8_t,uint32_t);
extern uint64_t umk3_render_instructions;
extern void (*g_umk3_io_read_trace)(uint32_t,unsigned,uint32_t,uint32_t);
static uint32_t irq40_busy_left;
static uint32_t reads[4096][4],read_count;
static void record_read(uint32_t address,unsigned size,uint32_t value,uint32_t cycle){if(read_count>=4096)exit(29);uint32_t *p=reads[read_count++];p[0]=address;p[1]=size;p[2]=value;p[3]=cycle;if(getenv("UMK3_QA_IRQ40")&&address==0xc00004u&&irq40_busy_left){if(!--irq40_busy_left)g_machine.vdp.dma_active=0;}}
static uint32_t events[262144][3], event_count;
static void record_write(uint32_t address,uint8_t value,uint32_t cycle){
 if(event_count>=262144)exit(29);
 events[event_count][0]=address;events[event_count][1]=value;
 events[event_count++][2]=cycle;
}
extern uint64_t umk3_ram_instructions,umk3_exception_instructions,umk3_trap_entries,umk3_real_rte_returns,umk3_wrapper_rte_returns;
extern int umk3_native_ram_step(uint32_t),umk3_native_exception46_step(uint32_t);
extern void umk3_ram46_summary(void);
extern uint64_t umk3_generated_trap47_calls;
extern uint64_t umk3_panic48_instructions;
extern int umk3_native_combat52_step(uint32_t);
extern uint64_t umk3_combat52_instructions;
extern uint64_t umk3_noob55_instructions;
extern uint64_t umk3_cfg56_instructions;
extern uint64_t umk3_skill57_instructions;
extern uint64_t umk3_action58_instructions;
extern uint64_t umk3_task59_instructions;
extern uint64_t umk3_return60_instructions;
extern uint64_t umk3_sleep61_instructions;
extern uint64_t umk3_literal62_instructions;
extern uint64_t umk3_callback63_instructions;
extern uint64_t umk3_late65_instructions;
extern uint64_t umk3_actions66_instructions;
extern uint64_t umk3_actions67_instructions;
extern uint64_t umk3_actions68_instructions;
extern uint64_t umk3_actions69_instructions;
extern uint64_t umk3_actions70_instructions;
extern uint64_t umk3_actions71_instructions;
extern uint64_t umk3_actions72_instructions;
extern uint64_t umk3_actions73_instructions;
extern uint64_t umk3_actions74_instructions;
extern uint64_t umk3_actions75_instructions;
extern uint64_t umk3_actions76_instructions;
extern uint64_t umk3_actions77_instructions;
extern uint64_t umk3_actions78_instructions;
extern uint64_t umk3_actions79_instructions;
extern uint64_t umk3_actions80_instructions;
extern uint64_t umk3_actions81_instructions;
extern uint64_t umk3_actions82_instructions;
extern uint64_t umk3_actions87_instructions;
extern uint64_t umk3_actions88_instructions;
extern uint64_t umk3_actions89_instructions;
extern uint64_t umk3_actions90_instructions;
extern uint64_t umk3_actions91_instructions;
extern uint64_t umk3_actions92_instructions;
extern uint64_t umk3_actions93_instructions;
extern uint64_t umk3_actions94_instructions;
extern uint64_t umk3_actions95_instructions;
extern uint64_t umk3_actions96_instructions;
extern uint64_t umk3_stack64_unwinds;
extern uint64_t umk3_stack65_unwinds;
extern uint64_t umk3_cfg51_instructions;
extern uint64_t umk3_error49_instructions,umk3_game50_instructions;
extern void func_3FE000(void),func_3FE020(void),func_3FE040(void),func_3FE060(void),func_3FE080(void),func_3FE0A0(void),func_3FE0C0(void),func_3FE0E0(void),func_3FE100(void),func_3FE120(void),func_3FE140(void),func_3FE160(void),func_3FE180(void),func_3FE1A0(void),func_3FE1C0(void),func_3FE1E0(void);
static void (*const trap47_generated[16])(void)={func_3FE000,func_3FE020,func_3FE040,func_3FE060,func_3FE080,func_3FE0A0,func_3FE0C0,func_3FE0E0,func_3FE100,func_3FE120,func_3FE140,func_3FE160,func_3FE180,func_3FE1A0,func_3FE1C0,func_3FE1E0};
static uint32_t meta46(const unsigned char *ram,unsigned off){return ((uint32_t)ram[off]<<24)|((uint32_t)ram[off+1]<<16)|((uint32_t)ram[off+2]<<8)|ram[off+3];}
void umk3_vdp_fixture(void){
 FILE *in=fopen(getenv("UMK3_VDP_INPUT"),"rb"),*out=fopen("vdp_output.dat","wb");
 if(!in||!out)exit(29);
 if(getenv("UMK3_QA_TRAP47"))for(unsigned i=0;i<16;i++){
  unsigned at=0x3fe000+i*32;g_rom[at]=0x4e;g_rom[at+1]=0x40+i;g_rom[at+2]=0x4e;g_rom[at+3]=0x75;
 } /* fixture bytes in process only, exactly matching QA emitter inputs */
 if(getenv("UMK3_QA_BOOT_CLEAR")){g_rom[0xa0e]=0x4e;g_rom[0xa0f]=0x75;} /* process-local fixture return, no ROM file writes */
 if(getenv("UMK3_QA_TAIL_HANDLER")){g_rom[0x3ff100]=0x4e;g_rom[0x3ff101]=0x73;} /* fixture-only RTE boundary */
 if(getenv("UMK3_QA_CALLER_STUBS")){unsigned pcs[]={0x9d54,0x10fac,0x1bd38};for(unsigned i=0;i<3;i++){g_rom[pcs[i]]=0x4e;g_rom[pcs[i]+1]=0x75;}} /* QA buffer only, not file */
 if(getenv("UMK3_QA_INPUT_STUBS")){
  static const unsigned char pad[]={0x4a,0x41,0x66,0x08,0x20,0x39,0,0xff,0xb2,0,0x4e,0x75,0x20,0x39,0,0xff,0xb2,4,0x4e,0x75};
  static const unsigned char serial[]={0x4a,0xb9,0,0xff,0xb2,8,0x4e,0x75};
  memcpy(g_rom+0xea8c,pad,sizeof pad);memcpy(g_rom+0xedfa,serial,sizeof serial);
  unsigned pcs[]={0xf0fe,0xf3cc,0xf3e0};for(unsigned i=0;i<3;i++){g_rom[pcs[i]]=0x4e;g_rom[pcs[i]+1]=0x75;}
 } /* process-only external pad/serial contracts, no ROM file writes */
 if(getenv("UMK3_QA_WAIT_STOP")){g_rom[0x623ac]=0x4e;g_rom[0x623ad]=0x75;}
 if(getenv("UMK3_QA_IRQ40")){
  unsigned pcs[]={0x3d75d6,0xfd38,0xfed0,0xfdb8,0xff52,0x3d7614,0x3d7632,0xe4fe,0x3d7646,0x142fe,0xfcfa,0x11538,0x34358,0xfff8,0x118da,0x11e0e,0xe40a};
  for(unsigned i=0;i<sizeof(pcs)/sizeof(pcs[0]);i++){g_rom[pcs[i]]=0x4e;g_rom[pcs[i]+1]=0x75;}
  static const unsigned char stage[]={0x23,0xfc,0x11,0x22,0x33,0x44,0,0xff,0xc4,0xa0,0x23,0xfc,0x55,0x66,0x77,0x88,0,0xff,0xc4,0xb8,0x70,0,0x72,0,0x4e,0x75};
  static const unsigned char cb[]={0x23,0xfc,0x87,0x65,0x43,0x21,0,0xff,0xc4,0xa0,0x23,0xfc,0x10,0x20,0x30,0x40,0,0xff,0xc4,0xb8,0x4e,0x75};
  memcpy(g_rom+0x1393e,stage,sizeof stage);memcpy(g_rom+0x3ff100,cb,sizeof cb);
 }
 machine_init();
 if(getenv("UMK3_QA_CONTROLLER")||getenv("UMK3_QA_IRQ40")){extern void umk3_qa_isolate_controller_fixture(void);umk3_qa_isolate_controller_fixture();}
 if(getenv("UMK3_QA_TILE_VRAM"))for(unsigned i=0;i<65536;i++)g_machine.vdp.vram[i]=(uint8_t)(i*13u+(i>>8)*7u+0x23u);
 if(getenv("UMK3_QA_VIDEO_PATTERN"))memset(g_machine.vdp.vram,0x5a,sizeof(g_machine.vdp.vram));
 uint32_t size=(uint32_t)machine_rb_save(NULL,0);
 void *seed=malloc(size),*snapshot=malloc(size);
 if(!seed||!snapshot||machine_rb_save(seed,size)!=size)exit(29);
 if(fwrite(&size,4,1,out)!=1)exit(29);
 uint32_t w[18],result[22],count=0;
 uint8_t initial[65536];
 g_vblank_threshold=0xffffffffu;
 while(fread(w,sizeof w,1,in)==1){
  if(fread(initial,sizeof initial,1,in)!=1||!machine_rb_load(seed,size))exit(29);
  memcpy(g_ram,initial,sizeof initial);
  read_count=0;
  unsigned char fc10_original[6];memcpy(fc10_original,g_rom+0xfc10,6);
  if(getenv("UMK3_QA_IRQ40")){
   unsigned flags=initial[0xf000];irq40_busy_left=initial[0xf001];
   g_machine.vdp.vint_pending=!!(flags&1);g_machine.vdp.sprite_overflow=!!(flags&2);g_machine.vdp.sprite_collision=!!(flags&4);g_machine.vdp.in_vblank=!!(flags&8);g_machine.vdp.in_hblank=!!(flags&16);g_machine.vdp.dma_active=irq40_busy_left!=0;g_machine.vdp.control_pending=1;
   g_umk3_io_read_trace=record_read;
   if(w[0]==0xfc08){g_rom[0xfc10]=0x4e;g_rom[0xfc11]=0x75;}
  }
  if(getenv("UMK3_QA_SOUND"))memcpy(g_machine.bus.z80_ram,initial+0xd000,8192);
  if(getenv("UMK3_QA_CONTROLLER")){
   for(unsigned p=0;p<2;p++){g_machine.bus.pad[p]=((unsigned)initial[0xf000+2*p]<<8)|initial[0xf001+2*p];g_machine.bus.pad_type[p]=initial[0xf004+p];}
   g_umk3_io_read_trace=record_read;
  }
  memcpy(g_cpu.D,w+1,32);memcpy(g_cpu.A,w+9,32);
  g_cpu.SR=(uint16_t)w[17];g_cpu.PC=w[0];
  if(getenv("UMK3_QA_PANIC48"))umk3_panic48_instructions=0;
  if(getenv("UMK3_QA_COMBAT52"))umk3_combat52_instructions=0;
  if(getenv("UMK3_QA_NOOB55"))umk3_noob55_instructions=0;
  if(getenv("UMK3_QA_CFG56"))umk3_cfg56_instructions=0;
  if(getenv("UMK3_QA_SKILL57"))umk3_skill57_instructions=0;
  if(getenv("UMK3_QA_ACTION58"))umk3_action58_instructions=0;
  if(getenv("UMK3_QA_TASK59"))umk3_task59_instructions=0;
  if(getenv("UMK3_QA_RETURN60"))umk3_return60_instructions=0;
  if(getenv("UMK3_QA_SLEEP61"))umk3_sleep61_instructions=0;
  if(getenv("UMK3_QA_LITERAL62"))umk3_literal62_instructions=0;
  if(getenv("UMK3_QA_CALLBACK63"))umk3_callback63_instructions=0;
  if(getenv("UMK3_QA_LATE65"))umk3_late65_instructions=0;
  if(getenv("UMK3_QA_ACTION66"))umk3_actions66_instructions=0;
  if(getenv("UMK3_QA_ACTION67"))umk3_actions67_instructions=0;
  if(getenv("UMK3_QA_ACTION68"))umk3_actions68_instructions=0;
  if(getenv("UMK3_QA_ACTION69"))umk3_actions69_instructions=0;
  if(getenv("UMK3_QA_ACTION70"))umk3_actions70_instructions=0;
  if(getenv("UMK3_QA_ACTION71"))umk3_actions71_instructions=0;
  if(getenv("UMK3_QA_ACTION72"))umk3_actions72_instructions=0;
  if(getenv("UMK3_QA_ACTION73"))umk3_actions73_instructions=0;
  if(getenv("UMK3_QA_ACTION74"))umk3_actions74_instructions=0;
  if(getenv("UMK3_QA_ACTION75"))umk3_actions75_instructions=0;
  if(getenv("UMK3_QA_ACTION76"))umk3_actions76_instructions=0;
  if(getenv("UMK3_QA_ACTION77"))umk3_actions77_instructions=0;
  if(getenv("UMK3_QA_ACTION78"))umk3_actions78_instructions=0;
  if(getenv("UMK3_QA_ACTION79"))umk3_actions79_instructions=0;
  if(getenv("UMK3_QA_ACTION80"))umk3_actions80_instructions=0;
  if(getenv("UMK3_QA_ACTION81"))umk3_actions81_instructions=0;
  if(getenv("UMK3_QA_ACTION82"))umk3_actions82_instructions=0;
  if(getenv("UMK3_QA_ACTION87"))umk3_actions87_instructions=0;
  if(getenv("UMK3_QA_ACTION88"))umk3_actions88_instructions=0;
  if(getenv("UMK3_QA_ACTION89"))umk3_actions89_instructions=0;
  if(getenv("UMK3_QA_ACTION90"))umk3_actions90_instructions=0;
  if(getenv("UMK3_QA_ACTION91"))umk3_actions91_instructions=0;
  if(getenv("UMK3_QA_ACTION92"))umk3_actions92_instructions=0;
  if(getenv("UMK3_QA_ACTION93"))umk3_actions93_instructions=0;
  if(getenv("UMK3_QA_ACTION94"))umk3_actions94_instructions=0;
  if(getenv("UMK3_QA_ACTION95"))umk3_actions95_instructions=0;
  if(getenv("UMK3_QA_ACTION96"))umk3_actions96_instructions=0;
  if(getenv("UMK3_QA_CFG51"))umk3_cfg51_instructions=0;
  if(getenv("UMK3_QA_GAME50"))umk3_game50_instructions=0;
  if(getenv("UMK3_QA_ERROR49")){umk3_error49_instructions=0;g_umk3_io_read_trace=record_read;}
  unsigned char vectors46[64];memcpy(vectors46,g_rom+128,64);
  if(getenv("UMK3_QA_RAM46_META")){
   g_cpu.USP=meta46(initial,0xf02c);g_rte_pending=0;
   umk3_ram_instructions=umk3_exception_instructions=umk3_trap_entries=umk3_real_rte_returns=umk3_wrapper_rte_returns=0;
   uint32_t vector=meta46(initial,0xf020),nested=meta46(initial,0xf030);
   if(vector)for(unsigned j=0;j<16;j++){uint32_t value=getenv("UMK3_QA_RAM46_UNIQUE_VECTORS")?meta46(initial,0xf040+j*4):j==1&&nested?nested:vector;for(unsigned k=0;k<4;k++)g_rom[128+j*4+k]=(unsigned char)(value>>(24-8*k));}
  }

  /* STACK64 fixture only: isolate capsule exits in the in-memory ROM buffer.
   * Identity check and on-disk exact base remain unchanged. No gameflow claim. */
  unsigned char stack64_saved[10];static const unsigned stack64_pcs[]={0x1eda8,0x1e956,0x187dc,0x1e9dc,0x1ea66};unsigned stack64_total=getenv("UMK3_QA_STACK65")?5u:3u;
  if(getenv("UMK3_QA_STACK64"))for(unsigned j=0;j<stack64_total;j++){
   memcpy(stack64_saved+j*2,g_rom+stack64_pcs[j],2);
   g_rom[stack64_pcs[j]]=0x4e;g_rom[stack64_pcs[j]+1]=getenv("UMK3_QA_STACK64_RTE")?0x73:0x75;
  }
  g_cycle_accumulator=0;g_audio_cycle_counter=0;event_count=0;
  uint64_t begin=g_native_insn_count,nbegin=umk3_render_instructions;
  g_mem_write_trace_fn=record_write;
  uint64_t stack64_before=umk3_stack64_unwinds,stack65_before=umk3_stack65_unwinds;
  uint32_t ret=0;M68kiStatus status;
  if(getenv("UMK3_QA_TRAP47")&&!getenv("UMK3_NATIVE_OFF")){
   unsigned index=(w[0]-0x3fe000u)/32u;if(index>=16)exit(29);
   umk3_generated_trap47_calls=0;trap47_generated[index]();
   ret=m68k_read32(g_cpu.A[7])&0xffffffu;status=M68KI_OK;
  }
  else if(getenv("UMK3_QA_RAM46_TRY")){ret=umk3_native_exception46_step(w[0])||umk3_native_ram_step(w[0]);status=M68KI_OK;}
  else if(getenv("UMK3_QA_RAM46_IRQ"))status=m68k_interp_run_handler(w[0]);
  else if(getenv("UMK3_QA_RAM46_CAPSULE"))status=m68k_interp_run_ram_handler(w[0],&ret);
  else if(getenv("UMK3_QA_DECOMP42")){
   unsigned guard=0;status=M68KI_OK;
   while(g_cpu.PC!=0xd35c){
    uint32_t previous=g_cpu.PC;status=m68k_interp_step();if(status!=M68KI_OK)break;
    switch(previous){case 0xc93e:case 0xc94c:case 0xc960:case 0xc96c:case 0xc9b8:case 0xc9c2:case 0xc9d8:case 0xc9ea:case 0xc9fe:case 0xca46:case 0xca50:case 0xca5e:case 0xcabe:case 0xcaca:case 0xcada:case 0xcaee:case 0xcb0c:case 0xcb12:goto decomp42_done;default:break;}
    if(++guard>=64)exit(29);
   }
   decomp42_done:;
  }
  else if(getenv("UMK3_QA_TABLE42")){
   uint32_t stop=((uint32_t)initial[0xf010]<<24)|((uint32_t)initial[0xf011]<<16)|((uint32_t)initial[0xf012]<<8)|initial[0xf013];
   unsigned guard=0;status=M68KI_OK;
   if(getenv("UMK3_QA_RAM46_PATCH")){
    status=m68k_interp_step();if(status!=M68KI_OK)exit(29);
    m68k_write16(meta46(initial,0xf024),(uint16_t)meta46(initial,0xf028));
   }
   while(g_cpu.PC!=stop){status=m68k_interp_step();if(status!=M68KI_OK)break;if(++guard>=(getenv("UMK3_QA_ERROR49")?500000u:getenv("UMK3_QA_DISPATCH43")?4096u:64u))exit(29);}
  }
  else if(getenv("UMK3_QA_COMBAT52_DECLINE")){if(umk3_native_combat52_step(g_cpu.PC))exit(29);status=M68KI_OK;}
  else if(getenv("UMK3_QA_SINGLE_STEP"))status=m68k_interp_step();
  else if(getenv("UMK3_QA_IRQ40")&&(w[0]==0xfbfe||w[0]==0xfbae||w[0]==0xab2))status=m68k_interp_run_handler(w[0]);
  else if(getenv("UMK3_QA_TAIL_HANDLER")&&w[0]==0xab2)status=m68k_interp_run_handler(w[0]);
  else status=m68k_interp_run_framed(w[0],&ret);
  if(getenv("UMK3_QA_STACK64"))fprintf(stderr,"STACK64_CASE %u unwinds=%llu\n",count,(unsigned long long)(umk3_stack64_unwinds-stack64_before));
  if(getenv("UMK3_QA_STACK65"))fprintf(stderr,"STACK65_CASE %u unwinds=%llu\n",count,(unsigned long long)(umk3_stack65_unwinds-stack65_before));
  g_mem_write_trace_fn=NULL;g_umk3_io_read_trace=NULL;
  memcpy(result,g_cpu.D,32);memcpy(result+8,g_cpu.A,32);
  result[16]=g_cpu.SR;result[17]=g_cpu.PC;result[18]=g_audio_cycle_counter;
  result[19]=(uint32_t)(g_native_insn_count-begin);
  result[20]=(uint32_t)(umk3_render_instructions-nbegin);result[21]=status;
  if((status!=M68KI_OK&&!getenv("UMK3_QA_ALLOW_HALT"))||machine_rb_save(snapshot,size)!=size)exit(29);
  uint32_t changes=0;for(unsigned i=0;i<65536;i++)if(g_ram[i]!=initial[i])changes++;
  if(fwrite(result,sizeof result,1,out)!=1||fwrite(&ret,4,1,out)!=1||
     fwrite(&changes,4,1,out)!=1)exit(29);
  for(unsigned i=0;i<65536;i++)if(g_ram[i]!=initial[i]){
   uint32_t pair[]={i,g_ram[i]};if(fwrite(pair,sizeof pair,1,out)!=1)exit(29);
  }
  if(fwrite(&event_count,4,1,out)!=1||fwrite(events,12,event_count,out)!=event_count||
     fwrite(snapshot,size,1,out)!=1)exit(29);
  if(getenv("UMK3_QA_CONTROLLER")&&(fwrite(&read_count,4,1,out)!=1||fwrite(reads,16,read_count,out)!=read_count))exit(29);
  if(getenv("UMK3_QA_IRQ40")){
   uint32_t state[]={g_machine.vdp.dma_active,g_machine.vdp.vint_pending,g_machine.vdp.in_hblank,g_machine.vdp.control_pending};
   if(fwrite(&read_count,4,1,out)!=1||fwrite(reads,16,read_count,out)!=read_count||fwrite(state,sizeof state,1,out)!=1)exit(29);
   memcpy(g_rom+0xfc10,fc10_original,6);
  }
  if(getenv("UMK3_QA_RAM46_META")){
   uint32_t extra[]={g_cpu.USP,(uint32_t)g_rte_pending,(uint32_t)umk3_ram_instructions,(uint32_t)umk3_exception_instructions,(uint32_t)umk3_trap_entries,(uint32_t)umk3_real_rte_returns,(uint32_t)umk3_wrapper_rte_returns};
   if(fwrite(extra,sizeof extra,1,out)!=1)exit(29);memcpy(g_rom+128,vectors46,64);
  }
  if(getenv("UMK3_QA_TRAP47")){uint32_t calls=getenv("UMK3_NATIVE_OFF")?0:(uint32_t)umk3_generated_trap47_calls;if(fwrite(&calls,4,1,out)!=1)exit(29);}
  if(getenv("UMK3_QA_PANIC48")){uint32_t instructions=(uint32_t)umk3_panic48_instructions;if(fwrite(&instructions,4,1,out)!=1)exit(29);}
  if(getenv("UMK3_QA_ERROR49")){
   uint32_t instructions=(uint32_t)(umk3_error49_instructions+(getenv("UMK3_QA_GAME50")?umk3_game50_instructions:0)+(getenv("UMK3_QA_CFG51")?umk3_cfg51_instructions:0)+(getenv("UMK3_QA_COMBAT52")?umk3_combat52_instructions:0)+(getenv("UMK3_QA_NOOB55")?umk3_noob55_instructions:0)+(getenv("UMK3_QA_CFG56")?umk3_cfg56_instructions:0)+(getenv("UMK3_QA_SKILL57")?umk3_skill57_instructions:0)+(getenv("UMK3_QA_ACTION58")?umk3_action58_instructions:0)+(getenv("UMK3_QA_TASK59")?umk3_task59_instructions:0)+(getenv("UMK3_QA_RETURN60")?umk3_return60_instructions:0)+(getenv("UMK3_QA_SLEEP61")?umk3_sleep61_instructions:0)+(getenv("UMK3_QA_LITERAL62")?umk3_literal62_instructions:0)+(getenv("UMK3_QA_CALLBACK63")?umk3_callback63_instructions:0)+(getenv("UMK3_QA_LATE65")?umk3_late65_instructions:0)+(getenv("UMK3_QA_ACTION66")?umk3_actions66_instructions:0)+(getenv("UMK3_QA_ACTION67")?umk3_actions67_instructions:0)+(getenv("UMK3_QA_ACTION68")?umk3_actions68_instructions:0)+(getenv("UMK3_QA_ACTION69")?umk3_actions69_instructions:0)+(getenv("UMK3_QA_ACTION70")?umk3_actions70_instructions:0)+(getenv("UMK3_QA_ACTION71")?umk3_actions71_instructions:0)+(getenv("UMK3_QA_ACTION72")?umk3_actions72_instructions:0)+(getenv("UMK3_QA_ACTION73")?umk3_actions73_instructions:0)+(getenv("UMK3_QA_ACTION74")?umk3_actions74_instructions:0)+(getenv("UMK3_QA_ACTION75")?umk3_actions75_instructions:0)+(getenv("UMK3_QA_ACTION76")?umk3_actions76_instructions:0)+(getenv("UMK3_QA_ACTION77")?umk3_actions77_instructions:0)+(getenv("UMK3_QA_ACTION78")?umk3_actions78_instructions:0)+(getenv("UMK3_QA_ACTION79")?umk3_actions79_instructions:0)+(getenv("UMK3_QA_ACTION80")?umk3_actions80_instructions:0)+(getenv("UMK3_QA_ACTION81")?umk3_actions81_instructions:0)+(getenv("UMK3_QA_ACTION82")?umk3_actions82_instructions:0)+(getenv("UMK3_QA_ACTION87")?umk3_actions87_instructions:0)+(getenv("UMK3_QA_ACTION88")?umk3_actions88_instructions:0)+(getenv("UMK3_QA_ACTION89")?umk3_actions89_instructions:0)+(getenv("UMK3_QA_ACTION90")?umk3_actions90_instructions:0)+(getenv("UMK3_QA_ACTION91")?umk3_actions91_instructions:0)+(getenv("UMK3_QA_ACTION92")?umk3_actions92_instructions:0)+(getenv("UMK3_QA_ACTION93")?umk3_actions93_instructions:0)+(getenv("UMK3_QA_ACTION94")?umk3_actions94_instructions:0)+(getenv("UMK3_QA_ACTION95")?umk3_actions95_instructions:0)+(getenv("UMK3_QA_ACTION96")?umk3_actions96_instructions:0));
   if(fwrite(&instructions,4,1,out)!=1||fwrite(&read_count,4,1,out)!=1||fwrite(reads,16,read_count,out)!=read_count||fwrite(g_machine.vdp.vram,65536,1,out)!=1||fwrite(g_machine.vdp.cram,sizeof(g_machine.vdp.cram),1,out)!=1||fwrite(g_machine.vdp.vsram,sizeof(g_machine.vdp.vsram),1,out)!=1||fwrite(g_machine.vdp.reg,sizeof(g_machine.vdp.reg),1,out)!=1)exit(29);
   if(getenv("UMK3_QA_ERROR49_FRAME")){
    unsigned char frame[224][512];memset(frame,0,sizeof frame);uint32_t shape[2]={0,224};
    for(unsigned y=0;y<224;y++){int width=gvdp_render_scanline(&g_machine.vdp,y,frame[y]);if(width<=0||width>512)exit(29);shape[0]=(uint32_t)width;}
    if(fwrite(shape,sizeof shape,1,out)!=1||fwrite(frame,sizeof frame,1,out)!=1)exit(29);
   }
  }
  if(getenv("UMK3_QA_STACK64"))for(unsigned j=0;j<stack64_total;j++)memcpy(g_rom+stack64_pcs[j],stack64_saved+j*2,2);
  count++;
 }
 if(ferror(in)||fclose(out))exit(29);fclose(in);free(seed);free(snapshot);
 if(getenv("UMK3_RAM_PROFILE"))umk3_ram46_summary();
 fprintf(stderr,"VDP_QUEUE_FIXTURE PASS cases=%u\n",count);exit(0);
}
