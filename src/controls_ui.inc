/* One mapper for the launcher, paused local games and the live online helper. */
#define SDL_MAIN_HANDLED
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "input_map.h"
#include "app_config.h"
#include "gamepad.h"

enum { SAVE=1, DISCARD, LOAD_KEYS, LOAD_PAD, GUIDE, BACK_STEP, SKIP_STEP, ABORT_STEP,
       PLAYER=10, SLOT, TYPE, DEADZONE, RELAY, ROW=100, WIDTH=760, HEIGHT=599 };
static HWND win,player_box,slot_box,type_box,dead_box,relay_box,bindings[GB_COUNT];
static int player,capture=-1,neutral_frames,done,saved,embedded,online_settings;
static char settings[1024];
static SDL_GameController *controllers[4];
static const wchar_t *const actions[GB_COUNT]={
    L"Arriba",L"Abajo",L"Izquierda",L"Derecha",L"Golpe bajo (A)",L"Bloqueo 1 (B)",L"Patada baja (C)",
    L"Start",L"Golpe alto (X)",L"Correr 1 (Y)",L"Patada alta (Z)",L"Mode",L"Correr 2",L"Bloqueo 2"
};
static struct {
    int active,index,count,order[GB_COUNT];
    unsigned mapped;
    PlayerInput before[GB_COUNT];
} guide;
static int scale=100,notice_error,slot_present=-1;
static wchar_t notice[168];
static HFONT normal,bold,small,heading;
static HBRUSH backdrop;
#define PAPER RGB(242,245,250)
#define INK RGB(21,36,61)
#define SOFT RGB(77,95,120)
#define WHITE RGB(255,255,255)
#define BLUE RGB(23,89,204)
#define MINT RGB(11,116,84)
#define OUTLINE RGB(207,217,232)
#define GOLD RGB(255,210,84)
#define LEN(a) (sizeof(a)/sizeof((a)[0]))
static int px(int x){return MulDiv(x,scale,100);}
static HFONT typeface(int size,int weight){
    return CreateFontW(-px(size),0,0,0,weight,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
}
static RECT box(int x,int y,int w,int h){
    RECT r={px(x),px(y),px(x+w),px(y+h)};return r;
}
static void fill(HDC dc,RECT r,COLORREF color){
    SetDCBrushColor(dc,color);FillRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));
}
static void panel(HDC dc,RECT r,COLORREF bg,COLORREF edge,int border){
    HGDIOBJ brush=SelectObject(dc,GetStockObject(DC_BRUSH));
    HPEN pen=CreatePen(PS_SOLID,px(border),edge);
    HGDIOBJ last=SelectObject(dc,pen);
    SetDCBrushColor(dc,bg);
    RoundRect(dc,r.left+1,r.top+1,r.right-1,r.bottom-1,px(11),px(11));
    SelectObject(dc,last);DeleteObject(pen);SelectObject(dc,brush);
}
static void label(HDC dc,HFONT f,COLORREF color,RECT rect,UINT align,const wchar_t *text){
    HGDIOBJ old=SelectObject(dc,f);
    SetBkMode(dc,TRANSPARENT);SetTextColor(dc,color);
    DrawTextW(dc,text,-1,&rect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX|align);
    SelectObject(dc,old);
}
static void utf8(wchar_t *out,int size,const char *s){
    if(!s || !MultiByteToWideChar(CP_UTF8,0,s,-1,out,size))out[0]=0;
}
static int enabled(int b){
    return g_input_map.p[player].pad_type==PAD_6BUTTON || b<GB_X || b==GB_BLOCK2;
}
static void binding_name(int b,wchar_t *out,size_t n){
    PlayerInput *p=&g_input_map.p[player];
    GamepadBind g=p->pad[b];wchar_t buf[72]={0};
    const wchar_t *buttons[]={L"A",L"B",L"X",L"Y",L"Back",L"Guía",L"Start",L"LS",L"RS",L"LB",L"RB",
        L"Cruceta ↑",L"Cruceta ↓",L"Cruceta ←",L"Cruceta →",L"Extra",L"Palanca 1",L"Palanca 2",L"Palanca 3",L"Palanca 4",L"Panel táctil"};
    if(!enabled(b)){swprintf(out,n,L"Solo 6 botones");return;}
    if(p->key[b]){
        utf8(buf,LEN(buf),SDL_GetScancodeName((SDL_Scancode)p->key[b]));
        switch(p->key[b]){
        case SDL_SCANCODE_UP:wcscpy(buf,L"↑");break;case SDL_SCANCODE_DOWN:wcscpy(buf,L"↓");break;
        case SDL_SCANCODE_LEFT:wcscpy(buf,L"←");break;case SDL_SCANCODE_RIGHT:wcscpy(buf,L"→");break;
        case SDL_SCANCODE_RETURN:wcscpy(buf,L"Enter");break;case SDL_SCANCODE_SPACE:wcscpy(buf,L"Espacio");break;
        case SDL_SCANCODE_LSHIFT:wcscpy(buf,L"Shift izq.");break;case SDL_SCANCODE_RSHIFT:wcscpy(buf,L"Shift der.");break;
        case SDL_SCANCODE_LCTRL:wcscpy(buf,L"Ctrl izq.");break;case SDL_SCANCODE_RCTRL:wcscpy(buf,L"Ctrl der.");break;
        }
        swprintf(out,n,L"Tecla  %ls",buf);return;
    }
    if(g.kind==GP_BIND_BUTTON && (unsigned)g.code<LEN(buttons))wcscpy(buf,buttons[g.code]);
    if(g.kind==GP_BIND_AXIS && (unsigned)g.code<6){
        if(g.code>=4)wcscpy(buf,g.code==4?L"LT":L"RT");
        else swprintf(buf,LEN(buf),L"Stick %ls %ls",g.code<2?L"izq.":L"der.",
                      g.code%2?(g.axis_dir<0?L"↑":L"↓"):(g.axis_dir<0?L"←":L"→"));
    }
    if(*buf)swprintf(out,n,L"J%d  ·  %ls",p->controller_slot+1,buf);
    else swprintf(out,n,L"Sin asignar");
}
static void draw_button(const DRAWITEMSTRUCT *d){
    HDC dc=d->hDC;RECT r=d->rcItem;
    int id=d->CtlID,b=id-ROW,pressed=d->itemState&ODS_SELECTED,disabled=d->itemState&ODS_DISABLED;
    wchar_t text[112];
    int top=id>=GUIDE && id<=ABORT_STEP;
    fill(dc,r,top?INK:PAPER);
    if(b>=0 && b<GB_COUNT){
        int active=capture==b,ok=(guide.mapped>>b)&1,usable=enabled(b);
        COLORREF fg=!usable?RGB(133,145,163):active?WHITE:ok?MINT:INK;
        COLORREF bg=!usable?RGB(232,236,243):active?BLUE:ok?RGB(224,247,239):pressed?RGB(222,235,255):WHITE;
        panel(dc,r,bg,active?BLUE:ok?RGB(130,209,182):OUTLINE,1);
        if(active || ok)label(dc,bold,active?GOLD:MINT,box(6,0,22,39),DT_CENTER,active?L"▶":L"✓");
        label(dc,bold,fg,box(30,0,153,39),DT_LEFT,actions[b]);
        binding_name(b,text,LEN(text));
        label(dc,normal,active?WHITE:ok?MINT:usable?SOFT:fg,box(182,0,159,39),DT_RIGHT,active?L"Pulsá ahora":text);
    }else{
        int primary=id==SAVE || id==GUIDE;
        COLORREF bg=disabled?(top?RGB(48,65,86):RGB(222,228,237)):pressed?RGB(194,218,255):
                    id==GUIDE?GOLD:primary?BLUE:top?RGB(47,65,92):WHITE;
        panel(dc,r,bg,top||primary?bg:OUTLINE,1);
        GetWindowTextW(d->hwndItem,text,LEN(text));
        label(dc,bold,disabled?RGB(135,148,167):pressed||id==GUIDE?INK:primary||top?WHITE:INK,r,DT_CENTER,text);
    }
    if((d->itemState&ODS_FOCUS) && !(d->itemState&ODS_NOFOCUSRECT)){
        InflateRect(&r,-px(4),-px(4));DrawFocusRect(dc,&r);
    }
}
static void paint(HDC dc){
    wchar_t buf[188];
    fill(dc,box(0,0,WIDTH,HEIGHT),PAPER);fill(dc,box(0,0,WIDTH,68),INK);
    if(capture<0){
        label(dc,heading,WHITE,box(22,5,525,32),0,L"Controles");
        label(dc,normal,RGB(208,221,243),box(23,34,545,25),0,
              online_settings?L"La pelea sigue. Guardá para aplicar los cambios al volver.":L"Tocá una acción para cambiarla o configurá todas de corrido.");
    }else{
        if(guide.active)swprintf(buf,LEN(buf),L"%d de %d    %ls",guide.index+1,guide.count,actions[capture]);
        else swprintf(buf,LEN(buf),L"Asignar    %ls",actions[capture]);
        label(dc,heading,GOLD,box(22,4,420,32),0,buf);
        label(dc,normal,WHITE,box(23,33,430,25),0,L"Pulsá y soltá una tecla, un botón o una dirección.");
        if(guide.active){
            fill(dc,box(0,64,WIDTH,4),RGB(65,84,116));
            fill(dc,box(0,64,WIDTH*(guide.index+1)/guide.count,4),GOLD);
        }
    }
    label(dc,small,SOFT,box(22,75,156,20),0,L"Jugador");
    label(dc,small,SOFT,box(203,75,254,20),0,L"Joystick asignado");
    label(dc,small,SOFT,box(477,75,119,20),0,L"Mando Sega");
    label(dc,small,SOFT,box(617,75,126,20),0,L"Zona muerta (%)");
    label(dc,small,SOFT,box(413,130,323,28),DT_RIGHT,online_settings?L"El tipo de mando y los relevos quedan fijos.":L"Online usás tus controles de P1.");
    int slot=g_input_map.p[player].controller_slot;
    SDL_GameController *pad=(unsigned)slot<4?controllers[slot]:NULL;
    wchar_t name[115];
    if(pad){
        utf8(name,LEN(name),SDL_GameControllerName(pad));
        swprintf(buf,LEN(buf),L"Joystick %d conectado   ·   %ls",slot+1,name);
    }else swprintf(buf,LEN(buf),L"Joystick %d sin conectar. Podés usar el teclado o conectar el mando ahora.",slot+1);
    label(dc,normal,pad?MINT:SOFT,box(23,476,716,23),0,buf);
    const wchar_t *hint=capture>=0?L"Esc cancela. Supr borra. Tab y F1 a F12 están reservadas.":
        L"Cada acción admite una tecla o un botón del joystick. Podés combinar ambos.";
    label(dc,bold,notice_error?RGB(168,51,24):*notice?BLUE:SOFT,box(23,500,719,24),0,*notice?notice:hint);
    fill(dc,box(0,535,WIDTH,1),OUTLINE);
    label(dc,small,SOFT,box(22,548,111,36),0,L"Valores iniciales");
}
static void refresh(void){
    if(!win)return;
    InvalidateRect(win,NULL,FALSE);
    for(int b=0;b<GB_COUNT;b++)InvalidateRect(bindings[b],NULL,FALSE);
}
static void status(const wchar_t *s,int error){
    swprintf(notice,LEN(notice),L"%ls",s);notice_error=error;
    if(win){RECT r=box(0,499,WIDTH,32);InvalidateRect(win,&r,FALSE);}
}
static void render(void){
    if(!win)return; /* Also used by the headless binding tests. */
    PlayerInput *p=&g_input_map.p[player];
    SendMessage(slot_box,CB_SETCURSEL,p->controller_slot,0);
    SendMessage(type_box,CB_SETCURSEL,p->pad_type,0);
    SetDlgItemInt(win,DEADZONE,p->deadzone_pct,FALSE);
    SendMessage(relay_box,BM_SETCHECK,g_app_config.relay_four_players?BST_CHECKED:BST_UNCHECKED,0);
    int idle=capture<0;
    for(int id=SAVE;id<=LOAD_PAD;id++)EnableWindow(GetDlgItem(win,id),idle);
    for(int id=PLAYER;id<=RELAY;id++)EnableWindow(GetDlgItem(win,id),idle&&(!online_settings||(id!=TYPE&&id!=RELAY)));
    ShowWindow(GetDlgItem(win,GUIDE),idle?SW_SHOWNA:SW_HIDE);
    ShowWindow(GetDlgItem(win,ABORT_STEP),idle?SW_HIDE:SW_SHOWNA);
    ShowWindow(GetDlgItem(win,BACK_STEP),guide.active?SW_SHOWNA:SW_HIDE);
    ShowWindow(GetDlgItem(win,SKIP_STEP),guide.active?SW_SHOWNA:SW_HIDE);
    EnableWindow(GetDlgItem(win,BACK_STEP),guide.index>0);
    for(int b=0;b<GB_COUNT;b++){
        wchar_t a[96],text[144];binding_name(b,a,LEN(a));
        swprintf(text,LEN(text),L"%ls, %ls",actions[b],capture==b?L"Pulsá ahora":a);
        SetWindowTextW(bindings[b],text);EnableWindow(bindings[b],idle&&enabled(b));
    }
    refresh();
}
static int read_options(void){
    BOOL ok;unsigned dz=GetDlgItemInt(win,DEADZONE,&ok,FALSE);
    PlayerInput *p=&g_input_map.p[player];
    if(!ok || dz<1 || dz>90){
        status(L"La zona muerta debe estar entre 1 y 90 %.",1);
        SetFocus(dead_box);return 0;
    }
    int slot=(int)SendMessageW(slot_box,CB_GETCURSEL,0,0);
    if(slot>=0 && slot<4)p->controller_slot=slot;
    if(!online_settings){
        p->pad_type=(int)SendMessageW(type_box,CB_GETCURSEL,0,0);
        g_app_config.relay_four_players=SendMessage(relay_box,BM_GETCHECK,0,0)==BST_CHECKED;
    }
    p->deadzone_pct=(int)dz;p->device=INPUT_DEV_BOTH;
    return 1;
}
static int reserved(int sc) {
    return sc == SDL_SCANCODE_ESCAPE || sc == SDL_SCANCODE_TAB ||
           (sc >= SDL_SCANCODE_F1 && sc <= SDL_SCANCODE_F12);
}
static int key_scancode(WPARAM vk, LPARAM lp) {
    int extended = (lp >> 24) & 1;
    if (vk == VK_SHIFT) return ((lp >> 16) & 255) == 0x36 ? SDL_SCANCODE_RSHIFT : SDL_SCANCODE_LSHIFT;
    if (vk == VK_CONTROL) return extended ? SDL_SCANCODE_RCTRL : SDL_SCANCODE_LCTRL;
    if (vk == VK_MENU) return extended ? SDL_SCANCODE_RALT : SDL_SCANCODE_LALT;
    switch (vk) {
    case VK_UP: return SDL_SCANCODE_UP; case VK_DOWN: return SDL_SCANCODE_DOWN;
    case VK_LEFT: return SDL_SCANCODE_LEFT; case VK_RIGHT: return SDL_SCANCODE_RIGHT;
    case VK_RETURN: return extended ? SDL_SCANCODE_KP_ENTER : SDL_SCANCODE_RETURN;
    case VK_BACK: return SDL_SCANCODE_BACKSPACE; case VK_SPACE: return SDL_SCANCODE_SPACE;
    case VK_HOME: return SDL_SCANCODE_HOME; case VK_END: return SDL_SCANCODE_END;
    case VK_PRIOR: return SDL_SCANCODE_PAGEUP; case VK_NEXT: return SDL_SCANCODE_PAGEDOWN;
    case VK_INSERT: return SDL_SCANCODE_INSERT;
    case VK_ADD: return SDL_SCANCODE_KP_PLUS; case VK_SUBTRACT: return SDL_SCANCODE_KP_MINUS;
    case VK_MULTIPLY: return SDL_SCANCODE_KP_MULTIPLY; case VK_DIVIDE: return SDL_SCANCODE_KP_DIVIDE;
    case VK_DECIMAL: return SDL_SCANCODE_KP_PERIOD;
    }
    if (vk >= VK_F1 && vk <= VK_F12) return SDL_SCANCODE_F1 + (int)(vk - VK_F1);
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) return vk == VK_NUMPAD0 ? SDL_SCANCODE_KP_0 : SDL_SCANCODE_KP_1 + (int)(vk - VK_NUMPAD1);
    /* PC set-1 physical positions, independent of keyboard language. */
    static const struct { int pc, sdl; } pos[] = {
        {0x10,SDL_SCANCODE_Q},{0x11,SDL_SCANCODE_W},{0x12,SDL_SCANCODE_E},{0x13,SDL_SCANCODE_R},{0x14,SDL_SCANCODE_T},{0x15,SDL_SCANCODE_Y},{0x16,SDL_SCANCODE_U},{0x17,SDL_SCANCODE_I},{0x18,SDL_SCANCODE_O},{0x19,SDL_SCANCODE_P},
        {0x1e,SDL_SCANCODE_A},{0x1f,SDL_SCANCODE_S},{0x20,SDL_SCANCODE_D},{0x21,SDL_SCANCODE_F},{0x22,SDL_SCANCODE_G},{0x23,SDL_SCANCODE_H},{0x24,SDL_SCANCODE_J},{0x25,SDL_SCANCODE_K},{0x26,SDL_SCANCODE_L},
        {0x2c,SDL_SCANCODE_Z},{0x2d,SDL_SCANCODE_X},{0x2e,SDL_SCANCODE_C},{0x2f,SDL_SCANCODE_V},{0x30,SDL_SCANCODE_B},{0x31,SDL_SCANCODE_N},{0x32,SDL_SCANCODE_M},
        {0x0c,SDL_SCANCODE_MINUS},{0x0d,SDL_SCANCODE_EQUALS},{0x1a,SDL_SCANCODE_LEFTBRACKET},{0x1b,SDL_SCANCODE_RIGHTBRACKET},{0x27,SDL_SCANCODE_SEMICOLON},{0x28,SDL_SCANCODE_APOSTROPHE},{0x29,SDL_SCANCODE_GRAVE},{0x2b,SDL_SCANCODE_BACKSLASH},{0x33,SDL_SCANCODE_COMMA},{0x34,SDL_SCANCODE_PERIOD},{0x35,SDL_SCANCODE_SLASH},{0x56,SDL_SCANCODE_NONUSBACKSLASH}
    };
    int pc = (lp >> 16) & 255;
    if (pc >= 2 && pc <= 11) return pc == 11 ? SDL_SCANCODE_0 : SDL_SCANCODE_1 + pc - 2;
    for (unsigned i=0;i<sizeof pos/sizeof pos[0];i++) if (pc == pos[i].pc) return pos[i].sdl;
    if(vk >= 'A' && vk <= 'Z')return SDL_SCANCODE_A+(int)(vk-'A');
    if(vk >= '1' && vk <= '9')return SDL_SCANCODE_1+(int)(vk-'1');
    if(vk == '0')return SDL_SCANCODE_0;
    return 0;
}



/* A snapshot per step restores even an old binding moved off another row. */
static void start_capture(int b){
    if(capture>=0 || (b>=0 && !enabled(b)) || !read_options())return;
    memset(&guide,0,sizeof guide);
    if(b<0){
        guide.active=1;
        for(int i=0;i<GB_COUNT;i++)if(enabled(i))guide.order[guide.count++]=i;
        guide.before[0]=g_input_map.p[player];b=guide.order[0];
    }
    capture=b;neutral_frames=0;status(L"",0);SetFocus(win);render();
}
static void back_step(void){
    if(!guide.active || guide.index<=0)return;
    capture=guide.order[--guide.index];
    g_input_map.p[player]=guide.before[guide.index];
    guide.mapped&=~(1u<<capture);
    status(L"",0);neutral_frames=0;SetFocus(win);render();
}
static void cancel_capture(void){
    if(guide.active)g_input_map.p[player]=guide.before[0];
    memset(&guide,0,sizeof guide);
    capture=-1;neutral_frames=0;
    status(L"Asignación cancelada. Conservás los cambios anteriores.",0);
    render();SetFocus(GetDlgItem(win,GUIDE));
}
static void advance(int assigned,int displaced){
    int last=capture;
    neutral_frames=0;capture=-1;
    if(guide.active){
        if(assigned)guide.mapped|=1u<<last;
        if(++guide.index<guide.count){
            guide.before[guide.index]=g_input_map.p[player];
            capture=guide.order[guide.index];status(L"",0);
            if(win)SetFocus(win);
        }else{
            guide.active=0;
            int empty=0;
            PlayerInput *p=&g_input_map.p[player];
            for(int b=0;b<GB_COUNT;b++)if(enabled(b) && !p->key[b] && !p->pad[b].kind)empty++;
            if(empty)status(L"Terminaste. Hay acciones sin asignar. Tocá una fila para completarlas.",1);
            else status(L"Recorrido completo. Revisá los botones y tocá Guardar.",0);
        }
    }else{
        guide.mapped=assigned?1u<<last:0;
        if(displaced>=0){
            wchar_t buf[144];swprintf(buf,LEN(buf),L"Asignado. %ls quedó sin asignar porque usaba el mismo control.",actions[displaced]);
            status(buf,1);
        }else status(assigned?L"Asignado. Tocá otra acción o guardá los cambios.":L"Asignación borrada. Tocá Guardar para aplicar.",0);
    }
    render();
    if(win && capture<0)SetFocus(bindings[last]);
}
static void assign(int sc,GamepadBind pad){
    if(capture<0)return;
    PlayerInput *p=&g_input_map.p[player];int displaced=-1,conflict[GB_COUNT]={0};
    neutral_frames=0;
    for(int b=0;b<GB_COUNT;b++){
        if(b==capture)continue;
        GamepadBind v=p->pad[b];
        if((sc && p->key[b]==sc)||(pad.kind && v.kind==pad.kind && v.code==pad.code && v.axis_dir==pad.axis_dir)){
            if(guide.active && b<capture && enabled(b)){
                wchar_t buf[144];swprintf(buf,LEN(buf),L"Ya se usa en %ls. Soltá y pulsá otro botón o volvé con Anterior.",actions[b]);
                status(buf,1);return;
            }
            conflict[b]=1;displaced=b;
        }
    }
    for(int b=0;b<GB_COUNT;b++)if(conflict[b]){
        p->key[b]=0;p->pad[b]=(GamepadBind){0};
    }
    p->key[capture]=sc;p->pad[capture]=pad;p->device=INPUT_DEV_BOTH;
    advance(sc || pad.kind,displaced);
}
static void assign_key(int sc){assign(sc,(GamepadBind){0});}
static void assign_pad(GamepadBind pad){assign(0,pad);}
static void capture_key(WPARAM vk,LPARAM lp){
    if(capture<0 || (lp&(1L<<30)))return; /* ignore Windows autorepeat */
    if(vk==VK_ESCAPE){cancel_capture();return;}
    if(vk==VK_DELETE){assign_key(0);return;}
    int sc=key_scancode(vk,lp);
    if(sc && !reserved(sc))assign_key(sc);
    else status(L"Tecla reservada. Elegí otra tecla o un botón del joystick.",1);
}
static void poll_pad(void){
    int slot=g_input_map.p[player].controller_slot;
    int update_slots=slot_present<0;
    SDL_GameController *prior[4];
    memcpy(prior,controllers,sizeof prior);
    SDL_GameController *old=(unsigned)slot<4?controllers[slot]:NULL;
    SDL_Event event;while(SDL_PollEvent(&event))if(embedded && (event.type==SDL_CONTROLLERDEVICEADDED || event.type==SDL_CONTROLLERDEVICEREMOVED))gamepad_handle_event(&event);
    for(int p=0;p<4;p++)if(controllers[p] && (!SDL_GameControllerGetAttached(controllers[p]) || (embedded && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controllers[p]))!=gamepad_slot_instance(p)))){SDL_GameControllerClose(controllers[p]);controllers[p]=NULL;}
    for(int i=0;i<SDL_NumJoysticks();i++)if(SDL_IsGameController(i)) {
        SDL_JoystickID id=SDL_JoystickGetDeviceInstanceID(i);int exists=0;
        for(int p=0;p<4;p++)if(controllers[p] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controllers[p]))==id)exists=1;
        if(!exists)for(int p=0;p<4;p++)if(!controllers[p] && (!embedded || gamepad_slot_instance(p)==id)){controllers[p]=SDL_GameControllerOpen(i);break;}
    }

    SDL_GameController *c=(unsigned)slot<4?controllers[slot]:NULL;
    if(update_slots || memcmp(prior,controllers,sizeof prior)){
        /* Keep the physical slot stable even when a different pad is unplugged. */
        SendMessageW(slot_box,CB_RESETCONTENT,0,0);
        for(int i=0;i<4;i++){
            wchar_t buf[136],name[105];
            if(controllers[i])utf8(name,LEN(name),SDL_GameControllerName(controllers[i]));
            else wcscpy(name,L"Sin conectar");
            swprintf(buf,LEN(buf),L"%d   ·   %ls",i+1,name);
            SendMessageW(slot_box,CB_ADDSTRING,0,(LPARAM)buf);
        }
        SendMessageW(slot_box,CB_SETCURSEL,slot,0);
        refresh();
    }
    if(c!=old || slot_present!=(c!=NULL)){
        neutral_frames=0;slot_present=c!=NULL;refresh();
    }
    if(capture<0 || !c || (GetForegroundWindow()!=win && IsWindowVisible(win))){
        neutral_frames=0;return;
    }
    GamepadBind found={0};int released=1;
    for(int b=0;b<SDL_CONTROLLER_BUTTON_MAX;b++){
        if(SDL_GameControllerGetButton(c,(SDL_GameControllerButton)b)){
            found=(GamepadBind){GP_BIND_BUTTON,b,0};released=0;break;
        }
    }
    int strongest=21000;
    if(!found.kind)for(int a=0;a<SDL_CONTROLLER_AXIS_MAX;a++){
        int v=SDL_GameControllerGetAxis(c,(SDL_GameControllerAxis)a);
        if(abs(v)>14500)released=0;
        if(abs(v)>strongest){found=(GamepadBind){GP_BIND_AXIS,a,v<0?-1:1};strongest=abs(v);}
    }
    if(released){if(neutral_frames<2)neutral_frames++;return;}
    if(neutral_frames>=2 && found.kind)assign_pad(found);
}
static int save_controls(void){
    char temporary[sizeof settings+48];
    snprintf(temporary,sizeof temporary,"%s.controles-%lu.tmp",settings,(unsigned long)GetCurrentProcessId());
    if(app_config_save(temporary) && MoveFileExA(temporary,settings,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return 1;
    DeleteFileA(temporary);return 0;
}
static void command(int id,int notification){
    if(capture>=0){
        if(id==ABORT_STEP || id==DISCARD)cancel_capture();
        else if(id==BACK_STEP)back_step();
        else if(id==SKIP_STEP && guide.active)advance(0,-1);
        return;
    }
    if(id==DISCARD){DestroyWindow(win);return;}
    if(id==SAVE){
        if(!read_options())return;
        if(!save_controls()){status(L"No se pudo guardar. Revisá los permisos de settings.ini.",1);return;}
        saved=1;DestroyWindow(win);return;
    }
    if(id==GUIDE){start_capture(-1);return;}
    if(id>=ROW && id<ROW+GB_COUNT){start_capture(id-ROW);return;}
    if(id==LOAD_KEYS || id==LOAD_PAD){
        if(!read_options())return;
        PlayerInput *p=&g_input_map.p[player];int type=p->pad_type,dz=p->deadzone_pct;
        input_map_preset(player,id==LOAD_PAD);
        p->pad_type=type;p->deadzone_pct=dz;guide.mapped=0;
        status(L"Valores iniciales cargados para este jugador. Tocá Guardar para aplicarlos.",0);render();return;
    }
    if(id>=PLAYER&&id<=TYPE && notification==CBN_SELCHANGE){
        int next=(int)SendMessageW(player_box,CB_GETCURSEL,0,0);
        if(!read_options()){
            PlayerInput *p=&g_input_map.p[player];
            SendMessageW(player_box,CB_SETCURSEL,player,0);
            SendMessageW(slot_box,CB_SETCURSEL,p->controller_slot,0);
            SendMessageW(type_box,CB_SETCURSEL,p->pad_type,0);return;
        }
        if(id==PLAYER && (unsigned)next<4)player=next;
        guide.mapped=0;status(L"",0);render();
    }
}
static LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_TIMER:poll_pad();return 0;
    case WM_ACTIVATE:neutral_frames=0;break;
    case WM_ERASEBKGND:return 1;
    case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);paint(dc);EndPaint(h,&ps);return 0;}
    case WM_PRINTCLIENT:paint((HDC)wp);return 0;
    case WM_DRAWITEM:draw_button((DRAWITEMSTRUCT*)lp);return TRUE;
    case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:
        SetBkColor((HDC)wp,PAPER);SetTextColor((HDC)wp,INK);return (LRESULT)backdrop;
    case WM_CLOSE:DestroyWindow(h);return 0;
    case WM_DESTROY:
        KillTimer(h,1);done=1;
        /* A synchronous button command may arrive inside GetMessage. Wake it
           without sending WM_QUIT to the paused game that owns this thread. */
        PostThreadMessageW(GetCurrentThreadId(),WM_NULL,0,0);
        return 0;
    case WM_COMMAND:command(LOWORD(wp),HIWORD(wp));return 0;
    }
    return DefWindowProcW(h,msg,wp,lp);
}
static HWND control(const wchar_t *cls,const wchar_t *text,DWORD style,int x,int y,int w,int h,int id){
    HWND child=CreateWindowExW(0,cls,text,WS_CHILD|WS_VISIBLE|WS_TABSTOP|style,px(x),px(y),px(w),px(h),
                              win,(HMENU)(INT_PTR)id,GetModuleHandle(NULL),NULL);
    SendMessageW(child,WM_SETFONT,(WPARAM)normal,FALSE);return child;
}
static HWND button(const wchar_t *text,int x,int y,int w,int h,int id){
    return control(L"BUTTON",text,BS_OWNERDRAW,x,y,w,h,id);
}
static void make_fields(void){
    const wchar_t *people[]={L"P1  ·  Equipo A",L"P2  ·  Equipo B",L"P3  ·  Relevo A",L"P4  ·  Relevo B"};
    player_box=control(L"COMBOBOX",L"",CBS_DROPDOWNLIST,22,96,165,176,PLAYER);
    slot_box=control(L"COMBOBOX",L"",CBS_DROPDOWNLIST,203,96,258,176,SLOT);
    for(int i=0;i<4;i++)SendMessageW(player_box,CB_ADDSTRING,0,(LPARAM)people[i]);
    SendMessageW(player_box,CB_SETCURSEL,player,0);
    type_box=control(L"COMBOBOX",L"",CBS_DROPDOWNLIST,477,96,124,112,TYPE);
    SendMessageW(type_box,CB_ADDSTRING,0,(LPARAM)L"3 botones");
    SendMessageW(type_box,CB_ADDSTRING,0,(LPARAM)L"6 botones");
    dead_box=control(L"EDIT",L"",WS_BORDER|ES_NUMBER|ES_CENTER,617,96,121,25,DEADZONE);
    SendMessageW(dead_box,EM_SETLIMITTEXT,2,0);
    relay_box=control(L"BUTTON",L"Relevos 2 vs 2 con cuatro jugadores",BS_AUTOCHECKBOX,23,131,361,26,RELAY);
    button(L"Configurar todos",553,14,185,39,GUIDE);
    button(L"Anterior",448,14,92,39,BACK_STEP);
    button(L"Saltar",545,14,80,39,SKIP_STEP);
    button(L"Cancelar",630,14,108,39,ABORT_STEP);
    for(int b=0;b<GB_COUNT;b++)
        bindings[b]=button(actions[b],21+365*(b/7),168+44*(b%7),353,39,ROW+b);
    button(L"Teclado",150,548,106,36,LOAD_KEYS);
    button(L"Joystick",262,548,106,36,LOAD_PAD);
    button(L"Descartar",489,548,112,36,DISCARD);
    button(L"Guardar",609,548,130,36,SAVE);
    render();
}
#ifndef UMK3_CONTROLS_EMBEDDED
#include "controls_test.inc"
#endif

int umk3_controls_open(SDL_Window *owner,const char *path){
    InputMap before=g_input_map;AppConfig config_before=g_app_config;
    embedded=owner!=NULL;done=saved=player=neutral_frames=notice_error=0;capture=slot_present=-1;
    *notice=0;memset(&guide,0,sizeof guide);
    HWND owner_hwnd=NULL;
    const char *hint=SDL_GetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);char old_hint[32];int had_hint=hint!=NULL;
    snprintf(old_hint,sizeof old_hint,"%s",hint?hint:"");SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    if(owner){SDL_SysWMinfo info;SDL_VERSION(&info.version);if(SDL_GetWindowWMInfo(owner,&info))owner_hwnd=info.info.win.window;}
    if(path)snprintf(settings,sizeof settings,"%s",path);
    else {GetModuleFileNameA(NULL,settings,sizeof settings);char *slash=strrchr(settings,'\\');if(slash)strcpy(slash+1,"settings.ini");}
    if(!embedded){input_map_init_defaults();app_config_defaults();app_config_load(settings);before=g_input_map;config_before=g_app_config;}
    WNDCLASSW wc={0};wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandle(NULL);wc.lpszClassName=L"UMK3Controls";
    wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hIcon=LoadIconW(wc.hInstance,MAKEINTRESOURCEW(1));
    RegisterClassW(&wc);
    const wchar_t *title=online_settings?L"UMK3 - Controles online":embedded?L"UMK3 - Controles (juego pausado)":L"UMK3 - Controles";
    DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;
    MONITORINFO info={.cbSize=sizeof(MONITORINFO)};
    GetMonitorInfoW(MonitorFromWindow(owner_hwnd?owner_hwnd:GetForegroundWindow(),MONITOR_DEFAULTTONEAREST),&info);
    RECT area=info.rcWork;int aw=area.right-area.left,ah=area.bottom-area.top;
    HDC dc=GetDC(NULL);scale=MulDiv(GetDeviceCaps(dc,LOGPIXELSX),100,96);ReleaseDC(NULL,dc);
    RECT r;
    do{
        r=box(0,0,WIDTH,HEIGHT);AdjustWindowRect(&r,style,FALSE);
        if((r.right-r.left<=aw && r.bottom-r.top<=ah) || scale<=65)break;
        scale-=5;
    }while(1);
    int w=r.right-r.left,h=r.bottom-r.top;
    win=CreateWindowExW(0,wc.lpszClassName,title,style,area.left+(aw-w)/2,area.top+(ah-h)/2,w,h,owner_hwnd,NULL,wc.hInstance,NULL);
    if(win){
        if(owner_hwnd)EnableWindow(owner_hwnd,FALSE);
        normal=typeface(16,FW_NORMAL);bold=typeface(16,FW_SEMIBOLD);
        small=typeface(14,FW_SEMIBOLD);heading=typeface(24,FW_BOLD);backdrop=CreateSolidBrush(PAPER);
        make_fields();poll_pad();
#ifdef UMK3_CONTROLS_TEST_WINDOW
        test_window();
#else
        SetTimer(win,1,20,NULL);ShowWindow(win,SW_SHOW);UpdateWindow(win);
        SetForegroundWindow(win);SetFocus(GetDlgItem(win,GUIDE));
        MSG m;WPARAM pressed=0;
        while(!done && GetMessageW(&m,NULL,0,0)>0){
            if(done)break;
            if(m.message==WM_KEYUP || m.message==WM_SYSKEYUP){
                if(pressed && m.wParam==pressed){pressed=0;continue;}
            }
            if(m.message==WM_KEYDOWN || m.message==WM_SYSKEYDOWN){
                /* Do not let the last captured Enter/Space activate a focused button on repeat. */
                if(pressed==m.wParam && (m.lParam&(1L<<30)))continue;
                if(capture>=0)pressed=m.wParam;
            }
            if(capture>=0 && m.message==WM_CHAR){
                SDL_Keycode k=(SDL_Keycode)m.wParam;
                if(k>='A' && k<='Z')k+='a'-'A';
                int sc=SDL_GetScancodeFromKey(k);
                if(sc && !reserved(sc) && !(m.lParam&(1L<<30)))assign_key(sc);
                continue;
            }
            if(capture>=0 && (m.message==WM_KEYDOWN || m.message==WM_SYSKEYDOWN)){
                if(m.wParam==VK_PACKET)TranslateMessage(&m);
                else capture_key(m.wParam,m.lParam);
                continue;
            }
            if(m.message==WM_KEYDOWN && m.wParam==VK_RETURN && m.hwnd!=win &&
               (GetWindowLongPtrW(m.hwnd,GWL_STYLE)&BS_TYPEMASK)==BS_OWNERDRAW){
                if(!(m.lParam&(1L<<30)))SendMessageW(m.hwnd,BM_CLICK,0,0);
                continue;
            }
            if(!IsDialogMessageW(win,&m)){TranslateMessage(&m);DispatchMessageW(&m);}
        }
#endif
        if(IsWindow(win))DestroyWindow(win);
        win=NULL;
        DeleteObject(normal);DeleteObject(bold);DeleteObject(small);DeleteObject(heading);DeleteObject(backdrop);
    }else saved=-1;
    for(int p=0;p<4;p++)if(controllers[p]){SDL_GameControllerClose(controllers[p]);controllers[p]=NULL;}
    if(saved<=0){g_input_map=before;g_app_config=config_before;}
    if(owner_hwnd){EnableWindow(owner_hwnd,TRUE);SetForegroundWindow(owner_hwnd);}
    if(owner){SDL_RaiseWindow(owner);SDL_ResetKeyboard();SDL_FlushEvents(SDL_KEYDOWN,SDL_KEYUP);}
    if(had_hint)SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,old_hint);else SDL_ResetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);
    return saved>0;
}
#ifndef UMK3_CONTROLS_EMBEDDED
int main(int argc,char **argv){
    SDL_SetMainReady();SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)<0)return 1;
    if(argc==3 && !strcmp(argv[1],"--self-test")){int r=self_test(argv[2]);SDL_Quit();return r;}
    online_settings=argc==3 && !strcmp(argv[1],"--online-settings");
    int launcher=argc==2 && !strcmp(argv[1],"--launcher");
    if(online_settings && strlen(argv[2])>=sizeof settings){SDL_Quit();return 1;}
    int changed=umk3_controls_open(NULL,online_settings?argv[2]:NULL);
    SDL_Quit();
    if(saved<0)return 1;
    return (launcher||online_settings) && changed?23:0;
}
#endif
