/* Silent integration fixture. Only compiled into the private test executable. */
static void test_window(void);
#define UMK3_CONTROLS_TEST_WINDOW 1
#define main run_editor
#include "controls_ui.inc"
#undef main

static int tests=0,failures=0;
static FILE *logfile;
static SDL_Joystick *joy;
static int joyidx=-1;
static int mode=0;
#define VERIFY(test) do{tests++;if(!(test)){failures++;fprintf(logfile,"FAIL %i %s\n",__LINE__,#test);fflush(logfile);}}while(0)
static void click(int id){SendMessageW(GetDlgItem(win,id),BM_CLICK,0,0);}
static void select_item(int id,int idx){
    SendDlgItemMessageW(win,id,CB_SETCURSEL,idx,0);
    SendMessageW(win,WM_COMMAND,MAKEWPARAM(id,CBN_SELCHANGE),(LPARAM)GetDlgItem(win,id));
}
static void screenshot(const char *filename){
    RECT r;GetClientRect(win,&r);
    HDC screen=GetDC(win),dc=CreateCompatibleDC(screen);
    BITMAPINFO b={0};b.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    b.bmiHeader.biWidth=r.right;b.bmiHeader.biHeight=-r.bottom;
    b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;b.bmiHeader.biCompression=BI_RGB;
    void *bits=NULL;HBITMAP bm=CreateDIBSection(screen,&b,DIB_RGB_COLORS,&bits,NULL,0);
    HGDIOBJ old=SelectObject(dc,bm);
    SendMessageW(win,WM_PRINTCLIENT,(WPARAM)dc,PRF_CLIENT);
    for(HWND c=GetWindow(win,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){
        if(!(GetWindowLongW(c,GWL_STYLE)&WS_VISIBLE))continue;
        RECT cr;GetWindowRect(c,&cr);MapWindowPoints(NULL,win,(LPPOINT)&cr,2);
        int save=SaveDC(dc);SetViewportOrgEx(dc,cr.left,cr.top,NULL);
        IntersectClipRect(dc,0,0,cr.right-cr.left,cr.bottom-cr.top);
        SendMessageW(c,WM_PRINT,(WPARAM)dc,PRF_CLIENT|PRF_NONCLIENT|PRF_ERASEBKGND|PRF_CHILDREN);
        RestoreDC(dc,save);
    }
    GdiFlush();
    FILE *fp=fopen(filename,"wb");VERIFY(fp);
    if(fp){
        BITMAPFILEHEADER h={0};h.bfType=0x4d42;h.bfOffBits=sizeof(h)+sizeof(b.bmiHeader);
        h.bfSize=h.bfOffBits+r.right*r.bottom*4;
        fwrite(&h,1,sizeof h,fp);fwrite(&b.bmiHeader,1,sizeof b.bmiHeader,fp);
        fwrite(bits,4,r.right*r.bottom,fp);fclose(fp);
    }
    SelectObject(dc,old);DeleteObject(bm);DeleteDC(dc);ReleaseDC(win,screen);
}
static void pump(int n){while(n-->0){SDL_JoystickUpdate();SDL_GameControllerUpdate();poll_pad();}}
static void plug(void){
    joyidx=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,SDL_CONTROLLER_AXIS_MAX,SDL_CONTROLLER_BUTTON_MAX,0);
    VERIFY(joyidx>=0);
    joy=SDL_JoystickOpen(joyidx);VERIFY(joy!=NULL);
    for(int i=4;i<6;i++)SDL_JoystickSetVirtualAxis(joy,i,-32768);
    pump(4);
    VERIFY(controllers[0]!=NULL);
}
static void unplug(void){
    SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(joyidx);joy=NULL;pump(3);VERIFY(controllers[0]==NULL);
}
static void set_pad(GamepadBind g,int down){
    if(g.kind==GP_BIND_AXIS)SDL_JoystickSetVirtualAxis(joy,g.code,down?g.axis_dir*31000:g.code>=4?-32768:0);
    else SDL_JoystickSetVirtualButton(joy,g.code,down);
}
static void test_window(void){
    VERIFY(!IsWindowVisible(win));
    PlayerInput *p=&g_input_map.p[0];
    if(mode==1){
        VERIFY(online_settings && !IsWindowEnabled(type_box) && !IsWindowEnabled(relay_box));
        int type=p->pad_type;
        click(LOAD_PAD);VERIFY(p->pad_type==type);
        click(GUIDE);VERIFY(guide.active);
        capture_key('Q',0);click(SKIP_STEP);capture_key('E',0);
        while(guide.active)click(SKIP_STEP);
        VERIFY(p->key[GB_UP]==SDL_SCANCODE_Q && p->key[GB_LEFT]==SDL_SCANCODE_E);
        screenshot("online.bmp");click(SAVE);return;
    }
    if(mode==2){
        click(GUIDE);capture_key('R',0);click(ABORT_STEP);click(DISCARD);return;
    }
    if(mode==3){
        VERIFY(embedded && !online_settings);click(GUIDE);
        for(int n=0;n<GB_COUNT;n++)capture_key('A'+n,0);
        VERIFY(!guide.active && p->key[GB_A]==SDL_SCANCODE_E);
        click(SAVE);return;
    }
    if(mode==4){click(LOAD_KEYS);click(ROW+GB_A);capture_key('V',0);click(DISCARD);return;}
    VERIFY(!online_settings && IsWindowEnabled(type_box));
    select_item(TYPE,PAD_6BUTTON);click(LOAD_KEYS);
    screenshot("inicio.bmp");
    click(ROW+GB_C);VERIFY(capture==GB_C && !guide.active);
    capture_key('V',0);VERIFY(capture<0 && p->key[GB_C]==SDL_SCANCODE_V);
    PlayerInput prior=*p;
    click(GUIDE);VERIFY(guide.active && guide.count==14 && capture==GB_UP && !IsWindowEnabled(player_box));
    VERIFY(!IsWindowEnabled(GetDlgItem(win,SAVE)));
    capture_key(VK_TAB,0);capture_key(VK_F9,0);VERIFY(!guide.index && notice_error);
    capture_key('V',0);VERIFY(guide.index==1 && p->key[GB_C]==0);
    capture_key('V',1L<<30);VERIFY(guide.index==1 && !notice_error);
    capture_key('V',0);VERIFY(guide.index==1 && notice_error);
    click(BACK_STEP);VERIFY(!guide.index && !memcmp(&prior,p,sizeof prior));
    click(SKIP_STEP);VERIFY(guide.index==1 && p->key[GB_UP]==prior.key[GB_UP]);
    capture_key(VK_DELETE,0);VERIFY(guide.index==2 && !p->key[GB_DOWN]);
    capture_key(VK_ESCAPE,0);VERIFY(!guide.active && capture<0 && !memcmp(&prior,p,sizeof prior));
    click(GUIDE);for(int i=0;i<GB_COUNT;i++){VERIFY(capture==i);capture_key('A'+i,0);}
    VERIFY(!guide.active && capture<0 && IsWindowEnabled(GetDlgItem(win,SAVE)));
    for(int i=0;i<GB_COUNT;i++)VERIFY(p->key[i]==SDL_SCANCODE_A+i && !p->pad[i].kind);
    select_item(TYPE,PAD_3BUTTON);click(GUIDE);
    VERIFY(guide.count==9 && !IsWindowEnabled(bindings[GB_X]));
    for(int i=0;i<9;i++){VERIFY(capture==(i==8?GB_BLOCK2:i));click(SKIP_STEP);}
    VERIFY(capture<0 && !guide.active);
    select_item(TYPE,PAD_6BUTTON);click(LOAD_PAD);
    plug();
    click(GUIDE);
    GamepadBind up={GP_BIND_AXIS,SDL_CONTROLLER_AXIS_LEFTY,-1};
    set_pad(up,1);pump(8);VERIFY(guide.index==0);
    set_pad(up,0);pump(3);set_pad(up,1);pump(8);VERIFY(guide.index==1 && p->pad[0].axis_dir==-1);
    set_pad(up,0);pump(4);unplug();VERIFY(guide.index==1);
    plug();click(ABORT_STEP);
    PlayerInput preset=*p;
    click(GUIDE);pump(4);
    for(int b=0;b<GB_COUNT;b++){
        VERIFY(capture==b);set_pad(preset.pad[b],1);pump(8);
        VERIFY(capture==(b==GB_COUNT-1?-1:b+1));
        if(capture==GB_A)screenshot("guia.bmp");
        set_pad(preset.pad[b],0);pump(3);
    }
    VERIFY(!guide.active && !memcmp(p,&preset,sizeof preset));
    screenshot("hecho.bmp");
    /* One live input can replace another and the other players keep their maps. */
    click(ROW+GB_A);capture_key('M',0);
    VERIFY(!p->pad[GB_A].kind && p->key[GB_A]==SDL_SCANCODE_M);
    click(ROW+GB_START);pump(4);set_pad(up,1);pump(5);set_pad(up,0);pump(4);
    VERIFY(p->pad[GB_START].kind==GP_BIND_AXIS && p->pad[GB_START].axis_dir==-1);
    click(ROW+GB_START);capture_key(VK_RETURN,0);
    for(int i=1;i<4;i++){
        select_item(PLAYER,i);VERIFY(player==i);
        select_item(SLOT,i);select_item(TYPE,PAD_6BUTTON);click(GUIDE);
        for(int j=0;j<GB_COUNT;j++)capture_key('A'+(i+j)%26,0);
        VERIFY(capture==-1 && !guide.active);
        for(int j=0;j<GB_COUNT;j++)VERIFY(g_input_map.p[i].key[j]==SDL_SCANCODE_A+(i+j)%26);
    }
    select_item(PLAYER,0);
    VERIFY(p->key[GB_A]==SDL_SCANCODE_M && p->key[GB_START]==SDL_SCANCODE_RETURN);
    SetDlgItemInt(win,DEADZONE,99,0);click(GUIDE);VERIFY(notice_error && capture<0);
    SetDlgItemInt(win,DEADZONE,21,0);
    unplug();click(SAVE);VERIFY(done && saved==1);
}
int main(int argc,char **argv){
    logfile=fopen("guide.log","wb");if(!logfile)return 1;
    /* test_window replaces only the modal loop. All controls and WM_COMMAND handlers are real. */
    char *arg[]={"UMK3Controls.exe","--launcher",NULL};
    int rc=run_editor(2,arg);
    VERIFY(rc==23);
    InputMap snapshot=g_input_map;
    input_map_init_defaults();VERIFY(app_config_load(settings) && !memcmp(&snapshot,&g_input_map,sizeof snapshot));
    VERIFY(g_input_map.p[0].deadzone_pct==21);
    char fname[1024];snprintf(fname,sizeof fname,"%s",settings);
    mode=2;VERIFY(run_editor(2,arg)==0);VERIFY(!memcmp(&snapshot,&g_input_map,sizeof snapshot));
    mode=1;char *remote[]={"UMK3Controls.exe","--online-settings",fname,NULL};
    VERIFY(run_editor(3,remote)==23);
    input_map_init_defaults();VERIFY(app_config_load(fname) && g_input_map.p[0].key[GB_UP]==SDL_SCANCODE_Q);
    SDL_SetMainReady();VERIFY(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER));
    SDL_Window *owner=SDL_CreateWindow("test",0,0,320,240,SDL_WINDOW_HIDDEN);
    VERIFY(owner!=NULL);online_settings=0;
    mode=3;VERIFY(umk3_controls_open(owner,fname)==1);
    snapshot=g_input_map;
    mode=4;VERIFY(umk3_controls_open(owner,fname)==0 && !memcmp(&snapshot,&g_input_map,sizeof snapshot));
    SDL_DestroyWindow(owner);SDL_Quit();
    fprintf(logfile,"checks=%d failures=%d\n",tests,failures);fclose(logfile);
    return failures?1:0;
}
