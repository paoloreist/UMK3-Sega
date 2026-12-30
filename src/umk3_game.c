#include "cadence54.h"
/* Stock USA integration prototype. Native dispatch has explicit interpreter
 * fallback enabled; this is NOT a fully native game or a validated port.
 * No Sonic RAM layout, game hooks or enhancements are inherited.
 */
#include "game_spec.h"
#include "game_layout.h"
#include "umk3_boot_decls.h"
#include "m68k_interp.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif
static int command_trace92_enabled;
extern void umk3_command_observe92(unsigned,unsigned);
#include "genesis_machine.h"
uint64_t umk3_interpreted_insns;

extern void umk3_report_miss93(const char *,unsigned);
void umk3_native_only_check(const char *cpu,unsigned pc){
#if !defined(UMK3_AOT_ONLY) && !defined(UMK3_DIAGNOSTIC93)
 if(!getenv("UMK3_NATIVE_ONLY"))return;
#endif
 umk3_report_miss93(cpu,pc);
#ifdef UMK3_DIAGNOSTIC93
 if(!getenv("UMK3_NATIVE_ONLY"))return;
#endif
#ifdef _WIN32
 if(!getenv("LNG_SCRIPT")&&!getenv("LNG_TEST_HIDDEN"))MessageBoxW(NULL,L"Falta una rutina nativa. Revisar diagnosticos97 junto al juego.",L"UMK3 - Nativo estricto",MB_OK|MB_ICONERROR);
#endif
 exit(86);
}
extern uint64_t umk3_irq_queue_masked_drops,umk3_irq_queue_ack_drops,umk3_irq_latch_masked_drops,umk3_irq_latch_ack_drops;
extern void umk3_ram46_summary(void);
extern void umk3_terminal50_summary(void);
extern uint64_t umk3_combat52_instructions;
extern void umk3_combat52_summary(void);
extern uint64_t umk3_noob55_instructions;
extern void umk3_noob55_summary(void);
extern uint64_t umk3_cfg56_instructions;
extern void umk3_cfg56_summary(void);
extern uint64_t umk3_skill57_instructions;
extern void umk3_skill57_summary(void);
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
extern void umk3_actions70_summary(void);
extern void umk3_actions71_summary(void);
extern void umk3_actions72_summary(void);
extern void umk3_actions73_summary(void);
extern void umk3_actions74_summary(void);
extern void umk3_actions75_summary(void);
extern void umk3_actions76_summary(void);
extern void umk3_actions77_summary(void);
extern void umk3_actions78_summary(void);
extern void umk3_actions79_summary(void);
extern void umk3_actions80_summary(void);
extern void umk3_actions81_summary(void);
extern void umk3_actions82_summary(void);
extern void umk3_actions87_summary(void);
extern void umk3_actions88_summary(void);
extern void umk3_actions89_summary(void);
extern void umk3_actions90_summary(void);
extern void umk3_actions91_summary(void);
extern void umk3_actions92_summary(void);
extern void umk3_actions93_summary(void);
extern void umk3_actions94_summary(void);
extern void umk3_actions95_summary(void);
extern void umk3_actions96_summary(void);
extern void umk3_actions69_summary(void);
extern void umk3_actions68_summary(void);
extern void umk3_actions67_summary(void);
extern void umk3_actions66_summary(void);
extern void umk3_late65_summary(void);
extern uint64_t umk3_stack64_unwinds;
extern uint64_t umk3_stack65_unwinds;
extern void umk3_literal62_summary(void);
extern void umk3_callback63_summary(void);
extern void umk3_sleep61_summary(void);
extern void umk3_return60_summary(void);
extern void umk3_task59_summary(void);
extern void umk3_action58_summary(void);
extern uint64_t umk3_cfg51_instructions;
extern void umk3_cfg51_summary(void);
extern uint64_t umk3_game50_instructions;
extern void umk3_game50_summary(void);
static void execution_summary(void){
 fprintf(stderr,"PORT_GAME50 instructions=%llu\n",(unsigned long long)umk3_game50_instructions);
 umk3_game50_summary();
 fprintf(stderr,"PORT_CFG51 instructions=%llu\n",(unsigned long long)umk3_cfg51_instructions);
 umk3_cfg51_summary();
 fprintf(stderr,"PORT_COMBAT52 instructions=%llu\n",(unsigned long long)umk3_combat52_instructions);
 umk3_combat52_summary();
 fprintf(stderr,"PORT_NOOB55 instructions=%llu\n",(unsigned long long)umk3_noob55_instructions);
 umk3_noob55_summary();
 fprintf(stderr,"PORT_CFG56 instructions=%llu\n",(unsigned long long)umk3_cfg56_instructions);
 umk3_cfg56_summary();
 fprintf(stderr,"PORT_SKILL57 instructions=%llu\n",(unsigned long long)umk3_skill57_instructions);
 umk3_skill57_summary();
 fprintf(stderr,"PORT_ACTION58 instructions=%llu\n",(unsigned long long)umk3_action58_instructions);
 umk3_action58_summary();
 fprintf(stderr,"PORT_TASK59 instructions=%llu\n",(unsigned long long)umk3_task59_instructions);
 umk3_task59_summary();
 fprintf(stderr,"PORT_RETURN60 instructions=%llu\n",(unsigned long long)umk3_return60_instructions);
 umk3_return60_summary();
 fprintf(stderr,"PORT_SLEEP61 instructions=%llu\n",(unsigned long long)umk3_sleep61_instructions);
 umk3_sleep61_summary();
 fprintf(stderr,"PORT_LITERAL62 instructions=%llu\n",(unsigned long long)umk3_literal62_instructions);
 umk3_literal62_summary();
 fprintf(stderr,"PORT_CALLBACK63 instructions=%llu\n",(unsigned long long)umk3_callback63_instructions);
 umk3_callback63_summary();
 fprintf(stderr,"PORT_LATE65 instructions=%llu\n",(unsigned long long)umk3_late65_instructions);
 umk3_late65_summary();
 fprintf(stderr,"PORT_ACTION66 instructions=%llu\n",(unsigned long long)umk3_actions66_instructions);
 umk3_actions66_summary();
 fprintf(stderr,"PORT_ACTION67 instructions=%llu\n",(unsigned long long)umk3_actions67_instructions);
 umk3_actions67_summary();
 fprintf(stderr,"PORT_ACTION68 instructions=%llu\n",(unsigned long long)umk3_actions68_instructions);
 umk3_actions68_summary();
 fprintf(stderr,"PORT_ACTION69 instructions=%llu\n",(unsigned long long)umk3_actions69_instructions);
 umk3_actions69_summary();
 fprintf(stderr,"PORT_ACTION70 instructions=%llu\n",(unsigned long long)umk3_actions70_instructions);
 umk3_actions70_summary();
 fprintf(stderr,"PORT_ACTION71 instructions=%llu\n",(unsigned long long)umk3_actions71_instructions);
 umk3_actions71_summary();
 fprintf(stderr,"PORT_ACTION72 instructions=%llu\n",(unsigned long long)umk3_actions72_instructions);
 umk3_actions72_summary();
 fprintf(stderr,"PORT_ACTION73 instructions=%llu\n",(unsigned long long)umk3_actions73_instructions);
 umk3_actions73_summary();
 fprintf(stderr,"PORT_ACTION74 instructions=%llu\n",(unsigned long long)umk3_actions74_instructions);
 umk3_actions74_summary();
 fprintf(stderr,"PORT_ACTION75 instructions=%llu\n",(unsigned long long)umk3_actions75_instructions);
 umk3_actions75_summary();
 fprintf(stderr,"PORT_ACTION76 instructions=%llu\n",(unsigned long long)umk3_actions76_instructions);
 umk3_actions76_summary();
 fprintf(stderr,"PORT_ACTION77 instructions=%llu\n",(unsigned long long)umk3_actions77_instructions);
 umk3_actions77_summary();
 fprintf(stderr,"PORT_ACTION78 instructions=%llu\n",(unsigned long long)umk3_actions78_instructions);
 umk3_actions78_summary();
 fprintf(stderr,"PORT_ACTION79 instructions=%llu\n",(unsigned long long)umk3_actions79_instructions);
 umk3_actions79_summary();
 fprintf(stderr,"PORT_ACTION80 instructions=%llu\n",(unsigned long long)umk3_actions80_instructions);
 umk3_actions80_summary();
 fprintf(stderr,"PORT_ACTION81 instructions=%llu\n",(unsigned long long)umk3_actions81_instructions);
 umk3_actions81_summary();
 fprintf(stderr,"PORT_ACTION82 instructions=%llu\n",(unsigned long long)umk3_actions82_instructions);
 umk3_actions82_summary();
 fprintf(stderr,"PORT_ACTION87 instructions=%llu\n",(unsigned long long)umk3_actions87_instructions);
 umk3_actions87_summary();
 fprintf(stderr,"PORT_ACTION88 instructions=%llu\n",(unsigned long long)umk3_actions88_instructions);
 umk3_actions88_summary();
 fprintf(stderr,"PORT_ACTION89 instructions=%llu\n",(unsigned long long)umk3_actions89_instructions);
 umk3_actions89_summary();
 fprintf(stderr,"PORT_ACTION90 instructions=%llu\n",(unsigned long long)umk3_actions90_instructions);
 umk3_actions90_summary();
 fprintf(stderr,"PORT_ACTION91 instructions=%llu\n",(unsigned long long)umk3_actions91_instructions);
 umk3_actions91_summary();
 fprintf(stderr,"PORT_ACTION92 instructions=%llu\n",(unsigned long long)umk3_actions92_instructions);
 umk3_actions92_summary();
 fprintf(stderr,"PORT_ACTION93 instructions=%llu\n",(unsigned long long)umk3_actions93_instructions);
 umk3_actions93_summary();
 fprintf(stderr,"PORT_ACTION94 instructions=%llu\n",(unsigned long long)umk3_actions94_instructions);
 umk3_actions94_summary();
 fprintf(stderr,"PORT_ACTION95 instructions=%llu\n",(unsigned long long)umk3_actions95_instructions);
 umk3_actions95_summary();
 fprintf(stderr,"PORT_ACTION96 instructions=%llu\n",(unsigned long long)umk3_actions96_instructions);
 umk3_actions96_summary();
 fprintf(stderr,"PORT_STACK65 unwinds=%llu\n",(unsigned long long)umk3_stack65_unwinds);
 fprintf(stderr,"PORT_STACK64 unwinds=%llu\n",(unsigned long long)umk3_stack64_unwinds);
 umk3_terminal50_summary();
 umk3_ram46_summary();
 extern void umk3_native_render_summary(void);umk3_native_render_summary();
 extern void umk3_native_wait_summary(void);umk3_native_wait_summary();
 extern void umk3_native_summary(void);umk3_native_summary();
 fprintf(stderr,"IRQ_LATCH_SUMMARY masked_retired=%llu acknowledged_retired=%llu\n",(unsigned long long)umk3_irq_latch_masked_drops,(unsigned long long)umk3_irq_latch_ack_drops);
 fprintf(stderr,"IRQ_QUEUE_SUMMARY masked_retired=%llu acknowledged_retired=%llu\n",(unsigned long long)umk3_irq_queue_masked_drops,(unsigned long long)umk3_irq_queue_ack_drops);
 fprintf(stderr,"PORT_EXECUTION total=%llu interpreted=%llu generated=%llu\n",(unsigned long long)g_native_insn_count,(unsigned long long)umk3_interpreted_insns,(unsigned long long)(g_native_insn_count-umk3_interpreted_insns));
}
extern void (*g_mem_write_trace_fn)(uint32_t,uint8_t,uint32_t);
static void watch_callback(uint32_t addr,uint8_t value,uint32_t cycle){
 if(addr>=0xff9f34 && addr<0xff9f38){
  FILE *f=fopen("callback_writes.log","a");if(f){fprintf(f,"PC=%06x addr=%06x value=%02x A6=%08x D7=%08x SP=%08x cycle=%u VDP1=%02x SR=%04x\n",g_cpu.PC,addr,value,g_cpu.A[6],g_cpu.D[7],g_cpu.A[7],cycle,g_machine.vdp.reg[1],g_cpu.SR);fclose(f);}
 }
}
static void register_summary(void){static int registered;if(!registered){atexit(execution_summary);g_mem_write_trace_fn=watch_callback;registered=1;}}
static unsigned main_divisor55(void){return umk3_cadence55_main_divisor==2?2:1;}
int umk3_fluidez55_enabled(void){return main_divisor55()==2;}
void umk3_fluidez55_toggle(void){umk3_cadence55_main_divisor=umk3_fluidez55_enabled()?1:2;}
#include "a4_trace83.inc"
static void metrics_settings(const char *unused){command_trace92_enabled=getenv("UMK3_COMMAND_TRACE92")!=NULL;a4_trace83_init();static int init55;if(!init55){const char*e=getenv("UMK3_FLUIDEZ55");umk3_cadence55_main_divisor=e&&*e&&*e!='0'?2:1;init55=1;}umk3_cadence54_init();(void)unused;extern int umk3_profile_enabled;umk3_profile_enabled=getenv("UMK3_PROFILE")!=NULL;register_summary();}
void umk3_trace_dump(void);
static void stack_wrap_test(void){
 static const uint32_t starts[]={0,0xfffffffcu,0xfffffff8u,0x1000000u,0xfffffcu,0xfff000u};
 for(unsigned i=0;i<sizeof(starts)/sizeof(starts[0]);i++){
  g_cpu.A[7]=starts[i];recomp_push_return(0x123456);
  uint32_t expected=starts[i]-4;
  if(g_cpu.A[7]!=expected||m68k_read32(expected)!=0x123456){
   fprintf(stderr,"STACK_WRAP FAIL start=%08x expected=%08x actual=%08x\n",starts[i],expected,g_cpu.A[7]);exit(21);
  }
 }
 fprintf(stderr,"STACK_WRAP PASS 6 cases, native runtime push preserves 32-bit A7 and 24-bit bus wrap\n");exit(0);
}
static void irq_return_test(void){
 static const unsigned char bodies[][16]={
  {0x4e,0x73},
  {0x48,0xe7,0xc0,0,0x20,0x3c,0x12,0x34,0x56,0x78,0x4c,0xdf,0,3,0x4e,0x73},
  {0x4e,0xb9,0,0x3f,0xf1,0,0x4e,0x73}
 };
 for(unsigned vector=0;vector<2;vector++)for(unsigned body=0;body<3;body++)for(unsigned wrap=0;wrap<2;wrap++){
  memcpy(g_rom+0x3ff000,bodies[body],16);memcpy(g_rom+0x3ff100,"\x4e\x71\x4e\x75",4);
  m68k_write32(vector?0xff01e2:0xff01e6,0x3ff000);
  g_cpu.A[7]=wrap?0:0xfffffa00;g_cpu.D[0]=0x87654321;g_cpu.D[1]=0x10203040;g_cpu.SR=0x271f;
  uint32_t start=g_cpu.A[7];M68kiStatus status=m68k_interp_run_handler(vector?0xab2:0xaaa);
  fprintf(stderr,"IRQ_FIXTURE vector=%u body=%u wrap=%u status=%d SP=%08x D0=%08x D1=%08x SR=%04x\n",vector,body,wrap,status,g_cpu.A[7],g_cpu.D[0],g_cpu.D[1],g_cpu.SR);
  if(status!=M68KI_OK||g_cpu.A[7]!=start||g_cpu.D[0]!=0x87654321||g_cpu.D[1]!=0x10203040||g_cpu.SR!=0x2710)exit(23);
 }
 fprintf(stderr,"IRQ_FIXTURE PASS 12 synthetic body cases through stock trampolines; no ROM file writes\n");exit(0);
}
static void decompressor_fixture(void){
 const char *path=getenv("UMK3_DECOMP_INPUT");FILE *f=fopen(path,"rb");if(!f)exit(24);
 uint32_t w[18];if(fread(w,sizeof(w),1,f)!=1||fread(g_ram,sizeof(g_ram),1,f)!=1)exit(24);fclose(f);
 memcpy(g_cpu.D,w,32);memcpy(g_cpu.A,w+8,32);g_cpu.SR=(uint16_t)(w[16]|0x700);
 m68k_write32(g_cpu.A[7],0x3ff800);
 M68kiStatus status=m68k_interp_run(w[17],0x3ff800);
 memcpy(w,g_cpu.D,32);memcpy(w+8,g_cpu.A,32);w[16]=g_cpu.SR;w[17]=g_cpu.PC;
 f=fopen("fixture_output.dat","wb");if(!f)exit(24);fwrite(w,sizeof(w),1,f);fwrite(g_ram,sizeof(g_ram),1,f);fclose(f);
 fprintf(stderr,"DECOMP_FIXTURE status=%d pc=%06x callback=%08x\n",status,g_cpu.PC,m68k_read32(0xff9f34));exit(status==M68KI_OK?0:24);
}
extern void umk3_irq_queue_regression(void);
/* Batch differential fixture, opt-in before boot; never patches the ROM file. */
static void native_leaf_fixture(void) {
 FILE *in=fopen(getenv("UMK3_LEAF_INPUT"),"rb");
 FILE *out=fopen("native_output.dat","wb");if(!in||!out)exit(27);
 extern uint64_t umk3_leaf_instructions;
 uint32_t w[19],r[22];unsigned count=0;
 g_vblank_threshold=0xffffffffu;
 while(fread(w,sizeof w,1,in)==1) {
  if(fread(g_ram,sizeof g_ram,1,in)!=1)exit(27);
  memcpy(g_cpu.D,w+2,32);memcpy(g_cpu.A,w+10,32);g_cpu.SR=(uint16_t)w[18];
  g_cycle_accumulator=0;g_audio_cycle_counter=0;
  uint64_t begin=g_native_insn_count,nbegin=umk3_leaf_instructions;
  M68kiStatus s;
  uint32_t end=w[0]==0xe794?0xe7a8:0xf4a0;
  if(w[1]==0)s=m68k_interp_run(w[0],end);
  else if(w[1]==3)s=m68k_interp_run(w[0],w[0]==0xe794?0xe79e:0xf490);
  else if(w[1]==1){uint32_t ret;s=m68k_interp_run_framed(w[0],&ret);if(ret!=0x3ff800)exit(27);}
  else {
   const unsigned char wrapper[]={0x4e,0xb9,(unsigned char)(w[0]>>24),(unsigned char)(w[0]>>16),(unsigned char)(w[0]>>8),(unsigned char)w[0],0x4e,0x73};
   memcpy(g_rom+0x3ff000,wrapper,sizeof wrapper);s=m68k_interp_run_handler(0x3ff000);
  }
  memcpy(r,g_cpu.D,32);memcpy(r+8,g_cpu.A,32);r[16]=g_cpu.SR;r[17]=g_cpu.PC;
  r[18]=g_audio_cycle_counter;r[19]=(uint32_t)(g_native_insn_count-begin);r[20]=(uint32_t)(umk3_leaf_instructions-nbegin);r[21]=s;
  if(fwrite(r,sizeof r,1,out)!=1||fwrite(g_ram,sizeof g_ram,1,out)!=1)exit(27);
  if(s!=M68KI_OK)exit(27);count++;
 }
 if(ferror(in)||fclose(out))exit(27);fclose(in);
 fprintf(stderr,"NATIVE_LEAF_FIXTURE PASS completed=%u\n",count);exit(0);
}
static void native_wait_fixture(void){
 FILE *in=fopen(getenv("UMK3_WAIT_INPUT"),"rb"),*out=fopen("native_output.dat","wb");
 if(!in||!out)exit(28);
 extern uint64_t umk3_wait_instructions;
 uint32_t w[19],r[22];unsigned count=0;
 g_vblank_threshold=0xffffffffu;
 while(fread(w,sizeof w,1,in)==1){
  if(fread(g_ram,sizeof g_ram,1,in)!=1)exit(28);
  memcpy(g_cpu.D,w+2,32);memcpy(g_cpu.A,w+10,32);g_cpu.SR=(uint16_t)w[18];g_cpu.PC=w[0];
  g_cycle_accumulator=0;g_audio_cycle_counter=0;
  uint64_t nbegin=umk3_wait_instructions,begin=g_native_insn_count;
  M68kiStatus status=m68k_interp_step();
  memcpy(r,g_cpu.D,32);memcpy(r+8,g_cpu.A,32);r[16]=g_cpu.SR;r[17]=g_cpu.PC;
  r[18]=g_audio_cycle_counter;r[19]=(uint32_t)(g_native_insn_count-begin);r[20]=(uint32_t)(umk3_wait_instructions-nbegin);r[21]=status;
  if(status!=M68KI_OK||fwrite(r,sizeof r,1,out)!=1||fwrite(g_ram,sizeof g_ram,1,out)!=1)exit(28);
  count++;
 }
 if(ferror(in)||fclose(out))exit(28);fclose(in);
 fprintf(stderr,"NATIVE_WAIT_FIXTURE PASS cases=%u\n",count);exit(0);
}
static void native_render_fixture(void){
 FILE *in=fopen(getenv("UMK3_RENDER_INPUT"),"rb"),*out=fopen("render_output.dat","wb");
 if(!in||!out)exit(29);
 extern uint64_t umk3_render_instructions;
 uint32_t w[19],r[22];unsigned count=0;uint8_t initial[65536],pattern[256];
 g_vblank_threshold=0xffffffffu;
 while(fread(w,sizeof w,1,in)==1){
  if(getenv("UMK3_RENDER_RESET_MACHINE"))machine_init();
  if(fread(pattern,sizeof pattern,1,in)!=1)exit(29);
  for(unsigned i=0;i<65536;i++)g_ram[i]=initial[i]=pattern[i&255];
  memcpy(g_cpu.D,w+2,32);memcpy(g_cpu.A,w+10,32);g_cpu.SR=(uint16_t)w[18];g_cpu.PC=w[0];
  if(w[1]&1){for(unsigned k=0;k<4;k++)g_ram[(g_cpu.A[7]+k)&65535]=(uint8_t)(0x3ff800u>>(24-8*k));}
  unsigned mode=w[1]>>4;uint8_t saved[2];memcpy(saved,g_rom+0x9dd0,2);
  if(mode>=2){g_rom[0x9dd0]=0x4e;g_rom[0x9dd1]=0x75;}
  if(mode==3){const uint8_t program[]={0x4e,0xb9,0,0,0x9d,0xcc,0x4e,0x73};memcpy(g_rom+0x3ff000,program,sizeof program);}
  if(mode==4){const uint8_t program[]={0x4e,0xb9,0,0,0x9d,0xcc,0x4e,0x73};memcpy(g_ram+0x800,program,sizeof program);}
  memcpy(initial,g_ram,sizeof initial);
  g_cycle_accumulator=0;g_audio_cycle_counter=0;
  uint64_t nbegin=umk3_render_instructions,begin=g_native_insn_count;
  uint32_t ret=0;
  M68kiStatus status;
  if(mode==1||mode==2||mode==5)status=m68k_interp_run_framed(w[0],&ret);
  else if(mode==3)status=m68k_interp_run_handler(w[0]);
  else if(mode==4)status=m68k_interp_run_ram_handler(w[0],&ret);
  else if(mode==6)status=m68k_interp_run(w[0],0x9dd0);
  else status=m68k_interp_step();
  memcpy(g_rom+0x9dd0,saved,2);
  memcpy(r,g_cpu.D,32);memcpy(r+8,g_cpu.A,32);r[16]=g_cpu.SR;r[17]=g_cpu.PC;
  r[18]=g_audio_cycle_counter;r[19]=(uint32_t)(g_native_insn_count-begin);r[20]=(uint32_t)(umk3_render_instructions-nbegin);r[21]=status;
  uint32_t changes=0;for(unsigned i=0;i<65536;i++)if(g_ram[i]!=initial[i])changes++;
  if(status!=M68KI_OK||fwrite(r,sizeof r,1,out)!=1||fwrite(&changes,4,1,out)!=1)exit(29);
  if(mode&&fwrite(&ret,4,1,out)!=1)exit(29);
  for(unsigned i=0;i<65536;i++)if(g_ram[i]!=initial[i]){uint32_t pair[]={i,g_ram[i]};if(fwrite(pair,sizeof pair,1,out)!=1)exit(29);}
  count++;
 }
 if(ferror(in)||fclose(out))exit(29);fclose(in);
 fprintf(stderr,"NATIVE_RENDER_FIXTURE PASS cases=%u\n",count);exit(0);
}
unsigned umk3_queue_test_deliveries;
extern void umk3_vdp_fixture(void);
extern void umk3_generated_trap47(uint8_t,uint32_t);
static void fault50_entry(void){
 const char *mode=getenv("UMK3_QA_FAULT50");if(!mode)return;
 g_cpu.SR=0x2700;g_cpu.A[7]=0;g_cpu.PC=0x1443a;
 fprintf(stderr,"FAULT50 forced original TRAP1 PC=01443A; mode=%s\n",mode);
 if(mode[0]=='g')umk3_generated_trap47(33,0x1443a);
 else if(mode[0]=='f'){uint32_t ret;if(m68k_interp_run_framed(0x1443a,&ret)!=M68KI_OK)exit(51);}
 else if(mode[0]=='r'){uint32_t ret;if(m68k_interp_run_ram_handler(0x1443a,&ret)!=M68KI_OK)exit(51);}
 else if(mode[0]=='i'){if(m68k_interp_run_handler(0x1443a)!=M68KI_OK)exit(51);}
 else for(;;)if(m68k_interp_step()!=M68KI_OK)exit(51);
 fprintf(stderr,"FAULT50 unexpected return PC=%06X\n",g_cpu.PC);exit(51);
}
extern void umk3_timing55_fixture(void);
static void entry(void){umk3_timing55_fixture();fault50_entry();if(getenv("UMK3_VDP_INPUT"))umk3_vdp_fixture();if(getenv("UMK3_RENDER_INPUT"))native_render_fixture();if(getenv("UMK3_WAIT_INPUT"))native_wait_fixture();if(getenv("UMK3_LEAF_INPUT"))native_leaf_fixture();if(getenv("UMK3_TEST_IRQ_QUEUE"))umk3_irq_queue_regression();if(getenv("UMK3_DECOMP_INPUT"))decompressor_fixture();if(getenv("UMK3_TEST_STACK_WRAP"))stack_wrap_test();if(getenv("UMK3_TEST_IRQ"))irq_return_test();recomp_call_func(func_000200);}
/* Stock vectors use PUSH dynamic target; RTS. Generated C returns through
 * host ABI here, so interpret the real handler body through depth-zero RTE.
 * This is an explicit temporary fallback, not a native IRQ coverage claim. */
static void irq(uint32_t pc){
 M68kiStatus status=m68k_interp_run_handler(pc);
 /* The wrapper restores the host register image. The terminating RTE was
    inspected but not executed, so debit its time without popping twice. */
 uint32_t ip=g_cpu.PC&0xffffffu;
 if(status==M68KI_OK && ip<0x3fffffu && g_rom[ip]==0x4e && g_rom[ip+1]==0x73) {
  extern uint32_t refresh_due;
  if(g_audio_cycle_counter>=refresh_due){
   refresh_due=g_audio_cycle_counter+128u;
   g_audio_cycle_counter+=2u;g_cycle_accumulator+=2u;
  }
  g_audio_cycle_counter+=20u;g_cycle_accumulator+=20u;
 }
 if(status!=M68KI_OK){fprintf(stderr,"UMK3 IRQ interpreter halted status=%d pc=%06x opcode=%04x vector=%06x irq6=%08x irq4=%08x SP=%08x A6=%08x D7=%08x RAM_FF9F34=%08x\n",status,g_m68ki_bad_pc,g_m68ki_bad_op,pc,m68k_read32(0xff01e2),m68k_read32(0xff01e6),g_cpu.A[7],g_cpu.A[6],g_cpu.D[7],m68k_read32(0xff9f34));umk3_trace_dump();FILE *dump=fopen("irq_failure.ram","wb");if(dump){fwrite(g_ram,1,sizeof(g_ram),dump);fclose(dump);}exit(22);}
}
static void vint(void){if(getenv("UMK3_TEST_IRQ_QUEUE")){umk3_queue_test_deliveries++;return;}irq(0x000AB2);}
static void hint(void){irq(0x000AAA);}
static int boot_checkpoint(uint32_t pc){
 fprintf(stderr,"BOOTCHECK pc=%06x SP=%08x SR=%04x irq6=%08x irq4=%08x D0=%08x A0=%08x A5=%08x\n",pc,g_cpu.A[7],g_cpu.SR,m68k_read32(0xff01e2),m68k_read32(0xff01e6),g_cpu.D[0],g_cpu.A[0],g_cpu.A[5]);
 return 0;
}
const GameSpec g_game_spec={
 .display_name="UMK3 USA ? experimental port bring-up",
 .short_name="UMK3Prototype",
 .expected_rom_crc32=0x7290770Du,
 .expected_rom_size=0x400000,
 .logical_players=4,
 .tier3_floor_default=1,.main_cpu_divisor=main_divisor55,
 .call_entry_point=entry,.call_vblank=vint,.call_hblank=hint,.instruction_hook=boot_checkpoint,.on_post_reset=register_summary,.load_settings=metrics_settings
};
/* The runner loads reset SSP from ROM. No synthetic SSP ceiling: UMK3 sets
 * A7=0 and intentionally wraps 32-bit A7 onto the 24-bit RAM bus. Native
 * state-resume and game-specific telemetry are not configured yet. */
const GameRamLayout g_game_layout={0};
/* Diagnostic ring only; no guest writes or instruction substitutions. */
static struct {uint32_t pc,sp,a5,d0,d1;uint16_t sr;} trace_ring[256];
static unsigned trace_count;
/* Cycle corrections at native retirement only. No side-effecting bus reads. */
extern uint32_t refresh_due, dma_in_instruction;
static int operand_word(unsigned int address, unsigned *out) {
 address &= 0xffffffu;
 if (address < 0x3fffffu) *out = (g_rom[address]<<8)|g_rom[address+1];
 else if (address >= 0xe00000u) *out=(g_ram[address&65535]<<8)|g_ram[(address+1)&65535];
 else return 0;
 return 1;
}
static unsigned br_div_cost;
static int elapsed_extra(unsigned at){
 unsigned hi=g_rom[at], lo=g_rom[at+1], reg=lo&7;
 if((hi&0xf1)==1 && !(lo&0x38u) && (lo&0xc0u) && reg!=((hi>>1)&7u))
  return (g_cpu.D[(hi>>1)&7u]&16u)?0:-2;
 if ((hi&0xf0u)==0x80 && (lo&0xc0u)==0xc0 && !(g_cpu.SR&2u)){
   unsigned dst=(hi>>1)&7u,divisor=0,quotient=g_cpu.D[dst]&65535u,rem=g_cpu.D[dst]>>16;
   unsigned addr=g_cpu.A[reg];
   /* Rebuild the pre-instruction dividend from a successful division.
      Never sample device ports or change the arithmetic in the recompiler. */
   switch(lo&0x3f){
    case 0x38:{unsigned ext;
      if(!operand_word(at+2,&ext)||!operand_word((unsigned)(int)(int16_t)ext,&divisor))return 0;
      break;}
    case 0x39:{unsigned hiw,low;
      if(!operand_word(at+2,&hiw)||!operand_word(at+4,&low)||!operand_word((hiw<<16)|low,&divisor))return 0;
      break;}
    case 0x3c:if(!operand_word(at+2,&divisor))return 0;break;
    default:
     switch((lo>>3)&7){
      case 0:if(dst==reg)return 0;divisor=g_cpu.D[reg]&65535u;break;
      case 3:addr-=2;
      case 2:case 4:if(!operand_word(addr,&divisor))return 0;break;
      case 5:{unsigned ext;if(!operand_word(at+2,&ext)||!operand_word(addr+(int16_t)ext,&divisor))return 0;break;}
      default:return 0;
     }
   }
   if(!divisor)return 0;
   int cost;
   if(hi&1u){
    int den=(int16_t)divisor,q=(int16_t)quotient,negative=q*den+(int16_t)rem<0;
    unsigned mag=(unsigned)(q<0?-q:q);
    cost=152+negative*2-2*__builtin_popcount(mag>>1);
    if(den>=0)cost+=negative?2:-2;
   }else{
    unsigned x=quotient*divisor+rem,cut=divisor<<16;
    cost=76;
    for(int i=0;i<15;i++){
     unsigned carry=x>>31;x<<=1;
     if(!carry)cost+=(x<cut)?4:2;
     if(carry||x>=cut)x-=cut;
    }
   }
   br_div_cost=(unsigned)cost;
   return cost-((hi&1u)?158:140);
 }
 if(hi>=0x62 && hi<=0x6f){
  if(lo) return g_cpu.PC==at+2 ? -2:0;
  return g_cpu.PC==at+4 ? 2:0;
 }
 if((hi&0xf0)==0x50 && (lo&0xf8)==0xc8 && g_cpu.PC==at+4)
  return (g_cpu.D[reg]&0xffff)==0xffff ? 4:2;
 if((hi>>4)==14 && (lo&0x20) && (lo&0xc0)!=0xc0 && reg!=((hi>>1)&7))
  return (int)(g_cpu.D[(hi>>1)&7]&63)*2-8;
 if((hi>>4)==12 && (lo&0xc0)==0xc0){
  unsigned src,base=g_cpu.A[reg];
  switch(lo&63){
    case 0x38:{unsigned ext;
      if(!operand_word(at+2,&ext)||!operand_word((unsigned)(int)(int16_t)ext,&src))return 0;
      break;}
    case 0x39:{unsigned hiw,low;
      if(!operand_word(at+2,&hiw)||!operand_word(at+4,&low)||!operand_word((hiw<<16)|low,&src))return 0;
      break;}
   case 0x3c: if(!operand_word(at+2,&src))return 0;break;
   default:
    switch((lo>>3)&7){
     case 0: if(reg==((hi>>1)&7))return 0;src=g_cpu.D[reg]&65535;break;
     case 3:base-=2; /* post-increment already committed */
     case 2:case 4:if(!operand_word(base,&src))return 0;break;
     case 5:{unsigned ext;if(!operand_word(at+2,&ext)||!operand_word(base+(int16_t)ext,&src))return 0;break;}
     default:return 0;
    }
  }
  if(hi&1)src=(src^(src<<1))&65535u;
  return 2*__builtin_popcount(src)-16;
 }
 return 0;
}
unsigned bq_overlap,br_ram_clocks;
void umk3_trace_pc(uint32_t pc){
 /* A taken DBcc -2 retires too. Each iteration has its own fetch
    and can cross the next refresh boundary without changing PC. */
 if(pc<0x3fffffu && (g_cpu.PC!=pc || (pc<0x3ffffdu &&
    (g_rom[pc]&0xf0u)==0x50u && (g_rom[pc+1]&0xf8u)==0xc8u &&
    g_rom[pc+2]==0xff && g_rom[pc+3]==0xfe))) {
  int more=elapsed_extra(pc);
  /* Refresh is sampled on instruction fetch, before a data operand
     can start DMA and block the processor. Do not charge the stall twice. */
  uint32_t stamp=g_audio_cycle_counter-dma_in_instruction-br_ram_clocks;
  br_ram_clocks=0;
  dma_in_instruction=0;
  extern unsigned br_in_delay;
  if(!br_in_delay && stamp>=refresh_due){
   refresh_due=stamp+128u;
   more+=2;
  }
  if(bq_overlap) {
    extern unsigned umk3_baseline_instruction_cycles(uint32_t);
    unsigned nominal=umk3_baseline_instruction_cycles(pc);
    more-=(int)(nominal<bq_overlap?nominal:bq_overlap);
    bq_overlap=0;
  }
  /* A long multiple transfer shares its bus refresh with its
     internal register cycles. Don't charge that refresh on the next opcode. */
  unsigned op=((unsigned)g_rom[pc]<<8)|g_rom[pc+1];
  if((op&0xfbc0u)==0x48c0u && ((op>>3)&7u)>=2u && pc+3u<0x400000u) {
    unsigned list=((unsigned)g_rom[pc+2]<<8)|g_rom[pc+3];
    if(stamp + 8u*__builtin_popcount(list) + (more>0?(unsigned)more:0u)>=refresh_due)
      refresh_due+=128u;
  }
  /* Dynamic shifts can consume the pending refresh window. */
  if ((g_rom[pc]>>4)==14 && (g_rom[pc+1]&0x20u) && (g_rom[pc+1]&0xc0u)!=0xc0u){
     unsigned n=(g_rom[pc]>>1)&7u,amt=g_cpu.D[n]&63u;
     if (amt && n!=(g_rom[pc+1]&7u) && stamp+2u*amt>=refresh_due)
         refresh_due+=128u;
  }
  if(br_div_cost){
   if(stamp+br_div_cost+(stamp+128u==refresh_due?2u:0u)>=refresh_due)refresh_due+=128u;
   br_div_cost=0;
  }
  g_audio_cycle_counter+=more;
  g_cycle_accumulator+=more;

 }
 if(command_trace92_enabled)umk3_command_observe92(pc,trace_count);
 if(pc==0x219e2u||pc==0x21a08u){
  static int initialized;static FILE *commands;
  if(!initialized){initialized=1;if(getenv("UMK3_COMMAND_TRACE91")){commands=fopen("commands91.csv","wb");if(!commands)abort();fputs("pc,descriptor,kind,actor,task28_fighter,target,tick,A0,A5\n",commands);}}
  if(commands){unsigned descriptor=m68k_read32(0xffc4a4u);if(descriptor>=0x1f000u&&descriptor<0x2199au){
   unsigned actor=m68k_read32(g_cpu.A[5]+0x28u);
   fprintf(commands,"%06X,%06X,%u,%u,%u,%06X,%u,%08X,%08X\n",pc,descriptor,m68k_read16(descriptor+4u),m68k_read16(g_cpu.A[0]+0x3eu),m68k_read16(actor+0x3eu),m68k_read32(descriptor+10u),m68k_read16(0xff9f70u),g_cpu.A[0],g_cpu.A[5]);fflush(commands);
  }}
 }

 if(umk3_cadence54_enabled)umk3_cadence55_observe(pc);
 if(a4_trace83_file)a4_trace83_observe(pc&0xffffffu,trace_count);
 unsigned i=trace_count++&255u;
 trace_ring[i].pc=pc;trace_ring[i].sp=g_cpu.A[7];trace_ring[i].a5=g_cpu.A[5];
 trace_ring[i].d0=g_cpu.D[0];trace_ring[i].d1=g_cpu.D[1];trace_ring[i].sr=g_cpu.SR;
}
void umk3_trace_dump(void){
 FILE *f=fopen("umk3_trace.log","w");if(!f)return;
 fprintf(f,"instructions_seen=%u\n",trace_count);
 unsigned start=trace_count>256?trace_count-256:0;
 for(unsigned j=start;j<trace_count;j++){
  unsigned i=j&255u;fprintf(f,"%06x SP=%08x A5=%08x D0=%08x D1=%08x SR=%04x\n",trace_ring[i].pc,trace_ring[i].sp,trace_ring[i].a5,trace_ring[i].d0,trace_ring[i].d1,trace_ring[i].sr);
 }
 fclose(f);
}

void umk3_capture_decompress(uint32_t pc){
 if(pc!=0xc8ea||!getenv("UMK3_CAPTURE_DECOMP"))return;
 static unsigned seq;char name[128];snprintf(name,sizeof(name),"decompress_%03u.dat",seq++);
 FILE *f=fopen(name,"wb");if(!f)return;
 uint32_t words[18];memcpy(words,g_cpu.D,32);memcpy(words+8,g_cpu.A,32);words[16]=g_cpu.SR;words[17]=pc;
 fwrite(words,sizeof(words),1,f);fwrite(g_ram,sizeof(g_ram),1,f);fclose(f);
 fprintf(stderr,"DECOMP fixture=%s source=%08x dest=%08x\n",name,g_cpu.A[0],g_cpu.A[1]);
}

