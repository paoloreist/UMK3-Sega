/* Apply identical opening pad pulses for both live simulation and replays. */
static uint32_t umk3_match_tick;

static int match_pulse(unsigned first)
{
    return umk3_match_tick >= first && umk3_match_tick < first + 4;
}

static void umk3_match_boot(GenesisSimInput *input)
{
    static int teams=-1;
    static int ft=0;
    if (teams < 0) {
        const char *value=getenv("UMK3_ONLINE_TEAM_SIZE");
        teams=value && !strcmp(value,"2") ? 2 : value && !strcmp(value,"1") ? 1 : 0;
        value=getenv("UMK3_ONLINE_FT");
        ft=value && atoi(value)>0;
    }
    enum { right=0x08, start=0x80 };
    extern uint8_t g_ram[65536];
    if (!teams)
        return;
    if (umk3_match_tick >= 515) {
        if (ft && teams==1 && g_ram[0x014d]==14 && (umk3_match_tick % 8)<4) {
            const uint8_t joined=g_ram[0x02f7];
            if (joined==1 || joined==2)
                input->pad[joined==1 ? 1 : 0]|=start;
        }
        return;
    }
    input->pad[0]=0;
    input->pad[1]=0;
    if (match_pulse(130) || match_pulse(261))
        input->pad[0]=start;
    else if (teams == 2 && match_pulse(243))
        input->pad[0]=right;
    if (teams == 1 && umk3_match_tick >= 407 && (umk3_match_tick % 8) < 4) {
        /* The stock P2 join watcher arms shortly after the portraits appear. */
        if (g_ram[0x014d]==14 && g_ram[0x02f7]==1)
            input->pad[1]=start;
    }
}
