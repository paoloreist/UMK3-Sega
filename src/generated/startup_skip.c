/* Authorized Start-to-menu extension, not stock-native recovery.
 * Reuses native completion/fade/return paths. Every redirect stays in its
 * current subroutine; Sega wait returns normally before outer cleanup.
 * Existing native Start flags live in restored guest RAM; no host latch. */
#include "genesis_runtime.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint16_t fighter, grid;
    uint8_t valid, reserved;
} FtPick;

static struct {
    FtPick picked[2][2], retained[2];
    uint8_t enabled;
    uint8_t locked_side;
} ft_selection;

void umk3_ft_reset_picks(void)
{
    memset(&ft_selection,0,sizeof ft_selection);
    const char *ft=getenv("UMK3_ONLINE_FT");
    const char *lock=getenv("UMK3_ONLINE_FT_LOCK");
    const char *teams=getenv("UMK3_ONLINE_TEAM_SIZE");
    unsigned side,f1,g1,f2,g2;
    ft_selection.enabled=ft && atoi(ft)>0;
    if (ft_selection.enabled && lock &&
        sscanf(lock,"%u:%u:%u:%u:%u",&side,&f1,&g1,&f2,&g2)==5 &&
        side>=1 && side<=2 && f1<28 && g1<28 && f2<28 && g2<28) {
        ft_selection.locked_side=side;
        ft_selection.retained[0]=(FtPick){f1,g1,1,0};
        ft_selection.retained[1]=(FtPick){f2,g2,teams && !strcmp(teams,"2"),0};
    }
}
size_t umk3_ft_pick_size(void) { return sizeof ft_selection; }
void umk3_ft_save_picks(void *dest) { memcpy(dest,&ft_selection,sizeof ft_selection); }
void umk3_ft_load_picks(const void *src) { memcpy(&ft_selection,src,sizeof ft_selection); }
void umk3_ft_pick_string(unsigned winner,char *dest,size_t capacity)
{
    const FtPick *team=ft_selection.picked[winner-1];
    const char *teams=getenv("UMK3_ONLINE_TEAM_SIZE");
    if (!team[0].valid || (teams && !strcmp(teams,"2") && !team[1].valid))
        snprintf(dest,capacity,"-");
    else
        snprintf(dest,capacity,"%u:%u:%u:%u:%u",winner,team[0].fighter,team[0].grid,
                 team[1].fighter,team[1].grid);
}

uint32_t umk3_startup_prepare(uint32_t pc)
{
    if (pc==0xdc3c || pc==0xd9c0) {
        /* The second selector on each side has its own native cursor slot.
         * Return the original no-action result only for a duplicate pick.
         * A direction still gets the stock movement path. */
        const char *online=getenv("UMK3_ONLINE_START_MENU");
        const int mode=m68k_read8(0xff02e2);
        if (online && strcmp(online,"1")==0 && m68k_read16(0xff014c)==14 && mode<=1) {
            const uint32_t obj=g_cpu.A[0]&0xffffffu;
            if (obj>=0xff0000u && obj<=0xffffd4u) {
                const uint32_t cursor=m68k_read32(obj+0x28);
                if (cursor==0xff0126 || cursor==0xff0128 || cursor==0xff012a || cursor==0xff012c) {
                    const uint32_t pad=m68k_read32(obj+8);
                    if (pad==0xff01fa || pad==0xff0202) {
                        const unsigned side=(cursor&2u) ? 0 : 1;
                        const unsigned member=cursor>=0xff012a;
                        const uint32_t input=m68k_read32(pad);
                        const int confirm=(input&0x770) && !(input&0x0f);
                        if (pc==0xdc3c && ft_selection.locked_side==side+1 && ft_selection.retained[member].valid) {
                            if (m68k_read8(0xff02f7)!=3)
                                return 0xdcce;
                            const FtPick pick=ft_selection.retained[member];
                            m68k_write16(cursor,pick.fighter);
                            m68k_write16(obj+0x3e,pick.grid);
                            m68k_write16(obj+0x2e,m68k_read16(0xdf68+4*pick.grid));
                            m68k_write16(obj+0x30,m68k_read16(0xdf6a+4*pick.grid));
                            ft_selection.picked[side][member]=pick;
                            return 0xdcc6;
                        }
                        if (confirm || pc==0xd9c0) {
                            const uint16_t fighter=m68k_read16(cursor);
                            const uint16_t grid=m68k_read16(obj+0x3e);
                            if (mode==1 && member && fighter==m68k_read16(cursor-4)) {
                                if (pc==0xdc3c)
                                    return 0xdcce;
                                m68k_write16(0xffa038,0);
                                return 0xd8f8;
                            }
                            if (ft_selection.enabled && grid<28 && fighter<28)
                                ft_selection.picked[side][member]=(FtPick){fighter,grid,1,0};
                        }
                    }
                }
            }
        }
        return pc;
    }
    switch(pc) {
    case 0xe8f0:case 0xe99c:case 0x5c6b6:case 0x5c748:
    case 0x61b8e:case 0x61bbe:
    case 0x5c714:case 0x5c78c:case 0x5c822:case 0x5c904:break;
    default:return pc;
    }
    /* These environment settings are fixed by the launcher per process.
     * Never cache pad state or the live skip request in RAM. */
    static int stock_intro = -1, online_intro = 0;
    if (stock_intro < 0) {
        const char *opt = getenv("UMK3_ONLINE_START_MENU");
        online_intro = opt && strcmp(opt,"1")==0;
        stock_intro = getenv("UMK3_STARTUP_STOCK") != NULL;
    }
    if (stock_intro) return pc;
    uint32_t held=(m68k_read32(0xff01fa)|m68k_read32(0xff0202))&0x80;
    unsigned pending=m68k_read8(0xffd654);
    if(pc==0x61b8e || pc==0x61bbe) {
        /* Williams has its own nested delay. Its only stock caller is
         * 5C742; verify this live return so combat cannot claim this policy. */
        static const unsigned char wait[]={0x0c,0x79,0,0xf0,0,0xff,0xd6,0x42};
        static const unsigned char fade[]={0x0c,0x79,0,0x3c,0,0xff,0xd6,0x42};
        if(m68k_read32(g_cpu.A[7])==0x5c748 &&
           !memcmp(g_rom+pc,pc==0x61b8e?wait:fade,8) && (held||pending)) {
            m68k_write8(0xffd654,1);m68k_write8(0xff021e,1);
            m68k_write16(0xffd642,pc==0x61b8e?0xf0:0x3c);
        }
    } else if(pc==0x5c748) {
        static const unsigned char code[]={0x4e,0xb9,0,5,0xca,0x4a};
        if(pending && m68k_read8(0xff021e) && !memcmp(g_rom+pc,code,6))return 0x5c92c;
    } else if(pc==0xe8f0) {
        static const unsigned char code[]={0x30,0x39,0,0xff,0xd6,0x4e};
        /* An online session may skip the opening logos at power-on. Set the
         * existing intro request, without synthesizing Start in the menu. */
        if(!memcmp(g_rom+pc,code,sizeof code) &&
           (held||pending||online_intro)) {
            m68k_write8(0xffd654,1);m68k_write8(0xff021e,1);
            m68k_write16(0xffd64e,0); /* Finish this native Sega delay. */
        }
    } else if(pc==0xe99c) {
        static const unsigned char code[]={0x30,0x3c,0,3};
        if(!memcmp(g_rom+pc,code,sizeof code) && pending)return 0xe9da;
    } else if(pc==0x5c6b6) {
        static const unsigned char code[]={0x42,0x39,0,0xff,2,0xa4};
        if(!memcmp(g_rom+pc,code,sizeof code) && pending && m68k_read8(0xff021e))return 0x5c92c;
    } else if(pc==0x5c714 || pc==0x5c78c || pc==0x5c822) {
        static const unsigned char move[]={0x30,0x39,0,0xff,0xd6,0x42};
        static const unsigned char test[]={0x4a,0x39,0,0xff,0xd6,0x54};
        const unsigned char *code=pc==0x5c714?move:test;
        if(!memcmp(g_rom+pc,code,6) && (held||pending))return 0x5c92c;
    } else {
        static const unsigned char code[]={0x2e,0x0d,0x67,0x02};
        if(!memcmp(g_rom+pc,code,sizeof code) && held) {
            m68k_write8(0xff021e,1);m68k_write8(0xffe7c2,2);
        }
    }
    return pc;
}

#if UMK3_AOT_ONLY
/* The host presses Start during an unattended bout while its normal
 * return-to-menu path is still available. Use guest state so resets,
 * pause, speed changes and restored states do not move the exit point. */
int umk3_demo_auto_start(const uint8_t ram[65536])
{
    if (getenv("LNG_SCRIPT") && getenv("LNG_TEST_HIDDEN") && getenv("UMK3_QA_DEMO_COMPLETA"))
        return 0;
    const unsigned tick = ((unsigned)ram[0x9f70] << 8) | ram[0x9f71];
    return ram[0x2e2] == 0
        && (ram[0x2ec] | ram[0x2ed] | ram[0x2ee] | ram[0x2ef]) == 0
        && memcmp(ram + 0xf218, "\x00\xff\xc4\xd4", 4) == 0
        && memcmp(ram + 0xf38a, "\x00\xff\xc5\x20", 4) == 0
        && memcmp(ram + 0xf220, "\x00\xff\xa1\x06", 4) == 0
        && memcmp(ram + 0xf392, "\x00\xff\xa1\xc0", 4) == 0
        && tick >= 96 && (tick & 15u) < 3;
}
#endif
