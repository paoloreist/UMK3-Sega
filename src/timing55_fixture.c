/* Timing-policy query only. Synthetic WRAM opcodes; does NOT execute guest code. */
#include "genesis_runtime.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
extern void umk3_timing55_query(uint32_t pc,unsigned *old,unsigned *current);
void umk3_timing55_fixture(void){
 const char *path=getenv("UMK3_TIMING55_INPUT");if(!path)return;
 FILE *f=fopen(path,"rb");if(!f)exit(55);
 FILE *out=fopen("timing55_cases.csv","wb");if(!out)exit(55);
 fputs("label,pc,CCR,legacy_cycles,current_cycles,expected_current\n",out);
 char line[256],label[96],hex[96];int expected;unsigned count=0;
 while(fgets(line,sizeof line,f)){
  if(sscanf(line,"%95s %95s %d",label,hex,&expected)!=3||line[0]=='#')continue;
  uint32_t pc=0xff8000u;
  if(hex[0]=='@'){pc=(uint32_t)strtoul(hex+1,NULL,16);}
  else{
   size_t n=strlen(hex);if((n&1)||n>32)exit(55);memset(g_ram+0x8000,0,32);
   for(unsigned i=0;i<n/2;i++){unsigned x;if(sscanf(hex+i*2,"%2x",&x)!=1)exit(55);g_ram[0x8000+i]=(uint8_t)x;}
  }
  unsigned repeats=hex[0]=='@'?1:32;
  for(unsigned ccr=0;ccr<repeats;ccr++){
   g_cpu.SR=(uint16_t)(0x2000|ccr);g_cpu.D[0]=0x8000fffeu;g_cpu.A[0]=0xff9000;g_cpu.PC=pc;
   M68KState before=g_cpu;uint8_t ram[65536];memcpy(ram,g_ram,sizeof ram);
   unsigned old,current;umk3_timing55_query(pc,&old,&current);
   if(memcmp(&before,&g_cpu,sizeof before)||memcmp(ram,g_ram,sizeof ram))exit(56);
   fprintf(out,"%s,%06X,%u,%u,%u,%d\n",label,pc,ccr,old,current,expected);count++;
   if(expected>=0&&current!=(unsigned)expected){fprintf(stderr,"TIMING55 FAIL %s current=%u expected=%d old=%u\n",label,current,expected,old);fclose(out);exit(55);}
  }
 }
 fclose(f);fclose(out);fprintf(stderr,"TIMING55_CASES PASS %u policyqueries noCPUexecution,CPU_RAMunchanged\n",count);exit(0);
}
