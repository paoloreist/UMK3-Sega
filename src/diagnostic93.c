/* Host-only fallback evidence; never modifies emulated state. */
#include "genesis_runtime.h"
#include "genesis_machine.h"
#include "input_script.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <unistd.h>
#include <sys/stat.h>
#define MKDIR(p) mkdir(p,0700)
#endif
typedef struct {uint64_t key,count;} Entry;
static Entry *table;static size_t capacity,used;static uint64_t calls;
static FILE *logfile;static char directory[160];static unsigned snapshots;
static const char *mode(void){
#ifdef UMK3_DIAGNOSTIC93
 return getenv("UMK3_NATIVE_ONLY")?"strict_native":"diagnostic_fallback";
#else
 return "strict_native";
#endif
}
static void quoted(FILE *f,const char *s){fputc('"',f);for(;*s;s++){unsigned c=(unsigned char)*s;if(c=='"'||c=='\\')fputc('\\',f);if(c<32)fprintf(f,"\\u%04x",c);else fputc(c,f);}fputc('"',f);}
static unsigned cpu_id(const char *cpu){return !strcmp(cpu,"68000")?1u:!strcmp(cpu,"Z80")?2u:3u;}
static const char *cpu_name(unsigned c){return c==1?"68000":c==2?"Z80":"Z80-IM0";}
static size_t hash(uint64_t key,size_t n){key^=key>>33;key*=0xff51afd7ed558ccdULL;key^=key>>33;return(size_t)key&(n-1);}
static int grow(void){size_t n=capacity?capacity*2:1024;Entry *next=calloc(n,sizeof(*next));if(!next)return 0;for(size_t i=0;i<capacity;i++)if(table[i].key){size_t at=hash(table[i].key,n);while(next[at].key)at=(at+1)&(n-1);next[at]=table[i];}free(table);table=next;capacity=n;return 1;}
static void summary(void){if(!logfile)return;fprintf(logfile,"{\"event\":\"session_summary\",\"fallback_calls\":%llu,\"unique_instruction_signatures\":%llu,\"snapshot_pairs\":%u}\n",(unsigned long long)calls,(unsigned long long)used,snapshots);for(size_t i=0;i<capacity;i++)if(table[i].key){uint64_t k=table[i].key;fprintf(logfile,"{\"event\":\"miss_count\",\"cpu\":\"%s\",\"pc\":\"%06X\",\"opcode\":\"%08X\",\"count\":%llu}\n",cpu_name((unsigned)(k>>56)),(unsigned)(k&0xffffff),(unsigned)((k>>24)&0xffffffffu),(unsigned long long)table[i].count);}fclose(logfile);logfile=NULL;}
static int initialize(void){if(logfile)return 1;unsigned pid;
#ifdef _WIN32
 pid=(unsigned)GetCurrentProcessId();
#else
 pid=(unsigned)getpid();
#endif
 MKDIR("diagnosticos97");snprintf(directory,sizeof(directory),"diagnosticos97/session_%llu_%u",(unsigned long long)time(NULL),pid);MKDIR(directory);char path[220];snprintf(path,sizeof(path),"%s/pending.jsonl",directory);logfile=fopen(path,"wx");if(!logfile){fprintf(stderr,"PORT_DIAGNOSTIC_LOG_ERROR path=%s\n",path);return 0;}atexit(summary);fprintf(logfile,"{\"event\":\"session_start\",\"version\":\"0.97\",\"mode\":\"%s\",\"native_disabled_by_test\":%s,\"snapshot_limit\":64,\"snapshots_portable_game_saves\":false}\n",mode(),getenv("UMK3_NATIVE_OFF")?"true":"false");fflush(logfile);return 1;}
void umk3_report_miss93(const char *cpu,unsigned pc){
 unsigned id=cpu_id(cpu),op=0;pc&=0xffffffu;
 for(unsigned i=0;i<4;i++){unsigned a=(pc+i)&0xffffffu,value=0;
  if(id==1){if(a<ROM_SIZE)value=g_rom[a];else if(a>=RAM_BASE)value=g_ram[a&65535];}
  else{a&=65535;if(a<0x4000)value=g_machine.bus.z80_ram[a&8191];else if(a>=0x8000){unsigned addr=((unsigned)g_machine.bus.z80_bank<<15)+(a-0x8000u);if(addr<ROM_SIZE)value=g_rom[addr];}}
  op=(op<<8)|value;
 }
 uint64_t key=((uint64_t)id<<56)|((uint64_t)op<<24)|pc;calls++;
 if(!initialize())return;
 if(!capacity||used*2>=capacity)if(!grow()){fputs("{\"event\":\"logging_allocation_error\"}\n",logfile);fflush(logfile);return;}
 size_t at=hash(key,capacity);while(table[at].key&&table[at].key!=key)at=(at+1)&(capacity-1);if(table[at].key){table[at].count++;return;}table[at].key=key;table[at].count=1;used++;
 unsigned saved=0;char context[220],machine[220];
 if(snapshots<64){unsigned index=snapshots+1;snprintf(context,sizeof(context),"%s/context_%03u.dat",directory,index);snprintf(machine,sizeof(machine),"%s/machine_%03u.dat",directory,index);FILE *f=fopen(context,"wb");if(f){uint32_t words[18];words[0]=g_cpu.PC;memcpy(words+1,g_cpu.D,32);memcpy(words+9,g_cpu.A,32);words[17]=g_cpu.SR;int ok=fwrite(words,sizeof(words),1,f)==1&&fwrite(g_ram,sizeof(g_ram),1,f)==1;fclose(f);size_t size=machine_rb_save(NULL,0);void *data=malloc(size);if(ok&&data&&machine_rb_save(data,size)==size){f=fopen(machine,"wb");if(f){saved=fwrite(data,size,1,f)==1;fclose(f);}}free(data);if(saved)snapshots++;}}
 unsigned p1=m68k_read32(0xfff218u)&0xffffffu,p2=m68k_read32(0xfff38au)&0xffffffu;
 fprintf(logfile,"{\"event\":\"native_miss\",\"mode\":\"%s\",\"cpu\":\"%s\",\"pc\":\"%06X\",\"opcode\":\"%08X\",\"tick\":%u,\"p1\":%u,\"p2\":%u,\"task\":\"%08X\",\"SR\":%u,\"snapshot_pair\":%u,\"case\":",mode(),cpu,pc,op,m68k_read16(0xff9f70u),p1>=RAM_BASE&&p1<0xffffc0u?m68k_read16(p1+0x3e):65535,p2>=RAM_BASE&&p2<0xffffc0u?m68k_read16(p2+0x3e):65535,g_cpu.A[5],g_cpu.SR,saved?snapshots:0);quoted(logfile,input_script_last_capture_path());fputs(",\"D\":[",logfile);for(unsigned i=0;i<8;i++)fprintf(logfile,"%s%u",i?",":"",g_cpu.D[i]);fputs("],\"A\":[",logfile);for(unsigned i=0;i<8;i++)fprintf(logfile,"%s%u",i?",":"",g_cpu.A[i]);fputs("]}\n",logfile);fflush(logfile);
 fprintf(stderr,"PORT_NATIVE_%s cpu=%s pc=%06X log=%s/pending.jsonl\n",!strcmp(mode(),"diagnostic_fallback")?"FALLBACK":"MISS",cpu,pc,directory);
}
