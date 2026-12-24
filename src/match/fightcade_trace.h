/* Local trace for the md_umk3u detector. The trace has no network transport. */
#define UMK3_FC2_HISTORY 512

typedef struct {
    uint32_t tick;
    uint8_t bus[3];
} Umk3Fc2Sample;

static Umk3Fc2Sample umk3_fc2_history[UMK3_FC2_HISTORY];
static FILE *umk3_fc2_file;
static uint32_t umk3_fc2_next;

static void umk3_fc2_close(void)
{
    if (!umk3_fc2_file)
        return;
    if (fclose(umk3_fc2_file) != 0)
        fprintf(stderr, "UMK3_FC2 trace write error\n");
    umk3_fc2_file = NULL;
}

static void umk3_fc2_reset(void)
{
    const char *path = getenv("UMK3_FC2_TRACE");
    if (!path || !*path)
        return;
    umk3_fc2_file = fopen(path, "wb");
    if (!umk3_fc2_file) {
        fprintf(stderr, "UMK3_FC2 cannot open trace\n");
        return;
    }
    memset(umk3_fc2_history, 0, sizeof umk3_fc2_history);
    umk3_fc2_next = 1;
}

static void umk3_fc2_sample(uint32_t tick)
{
    if (!umk3_fc2_file || tick < umk3_fc2_next)
        return;
    Umk3Fc2Sample *sample = &umk3_fc2_history[tick % UMK3_FC2_HISTORY];
    sample->tick = tick;
    sample->bus[0] = g_ram[0xf543];
    sample->bus[1] = g_ram[0x029b];
    sample->bus[2] = g_ram[0x029d];
}

static void umk3_fc2_confirm(uint32_t confirmed)
{
    if (!umk3_fc2_file)
        return;
    for (; umk3_fc2_next <= confirmed; ++umk3_fc2_next) {
        const Umk3Fc2Sample *sample = &umk3_fc2_history[umk3_fc2_next % UMK3_FC2_HISTORY];
        if (sample->tick != umk3_fc2_next ||
            fwrite(sample->bus, 1, sizeof sample->bus, umk3_fc2_file) != sizeof sample->bus) {
            fprintf(stderr, "UMK3_FC2 trace interrupted at tick %u\n", (unsigned)umk3_fc2_next);
            umk3_fc2_close();
            return;
        }
    }
}
