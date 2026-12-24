/* Opt-in host diagnostics. No guest writes or bus reads. */
static FILE *a4_trace83_file;
static uint16_t *a4_trace83_push;
static uint8_t *a4_trace83_target;
static unsigned a4_trace83_events, a4_trace83_dropped;
static const struct { uint32_t push_pc, target; } a4_watches83[] = {
#include "a4_watches83.inc"
};

static void a4_trace83_close(void)
{
    fprintf(a4_trace83_file, "# events=%u dropped=%u\n", a4_trace83_events, a4_trace83_dropped);
    if (fclose(a4_trace83_file)) abort();
    free(a4_trace83_push);
    free(a4_trace83_target);
}

static void a4_trace83_init(void)
{
    static int initialized;
    if (initialized) return;
    initialized=1;
    if (!getenv("UMK3_A4_TRACE83")) return;
    a4_trace83_file=fopen("a4_trace83.csv","wb");
    a4_trace83_push=calloc(ROM_SIZE/2,sizeof(*a4_trace83_push));
    a4_trace83_target=calloc(ROM_SIZE/2,1);
    if (!a4_trace83_file || !a4_trace83_push || !a4_trace83_target) abort();
    for (unsigned i=0;i<sizeof(a4_watches83)/sizeof(a4_watches83[0]);i++) {
        a4_trace83_push[a4_watches83[i].push_pc/2]=(uint16_t)(i+1);
        a4_trace83_target[a4_watches83[i].target/2]=1;
    }
    fputs("ordinal,event,pc,target,a4,a5,a6,d7,slot_word\n",a4_trace83_file);
    atexit(a4_trace83_close);
}

static void a4_trace83_observe(uint32_t pc, unsigned ordinal)
{
    uint32_t next=g_cpu.PC&0xffffffu;
    uint32_t target;
    unsigned index=(pc<ROM_SIZE && !(pc&1u))?a4_trace83_push[pc/2]:0;
    const char *event;
    if (index && next==pc+2) {
        event="push";
        target=a4_watches83[index-1].target;
    } else {
        if (pc>=ROM_SIZE-1 || (pc&1u) || next>=ROM_SIZE || (next&1u) || !a4_trace83_target[next]) return;
        unsigned op=(g_rom[pc]<<8)|g_rom[pc+1];
        unsigned ea=op&0x3fu;
        if ((op&0xffc0u)!=0x4ec0u || (ea/8!=2 && ea/8!=6 && ea!=0x3bu)) return;
        event="jump";
        target=next;
    }
    if (a4_trace83_events==16384) {
        a4_trace83_dropped++;
        return;
    }
    uint32_t slot=(g_cpu.A[4]-(index&&next==pc+2?0u:4u))&0xffffffu;
    uint32_t word=0;
    if (slot>=RAM_BASE && slot<=0xfffffcu) {
        for (unsigned i=0;i<4;i++) word=(word<<8)|g_ram[(slot+i)&65535u];
    }
    fprintf(a4_trace83_file,"%u,%s,%06X,%06X,%08X,%08X,%08X,%08X,%08X\n",
        ordinal,event,pc,target,g_cpu.A[4],g_cpu.A[5],g_cpu.A[6],g_cpu.D[7],word);
    a4_trace83_events++;
}

