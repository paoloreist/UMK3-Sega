/* Opt-in host diagnostics. No guest state writes or cycle changes. */
#include "genesis_runtime.h"
#include "input_script.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "command_targets92.h"
static FILE *output;
static struct {unsigned task,history,caller,active;} pending[64];
static unsigned slot;
static unsigned actor(void){unsigned object=g_cpu.A[0]&0xffffffu,task=g_cpu.A[5]&0xffffffu;if(task==(m68k_read32(0xfff220u)&0xffffffu))object=m68k_read32(0xfff218u)&0xffffffu;else if(task==(m68k_read32(0xfff392u)&0xffffffu))object=m68k_read32(0xfff38au)&0xffffffu;return object>=0xff0000u&&object<0xffffc0u?m68k_read16(object+0x3eu):65535u;}
static void record(const char *event,unsigned pc,unsigned ref,unsigned skill,unsigned seq){
 if(!output){output=fopen("commands92.csv","wb");if(!output)abort();fputs("event,pc,reference,actor,detail,sequence,case\n",output);}
 const char *path=input_script_last_capture_path(),*label=path,*cursor=path;
 while(*cursor){if(*cursor=='/'||*cursor=='\\')label=cursor+1;cursor++;}
 fprintf(output,"%s,%06X,%06X,%u,%u,%u,\"",event,pc,ref,actor(),skill,seq);
 while(*label){if(*label=='\"')fputc('\"',output);fputc(*label++,output);}fputs("\"\n",output);fflush(output);
}
void umk3_command_observe92(unsigned pc,unsigned seq){
 static unsigned char targets[0x200000];static int initialized;
 if(!initialized){for(unsigned i=0;i<sizeof(command_targets92)/sizeof(command_targets92[0]);i++)targets[command_targets92[i]>>1]=1;initialized=1;}
 if(pc<0x400000u&&!(pc&1u)&&targets[pc>>1])record("body_enter",pc,pc,0,seq);
 if(pc==0x1eefeu){pending[slot&63u].task=g_cpu.A[5];pending[slot&63u].history=g_cpu.A[3];pending[slot&63u].caller=m68k_read32(g_cpu.A[7]+4u);pending[slot&63u].active=1;slot++;return;}
 if(pc==0x1ef72u){
  for(unsigned n=0;n<64u&&n<slot;n++){unsigned at=(slot-1u-n)&63u;if(pending[at].active&&pending[at].task==g_cpu.A[5]){record("history",pc,pending[at].history,pending[at].caller,seq);pending[at].active=0;break;}}return;
 }
 if(pc==0x1ef60u){for(unsigned n=0;n<64u&&n<slot;n++){unsigned at=(slot-1u-n)&63u;if(pending[at].active&&pending[at].task==g_cpu.A[5]){pending[at].active=0;break;}}return;}
 if(pc==0x21a08u){unsigned ref=m68k_read32(0xffc4a4u);record("descriptor",pc,ref,ref<0x400000u?m68k_read16(ref+4u):65535u,seq);return;}
 if(pc==0x1e5a2u){record("held",pc,g_cpu.D[0],m68k_read32(g_cpu.A[7]),seq);return;}
 if(pc==0x29b10u)record("dispatch_absolute",pc,0,g_cpu.D[0],seq);
 if(pc==0x2daEAu)record("dispatch_relative",pc,0,g_cpu.D[0],seq);
}
