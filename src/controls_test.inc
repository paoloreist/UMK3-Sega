/* Contract tests use SDL virtual devices without disconnecting real hardware. */
extern int umk3_relay_owner(const uint8_t *,int,int);
extern void umk3_relay_route(const uint8_t *,int,uint16_t *,uint8_t *);
static int self_test(const char *path)
{
    int checks=0,failures=0;FILE *out=fopen(path,"wb");if(!out)return 2;
#define CHECK(e) do{checks++;if(!(e)){failures++;fprintf(out,"FAIL %d %s\n",__LINE__,#e);}}while(0)
    input_map_init_defaults();app_config_defaults();
    for(int p=0;p<4;p++)for(int b=0;b<GB_COUNT;b++)CHECK(!(g_input_map.p[p].key[b] && g_input_map.p[p].pad[b].kind));
    for(int p=0;p<4;p++){input_map_preset(p,p&1);g_input_map.p[p].controller_slot=3-p;}
    g_app_config.relay_four_players=1;g_app_config.volume=73;
    InputMap expected=g_input_map;char ini[MAX_PATH];snprintf(ini,sizeof ini,"%s.ini",path);
    CHECK(app_config_save(ini));input_map_init_defaults();g_app_config.relay_four_players=0;
    CHECK(app_config_load(ini));CHECK(!memcmp(&expected,&g_input_map,sizeof expected));CHECK(g_app_config.relay_four_players && g_app_config.volume==73);
    FILE *f=fopen(ini,"wb");CHECK(f!=NULL);if(f){fprintf(f,"[input.p1]\ndevice=3\nkey.A=29\npad.A=button:1\n[input.p2]\ndevice=2\nkey.A=17\npad.A=button:2\n");fclose(f);}
    input_map_init_defaults();CHECK(app_config_load(ini));
    CHECK(g_input_map.p[0].key[GB_A]==29 && !g_input_map.p[0].pad[GB_A].kind);
    CHECK(!g_input_map.p[1].key[GB_A] && g_input_map.p[1].pad[GB_A].kind==GP_BIND_BUTTON);
    player=0;capture=GB_A;assign_pad((GamepadBind){GP_BIND_BUTTON,SDL_CONTROLLER_BUTTON_B,0});
    CHECK(!g_input_map.p[0].key[GB_A] && g_input_map.p[0].pad[GB_A].kind==GP_BIND_BUTTON);
    capture=GB_A;assign_key(SDL_SCANCODE_Z);CHECK(g_input_map.p[0].key[GB_A]==SDL_SCANCODE_Z && !g_input_map.p[0].pad[GB_A].kind);
    capture=GB_C;assign_key(SDL_SCANCODE_Z);CHECK(!g_input_map.p[0].key[GB_A] && g_input_map.p[0].key[GB_C]==SDL_SCANCODE_Z);
    capture=GB_C;assign_key(0);CHECK(!g_input_map.p[0].key[GB_C] && !g_input_map.p[0].pad[GB_C].kind);
    CHECK(key_scancode(VK_SHIFT,0x360000)==SDL_SCANCODE_RSHIFT);
    CHECK(key_scancode('Z',0x2c0000)==SDL_SCANCODE_Z);
    CHECK(key_scancode(VK_RETURN,0x011c0000)==SDL_SCANCODE_KP_ENTER);
    CHECK(reserved(SDL_SCANCODE_TAB) && reserved(SDL_SCANCODE_F7));
    input_map_init_defaults();
    for(int p=0;p<4;p++){
        input_map_preset(p,0);unsigned char snapshot[SDL_NUM_SCANCODES]={0};
        for(int b=0;b<GB_COUNT;b++){
            int sc=g_input_map.p[p].key[b];snapshot[sc]=1;
            CHECK(input_map_keyboard_snapshot(p,snapshot,sizeof snapshot)==input_button_bit((GenesisButton)b));snapshot[sc]=0;
        }
    }
    int index[4];SDL_Joystick *joy[4]={0};
    for(int p=0;p<4;p++){
        index[p]=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,SDL_CONTROLLER_AXIS_MAX,SDL_CONTROLLER_BUTTON_MAX,0);CHECK(index[p]>=0);
        if(index[p]>=0)joy[p]=SDL_JoystickOpen(index[p]);CHECK(joy[p]!=NULL);
        if(joy[p])for(int a=4;a<=5;a++)SDL_JoystickSetVirtualAxis(joy[p],a,-32768);
    }
    gamepad_init_players(6);
    for(int p=0;p<4;p++){
        input_map_preset(p,1);int slot=-1;
        for(int j=0;j<6;j++)if(joy[p] && gamepad_slot_instance(j)==SDL_JoystickInstanceID(joy[p]))slot=j;
        CHECK(slot>=0);g_input_map.p[p].controller_slot=slot;
        fprintf(out,"virtual P%d slot=%d\n",p+1,slot);
    }
    for(int p=0;p<4;p++)if(joy[p]){
        CHECK(gamepad_player_connected(p));
        for(int b=0;b<GB_COUNT;b++){
            GamepadBind bind=g_input_map.p[p].pad[b];
            if(bind.kind==GP_BIND_AXIS)SDL_JoystickSetVirtualAxis(joy[p],bind.code,25000);
            else SDL_JoystickSetVirtualButton(joy[p],bind.code,1);
            SDL_JoystickUpdate();SDL_GameControllerUpdate();
            CHECK(input_current_mask(p)==input_button_bit((GenesisButton)b));
            for(int q=0;q<4;q++)if(q!=p)CHECK(input_current_mask(q)==0);
            if(bind.kind==GP_BIND_AXIS)SDL_JoystickSetVirtualAxis(joy[p],bind.code,-32768);
            else SDL_JoystickSetVirtualButton(joy[p],bind.code,0);
            SDL_JoystickUpdate();SDL_GameControllerUpdate();CHECK(input_current_mask(p)==0);
        }
        /* Unassigned stick is inert; assigning a key replaces a pad button. */
        SDL_JoystickSetVirtualAxis(joy[p],SDL_CONTROLLER_AXIS_LEFTX,30000);SDL_JoystickUpdate();SDL_GameControllerUpdate();CHECK(input_current_mask(p)==0);
        SDL_JoystickSetVirtualAxis(joy[p],SDL_CONTROLLER_AXIS_LEFTX,0);
        player=p;capture=GB_A;assign_key(SDL_SCANCODE_Z);
        SDL_JoystickSetVirtualButton(joy[p],SDL_CONTROLLER_BUTTON_B,1);SDL_JoystickUpdate();SDL_GameControllerUpdate();CHECK(input_current_mask(p)==0);
        SDL_JoystickSetVirtualButton(joy[p],SDL_CONTROLLER_BUTTON_B,0);
    }
    gamepad_shutdown();for(int p=3;p>=0;p--)if(joy[p]){SDL_JoystickClose(joy[p]);SDL_JoystickDetachVirtual(index[p]);}
    uint8_t ram[65536]={0};ram[0x14d]=0x12;ram[0x2e2]=1;ram[0x2ed]=ram[0x2ef]=1;
    /* All 4 roles can hold opposing inputs concurrently; reserve ownership is
     * per side, independent of character identity and restored without latches. */
    for(int enabled=0;enabled<2;enabled++)for(int a=0;a<3;a++)for(int b=0;b<3;b++)for(int repeat=0;repeat<2;repeat++){
        ram[0xa028]=a;ram[0xa029]=b;ram[0x127]=ram[0x129]=23;
        uint16_t pads[6]={1,2,4,8,16,32};uint8_t types[4]={0,1,1,0};
        umk3_relay_route(ram,enabled,pads,types);
        CHECK(pads[0]==(enabled && a==1?4:1));CHECK(pads[1]==(enabled && b==1?8:2));
        CHECK(types[0]==(enabled && a==1?1:0));CHECK(types[1]==(enabled && b==1?0:1));CHECK(pads[2]==4 && pads[3]==8);
    }
    ram[0xa028]=ram[0xa029]=1;
    const int gates[]={0x14d,0x2e2,0x2ed,0x2ef};
    for(int i=0;i<4;i++){int v=ram[gates[i]];ram[gates[i]]=0;CHECK(umk3_relay_owner(ram,1,0)==0 && umk3_relay_owner(ram,1,1)==1);ram[gates[i]]=v;}
    fprintf(out,"checks=%d failures=%d\n",checks,failures);fclose(out);return failures?1:0;
#undef CHECK
}
