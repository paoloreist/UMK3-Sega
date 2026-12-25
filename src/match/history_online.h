/* Observer only. Read the same confirmed stream as match_score, including
 * Free Play, without changing the online rules or rollback state. */
struct history_frame {
    uint32_t tick;
    uint8_t scene, mode, joined, start, wins[2], picks[4];
};
static struct history_frame hist_ring[512];
static struct {
    uint32_t next, last_win;
    unsigned seen, armed, start_run, run[2], base[2], announced;
} hist;

static void history_reset(void) {
    memset(hist_ring,0,sizeof hist_ring);
    memset(&hist,0,sizeof hist);
    hist.next=1;
}

static void history_sample(uint32_t tick) {
    if (tick < hist.next) return;
    struct history_frame *p=&hist_ring[tick%512];
    p->tick=tick;
    p->scene=g_ram[0x014d]; p->joined=g_ram[0x02f7]; p->mode=g_ram[0x02e2];
    p->start=g_ram[0xf543];
    for(unsigned i=0;i<2;i++) p->wins[i]=g_ram[0x029b+2*i];
    for(unsigned i=0;i<4;i++) p->picks[i]=g_ram[0x0127+2*i];
}

static void history_confirm(uint32_t thru) {
    for (; hist.next<=thru; hist.next++) {
        const struct history_frame *p=&hist_ring[hist.next%512];
        if(p->tick!=hist.next) return;
        if (p->scene==14) {
            hist.seen=hist.armed=hist.announced=0;
            hist.start_run=hist.run[0]=hist.run[1]=0;
        }
        if(p->scene==18 && p->joined==3 && !hist.seen) {
            hist.seen=1;
            fprintf(stderr,"UMK3_HISTORY play tick=%u mode=%u p1=%u,%u p2=%u,%u\n",
                hist.next,p->mode,p->picks[0],p->picks[2],p->picks[1],p->picks[3]);
        }
        if(!hist.seen || hist.announced) continue;
        hist.start_run=p->start==1 ? hist.start_run+1 : 0;
        const int opening=hist.start_run>=30;
        for(unsigned i=0;i<2;i++) {
            if (opening) hist.base[i]=p->wins[i];
            hist.run[i]=!opening && p->wins[i]>hist.base[i] ? hist.run[i]+1 : 0;
        }
        if(!hist.armed) {hist.armed=opening;continue;}
        const int left=hist.run[0]>=30, right=hist.run[1]>=30;
        if(hist.next-hist.last_win>300 && left!=right) {
            hist.announced=1;
            hist.last_win=hist.next;
            fprintf(stderr,"UMK3_HISTORY result tick=%u winner=%u\n",hist.next,right?2:1);
        }
    }
}

