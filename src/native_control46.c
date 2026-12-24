/* Native architectural exception primitives, supervisor->supervisor scope.
 * TRAP/RTE do not use the opcode decoder or exec_one. User stack banking,
 * privilege/address-error frames and trace delivery remain explicitly open.
 * IRQ-wrapper RTE is a separate ABI operation: no fabricated frame pop. */
#include "genesis_runtime.h"
#include "genesis_machine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void umk3_trace_pc(uint32_t);
extern uint32_t umk3_panic48_pc(uint32_t);
extern uint64_t umk3_panic48_instructions,umk3_error49_instructions;
extern uint64_t umk3_ram_instructions;
uint64_t umk3_exception_instructions,umk3_trap_entries,umk3_real_rte_returns,umk3_wrapper_rte_returns;
static int disabled(void){static int initialized,off;if(!initialized){initialized=1;off=getenv("UMK3_NATIVE_OFF")!=NULL||getenv("GENESIS_FORCE_INTERP")!=NULL;}return off;}
static unsigned code_word(uint32_t pc){pc&=0xffffffu;if(pc&1u)return 0;if(pc<ROM_SIZE-1)return (g_rom[pc]<<8)|g_rom[pc+1];if(pc>=RAM_BASE&&pc<0xffffffu)return (g_ram[pc&65535u]<<8)|g_ram[(pc+1)&65535u];return 0;}
int umk3_exception46_kind(uint32_t pc){unsigned op=code_word(pc);return (op&0xfff0u)==0x4e40u?4:op==0x4e73u?5:0;}
static int stack_ram(uint32_t a){for(unsigned j=0;j<6;j++)if(((a+j)&0xffffffu)<RAM_BASE)return 0;return 1;}
int umk3_exception46_enter(unsigned vector,uint32_t pc,uint32_t *next){
 if(vector>15||!(g_cpu.SR&SR_S)||(g_cpu.A[7]&1u)||!stack_ram(g_cpu.A[7]-6u))return 0;
 uint16_t old=g_cpu.SR&0xa71fu;uint32_t target=m68k_read32((32u+vector)*4u);
 g_cpu.A[7]-=4;m68k_write32(g_cpu.A[7],(pc+2u)&0xffffffu);
 g_cpu.A[7]-=2;m68k_write16(g_cpu.A[7],old);
 g_cpu.SR=(old|SR_S)&(uint16_t)~SR_T;*next=target;return 1;
}
int umk3_exception46_return(uint32_t *next){
 if(!(g_cpu.SR&SR_S)||(g_cpu.A[7]&1u)||!stack_ram(g_cpu.A[7]))return 0;
 /* Read without mutation before declining unsupported user-stack transition. */
 uint16_t sr=(uint16_t)((g_ram[g_cpu.A[7]&65535u]<<8)|g_ram[(g_cpu.A[7]+1u)&65535u])&0xa71fu;if(!(sr&SR_S))return 0;
 sr=m68k_read16(g_cpu.A[7])&0xa71fu;
 uint32_t target=m68k_read32(g_cpu.A[7]+2u);g_cpu.A[7]+=6u;g_cpu.SR=sr;*next=target;return 1;
}
static void tick(uint32_t pc,uint32_t next,unsigned cycles){g_cpu.PC=umk3_panic48_pc(next);umk3_trace_pc(pc);umk3_exception_instructions++;g_native_insn_count++;g_cycle_accumulator+=cycles;g_audio_cycle_counter+=cycles;if(g_cycle_accumulator>=g_vblank_threshold)glue_check_vblank();GEN_COSIM_TICK(cycles);}
int umk3_native_exception46_step(uint32_t pc){
 if(disabled())return 0;unsigned op=code_word(pc);uint32_t next;
 if((op&0xfff0u)==0x4e40u){if(!umk3_exception46_enter(op&15u,pc,&next))return 0;umk3_trap_entries++;tick(pc,next,34);return 1;}
 if(op==0x4e73u){if(!umk3_exception46_return(&next))return 0;umk3_real_rte_returns++;tick(pc,next,20);return 1;}
 return 0;
}
int umk3_native_wrapper46_rte(uint32_t pc,unsigned depth){
 if(disabled()||code_word(pc)!=0x4e73u)return 0;
 g_cpu.A[7]+=4u*depth;g_rte_pending=1;umk3_wrapper_rte_returns++;tick(pc,pc,20);return 1;
}
/* Opt-in RAM evidence: one full WRAM snapshot on each changed 16-byte prefix
 * at an executed/ABI-boundary PC. No guest writes, timing or ROM redirection. */
typedef struct {uint64_t seen;unsigned changes;unsigned char last[16];} RamSeen;
static RamSeen *seen;static FILE *snap;static uint64_t observations,snapshots;static void *backend;static uint32_t backend_size;
void umk3_ram46_observe(uint32_t pc){
 pc&=0xffffffu;if(pc<RAM_BASE||(pc&1u)||!getenv("UMK3_RAM_PROFILE"))return;
 if(!seen){seen=calloc(32768,sizeof(*seen));snap=fopen("ram_exec_snapshots.dat","wb");backend_size=(uint32_t)machine_rb_save(NULL,0);backend=malloc(backend_size);if(!seen||!snap||!backend)abort();}
 RamSeen *r=&seen[(pc&65535u)>>1];unsigned char prefix[16];for(unsigned i=0;i<16;i++){uint32_t a=(pc+i)&0xffffffu;prefix[i]=a>=RAM_BASE?g_ram[a&65535u]:g_rom[a];}
 if(!r->seen||memcmp(prefix,r->last,16)){
  uint32_t header[4]={pc,65536,76,backend_size},cpu[19];uint64_t axis[3]={g_native_insn_count,g_cycle_accumulator,g_audio_cycle_counter};
  memcpy(cpu,g_cpu.D,32);memcpy(cpu+8,g_cpu.A,32);cpu[16]=g_cpu.SR;cpu[17]=g_cpu.PC;cpu[18]=g_cpu.USP;
  if(machine_rb_save(backend,backend_size)!=backend_size||fwrite(header,sizeof header,1,snap)!=1||fwrite(axis,sizeof axis,1,snap)!=1||fwrite(cpu,sizeof cpu,1,snap)!=1||fwrite(g_ram,65536,1,snap)!=1||fwrite(backend,backend_size,1,snap)!=1)abort();
  memcpy(r->last,prefix,16);r->changes++;snapshots++;
 }
 r->seen++;observations++;
}
void umk3_ram46_summary(void){
 fprintf(stderr,"PORT_ERROR49 instructions=%llu\n",(unsigned long long)umk3_error49_instructions);
 fprintf(stderr,"PORT_PANIC48 instructions=%llu\n",(unsigned long long)umk3_panic48_instructions);
 fprintf(stderr,"PORT_RAM_NATIVE instructions=%llu templates=2 EXCEPTION_NATIVE=%llu TRAP=%llu REAL_RTE=%llu WRAPPER_RTE=%llu\n",(unsigned long long)umk3_ram_instructions,(unsigned long long)umk3_exception_instructions,(unsigned long long)umk3_trap_entries,(unsigned long long)umk3_real_rte_returns,(unsigned long long)umk3_wrapper_rte_returns);
 if(!getenv("UMK3_RAM_PROFILE"))return;
 FILE *f=fopen("ram_exec.csv","wb");if(!f)abort();fputs("pc,observations,prefix_versions\n",f);if(seen)for(unsigned j=0;j<32768;j++)if(seen[j].seen)fprintf(f,"%06X,%llu,%u\n",RAM_BASE+j*2u,(unsigned long long)seen[j].seen,seen[j].changes);if(fclose(f))abort();if(snap&&fclose(snap))abort();snap=NULL;
 fprintf(stderr,"PORT_RAM_PROFILE observations=%llu snapshots=%llu\n",(unsigned long long)observations,(unsigned long long)snapshots);
}
