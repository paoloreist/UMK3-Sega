/* Sample the Sega detector bus every simulated frame, then consume only
 * confirmed ticks. Resimulation replaces any earlier unconfirmed sample. */
#define UMK3_FT_HISTORY 512

extern uint8_t g_ram[65536];
void umk3_ft_reset_picks(void);
size_t umk3_ft_pick_size(void);
void umk3_ft_save_picks(void *);
void umk3_ft_load_picks(const void *);
void umk3_ft_pick_string(unsigned, char *, size_t);

static struct {
    uint32_t tick;
    uint8_t scene, start, wins[2];
} umk3_ft_samples[UMK3_FT_HISTORY];

static struct {
    unsigned target, armed, start_run, run[2], baseline[2], score[2];
    uint32_t next, last_win, completion, handoff;
} umk3_ft;

enum { UMK3_BOUT_SCENE=0x12 };

int umk3_ft_hold_victory_frame(void)
{
    /* The stock post-bout dispatcher changes scene before entering the
     * Continue routine. Keep the last battle frame while rollback drains. */
    return umk3_ft.completion &&
           (umk3_ft.handoff || g_ram[0x014d]!=UMK3_BOUT_SCENE);
}

static void umk3_match_reset(void)
{
    const char *setting=getenv("UMK3_ONLINE_FT");
    const int target=setting ? atoi(setting) : 0;
    memset(&umk3_ft,0,sizeof umk3_ft);
    memset(umk3_ft_samples,0,sizeof umk3_ft_samples);
    umk3_ft.target=target >= 1 && target <= 100 ? (unsigned)target : 0;
    umk3_ft.next=1;
}

static void umk3_match_sample(uint32_t tick)
{
    if (!umk3_ft.target)
        return;
    const unsigned slot=tick % UMK3_FT_HISTORY;
    umk3_ft_samples[slot].tick=tick;
    umk3_ft_samples[slot].scene=g_ram[0x014d];
    umk3_ft_samples[slot].start=g_ram[0xf543];
    umk3_ft_samples[slot].wins[0]=g_ram[0x029b];
    umk3_ft_samples[slot].wins[1]=g_ram[0x029d];
}

static int umk3_match_confirm(uint32_t confirmed)
{
    if (!umk3_ft.target)
        return 0;
    for (; umk3_ft.next <= confirmed; ++umk3_ft.next) {
        const uint32_t tick=umk3_ft.next;
        const unsigned slot=tick % UMK3_FT_HISTORY;
        if (umk3_ft_samples[slot].tick != tick)
            return 0;
        if (umk3_ft.completion) {
            const uint32_t wait=tick - umk3_ft.completion;
            if (umk3_ft.handoff)
                return 1;
            if (umk3_ft_samples[slot].scene != UMK3_BOUT_SCENE || wait >= 720) {
                umk3_ft.handoff=tick;
                fprintf(stderr,"UMK3_FT handoff tick=%u scene=%u\n",
                        (unsigned)tick,umk3_ft_samples[slot].scene);
                return 1;
            }
            continue;
        }
        umk3_ft.start_run=umk3_ft_samples[slot].start==1 ? umk3_ft.start_run+1 : 0;
        const int detected=umk3_ft.start_run>=30;
        for (unsigned side=0;side<2;++side) {
            const unsigned wins=umk3_ft_samples[slot].wins[side];
            if (detected)
                umk3_ft.baseline[side]=wins;
            umk3_ft.run[side]=!detected && wins>umk3_ft.baseline[side] ? umk3_ft.run[side]+1 : 0;
        }
        if (!umk3_ft.armed) {
            umk3_ft.armed=detected;
            continue;
        }
        const int left=umk3_ft.run[0]>=30;
        const int right=umk3_ft.run[1]>=30;
        if (tick-umk3_ft.last_win<=300 || left==right)
            continue;
        const unsigned winner=right ? 1 : 0;
        umk3_ft.armed=0;
        umk3_ft.last_win=tick;
        ++umk3_ft.score[winner];
        fprintf(stderr,"UMK3_FT score=%u,%u target=%u winner=%u tick=%u\n",
                umk3_ft.score[0],umk3_ft.score[1],umk3_ft.target,winner+1,(unsigned)tick);
        if (umk3_ft.score[winner]==umk3_ft.target) {
            umk3_ft.completion=tick;
            char team[32];
            umk3_ft_pick_string(winner+1,team,sizeof team);
            fprintf(stderr,"UMK3_FT complete=%u,%u target=%u winner=%u team=%s\n",
                    umk3_ft.score[0],umk3_ft.score[1],umk3_ft.target,winner+1,team);
        }
    }
    return 0;
}
