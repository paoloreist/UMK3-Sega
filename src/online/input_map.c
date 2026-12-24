extern int chat_key_block(int);
/*
 * input_map.c — per-player Genesis controller binding model (see input_map.h).
 */
#include "input_map.h"
#include "gamepad.h"

#include <SDL2/SDL.h>
#include <string.h>

InputMap g_input_map;

/* GPAD_* hardware bit per logical button. MUST stay in sync with the GPAD_*
 * enum in video/genesis_bus.h (mirrored here so shared code needn't include the
 * own-backend bus header). High nibble (X/Y/Z/Mode) is the 6-button extension. */
static const uint16_t k_btn_bit[GB_COUNT] = {
    /* UP   */ 0x0001, /* DOWN */ 0x0002, /* LEFT */ 0x0004, /* RIGHT */ 0x0008,
    /* A    */ 0x0040, /* B    */ 0x0010, /* C    */ 0x0020, /* START */ 0x0080,
    /* X    */ 0x0100, /* Y    */ 0x0200, /* Z    */ 0x0400, /* MODE  */ 0x0800,
    /* RUN2 */ 0x0200, /* BLOCK2 */ 0x0010,
};

static const char *k_btn_name[GB_COUNT] = {
    "Up", "Down", "Left", "Right",
    "A", "B", "C", "Start",
    "X", "Y", "Z", "Mode",
    "Run2", "Block2",
};

uint16_t input_button_bit(GenesisButton b)  { return (b >= 0 && b < GB_COUNT) ? k_btn_bit[b] : 0; }
const char *input_button_name(GenesisButton b) { return (b >= 0 && b < GB_COUNT) ? k_btn_name[b] : "?"; }

void input_map_init_defaults(void)
{
    memset(&g_input_map,0,sizeof g_input_map);
    for(int p=0;p<INPUT_MAX_PLAYERS;p++){
        g_input_map.p[p].controller_slot=p;input_map_preset(p,p>=2);
    }
}

void input_map_preset(int player,int use_gamepad)
{
    if(player<0 || player>=INPUT_MAX_PLAYERS)return;
    PlayerInput *p=&g_input_map.p[player];
    static const int buttons[]={11,12,13,14,1,0,2,6,3,9,10,4};
    static const int key1[]={82,81,80,79,29,27,6,40,4,22,7,42,225,224};
    static const int key2[]={12,14,13,15,17,16,54,229,24,18,19,56,228,51};
    memset(p->key,0,sizeof p->key);memset(p->pad,0,sizeof p->pad);
    p->device=INPUT_DEV_BOTH;p->pad_type=PAD_6BUTTON;p->deadzone_pct=25;
    for(int b=0;b<GB_COUNT;b++) {
        if(!use_gamepad)p->key[b]=(player&1?key2:key1)[b];
        else if(b<12)p->pad[b]=(GamepadBind){GP_BIND_BUTTON,buttons[b],0};
        else p->pad[b]=(GamepadBind){GP_BIND_AXIS,b==GB_RUN2?5:4,1};
    }
}
void input_map_normalize(void)
{
    for(int p=0;p<INPUT_MAX_PLAYERS;p++) {
        PlayerInput *pi=&g_input_map.p[p];
        if(pi->controller_slot<0 || pi->controller_slot>=INPUT_MAX_PLAYERS)pi->controller_slot=p;
        if(pi->deadzone_pct<1)pi->deadzone_pct=1;
        if(pi->deadzone_pct>90)pi->deadzone_pct=90;
        pi->pad_type=pi->pad_type==PAD_3BUTTON?PAD_3BUTTON:PAD_6BUTTON;
        for(int b=0;b<GB_COUNT;b++) {
            GamepadBind *v=&pi->pad[b];
            if(pi->key[b]<0 || pi->key[b]>=SDL_NUM_SCANCODES)pi->key[b]=0;
            if(v->kind==GP_BIND_BUTTON && (v->code<0 || v->code>=SDL_CONTROLLER_BUTTON_MAX))memset(v,0,sizeof *v);
            else if(v->kind==GP_BIND_AXIS && (v->code<0 || v->code>=SDL_CONTROLLER_AXIS_MAX || (v->axis_dir!=1 && v->axis_dir!=-1)))memset(v,0,sizeof *v);
            else if(v->kind!=GP_BIND_AXIS && v->kind!=GP_BIND_BUTTON)memset(v,0,sizeof *v);
            if(pi->device==INPUT_DEV_GAMEPAD)pi->key[b]=0;
            else if(pi->device==INPUT_DEV_KEYBOARD || pi->key[b])memset(v,0,sizeof *v);
        }
        if(pi->device!=INPUT_DEV_NONE)pi->device=INPUT_DEV_BOTH;
    }
}

uint16_t input_map_key_mask(int player)
{
    int count=0;
    const Uint8 *ks=SDL_GetKeyboardState(&count);
    return input_map_keyboard_snapshot(player,ks,count);
}

uint16_t input_map_keyboard_snapshot(int player, const uint8_t *ks, int count)
{
    if (player < 0 || player >= INPUT_MAX_PLAYERS) return 0;
    if (!ks) return 0;
    const PlayerInput *pi = &g_input_map.p[player];
    uint16_t m = 0;
    for (int b = 0; b < GB_COUNT; b++) {
        int sc = pi->key[b];
        if (pi->pad_type != PAD_6BUTTON && ((b>=GB_X && b<=GB_MODE) || b==GB_RUN2)) continue;
        if (sc > 0 && sc < count && ks[sc] && !chat_key_block(sc))
            m |= k_btn_bit[b];
    }
    return m;
}

uint16_t input_current_mask(int player)
{
    if (player < 0 || player >= INPUT_MAX_PLAYERS) return 0;
    const PlayerInput *pi = &g_input_map.p[player];
    uint16_t m = 0;
    if (pi->device & INPUT_DEV_KEYBOARD) m |= input_map_key_mask(player);
    if (pi->device & INPUT_DEV_GAMEPAD)  m |= gamepad_player_mask(player);
    return m;
}

cc_bool input_player_enabled(int player)
{
    if (player < 0 || player >= INPUT_MAX_PLAYERS) return cc_false;
    return g_input_map.p[player].device != INPUT_DEV_NONE ? cc_true : cc_false;
}

cc_bool input_player_connected(int player)
{
    if (player < 0 || player >= INPUT_MAX_PLAYERS) return cc_false;
    const PlayerInput *pi=&g_input_map.p[player];
    if(!pi->device)return cc_false;
    for(int b=0;b<GB_COUNT;b++)if(pi->key[b])return cc_true;
    return gamepad_player_connected(player)?cc_true:cc_false;
}
