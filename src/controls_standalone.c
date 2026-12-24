#define SDL_MAIN_HANDLED
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input_map.h"
#include "app_config.h"
#include "gamepad.h"

static HWND win,player_box,slot_box,type_box,dead_box,status_box,relay_box;
static HWND bindings[GB_COUNT];
static int player,capture=-1,neutral_frames,done,saved,embedded,online_settings;
static char settings[1024];
static SDL_GameController *controllers[4];
static HFONT font;
static void status(const char *s){SetWindowTextA(status_box,s);}
static void render(void)
{
    PlayerInput *p=&g_input_map.p[player];char text[160];
    SendMessage(slot_box,CB_SETCURSEL,p->controller_slot,0);
    SendMessage(type_box,CB_SETCURSEL,p->pad_type,0);
    snprintf(text,sizeof text,"%d",p->deadzone_pct);SetWindowTextA(dead_box,text);
    SendMessage(relay_box,BM_SETCHECK,g_app_config.relay_four_players?BST_CHECKED:BST_UNCHECKED,0);
    for(int b=0;b<GB_COUNT;b++) {
        if(p->key[b])snprintf(text,sizeof text,"Tecla: %s",SDL_GetScancodeName((SDL_Scancode)p->key[b]));
        else if(p->pad[b].kind==GP_BIND_BUTTON)snprintf(text,sizeof text,"Mando %d: %s",p->controller_slot+1,SDL_GameControllerGetStringForButton((SDL_GameControllerButton)p->pad[b].code));
        else if(p->pad[b].kind==GP_BIND_AXIS)snprintf(text,sizeof text,"Mando %d: %s %c",p->controller_slot+1,SDL_GameControllerGetStringForAxis((SDL_GameControllerAxis)p->pad[b].code),p->pad[b].axis_dir<0?'-':'+');
        else snprintf(text,sizeof text,"Sin asignar");
        SetWindowTextA(bindings[b],text);
        EnableWindow(bindings[b],p->pad_type==PAD_6BUTTON || b<GB_X || b==GB_BLOCK2);
    }
}
static int read_options(void)
{
    char text[20],*end;GetWindowTextA(dead_box,text,sizeof text);long dz=strtol(text,&end,10);
    if(!*text || *end || dz<1 || dz>90){status("Zona muerta: ingresar un numero entre 1 y 90.");return 0;}
    PlayerInput *p=&g_input_map.p[player];
    p->controller_slot=(int)SendMessage(slot_box,CB_GETCURSEL,0,0);
    if(!online_settings)p->pad_type=(int)SendMessage(type_box,CB_GETCURSEL,0,0);
    p->deadzone_pct=(int)dz;
    p->device=INPUT_DEV_BOTH;
    if(!online_settings)g_app_config.relay_four_players=SendMessage(relay_box,BM_GETCHECK,0,0)==BST_CHECKED;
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

static void assign_key(int sc)
{
    PlayerInput *p=&g_input_map.p[player];
    for(int b=0;b<GB_COUNT;b++)if(sc && p->key[b]==sc)p->key[b]=0;
    memset(&p->pad[capture],0,sizeof p->pad[capture]);p->key[capture]=sc;
    capture=-1;render();status("Asignado. Guardar aplica; Cancelar descarta los cambios.");
}
static void assign_pad(GamepadBind bind)
{
    PlayerInput *p=&g_input_map.p[player];
    for(int b=0;b<GB_COUNT;b++)if(bind.kind && p->pad[b].kind==bind.kind && p->pad[b].code==bind.code && p->pad[b].axis_dir==bind.axis_dir)memset(&p->pad[b],0,sizeof bind);
    p->key[capture]=0;p->pad[capture]=bind;capture=-1;render();
    status("Mando asignado. Guardar aplica; Cancelar descarta los cambios.");
}
static void poll_pad(void)
{
    SDL_Event event;while(SDL_PollEvent(&event))if(embedded && (event.type==SDL_CONTROLLERDEVICEADDED || event.type==SDL_CONTROLLERDEVICEREMOVED))gamepad_handle_event(&event);
    for(int p=0;p<4;p++)if(controllers[p] && (!SDL_GameControllerGetAttached(controllers[p]) || (embedded && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controllers[p]))!=gamepad_slot_instance(p)))){SDL_GameControllerClose(controllers[p]);controllers[p]=NULL;}
    for(int i=0;i<SDL_NumJoysticks();i++)if(SDL_IsGameController(i)) {
        SDL_JoystickID id=SDL_JoystickGetDeviceInstanceID(i);int exists=0;
        for(int p=0;p<4;p++)if(controllers[p] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controllers[p]))==id)exists=1;
        if(!exists)for(int p=0;p<4;p++)if(!controllers[p] && (!embedded || gamepad_slot_instance(p)==id)){controllers[p]=SDL_GameControllerOpen(i);break;}
    }
    if(capture<0)return;
    int slot=g_input_map.p[player].controller_slot;
    SDL_GameController *c=slot>=0 && slot<4?controllers[slot]:NULL;
    if(!c)return; /* Keyboard capture remains available without a pad. */
    GamepadBind found={0};
    for(int b=0;b<SDL_CONTROLLER_BUTTON_MAX;b++)if(SDL_GameControllerGetButton(c,(SDL_GameControllerButton)b)){found=(GamepadBind){GP_BIND_BUTTON,b,0};break;}
    if(!found.kind)for(int a=0;a<SDL_CONTROLLER_AXIS_MAX;a++){int v=SDL_GameControllerGetAxis(c,(SDL_GameControllerAxis)a);if(abs(v)>21000){found=(GamepadBind){GP_BIND_AXIS,a,v<0?-1:1};break;}}
    if(!found.kind){if(neutral_frames<3)neutral_frames++;return;}
    if(neutral_frames>=3)assign_pad(found);
}
static HWND control(const char *cls,const char *text,DWORD style,int x,int y,int w,int h,int id)
{
    HWND c=CreateWindowA(cls,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,win,(HMENU)(INT_PTR)id,GetModuleHandle(NULL),NULL);
    SendMessage(c,WM_SETFONT,(WPARAM)font,TRUE);return c;
}
static int save_controls(void)
{
    if(!online_settings)return app_config_save(settings);
    char temporary[sizeof settings+48];
    snprintf(temporary,sizeof temporary,"%s.controles-%lu.tmp",settings,(unsigned long)GetCurrentProcessId());
    if(app_config_save(temporary) &&
       MoveFileExA(temporary,settings,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
        return 1;
    DeleteFileA(temporary);
    return 0;
}
static LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp)
{
    if(msg==WM_TIMER){poll_pad();return 0;}
    if(msg==WM_CLOSE){DestroyWindow(h);return 0;}
    if(msg==WM_DESTROY){done=1;return 0;}
    if(msg==WM_COMMAND) {
        int id=LOWORD(wp),notification=HIWORD(wp);
        if(id==1){if(read_options()){if(save_controls()){saved=1;DestroyWindow(h);}else status("No se pudo guardar settings.ini.");}return 0;}
        if(id==2){DestroyWindow(h);return 0;}
        if(id==3 || id==4){if(read_options()){input_map_preset(player,id==4);capture=-1;render();status("Esquema cargado para este jugador. Falta guardar.");}return 0;}
        if(id==10 && notification==CBN_SELCHANGE){int next=(int)SendMessage(player_box,CB_GETCURSEL,0,0);if(read_options()){player=next;capture=-1;render();status("Elegir una casilla para asignar una tecla o un boton del mando.");}else SendMessage(player_box,CB_SETCURSEL,player,0);return 0;}
        if((id==11 || id==12) && notification==CBN_SELCHANGE){if(read_options()){capture=-1;render();}return 0;}
        if(id>=100 && id<100+GB_COUNT){if(read_options()){capture=id-100;neutral_frames=0;status("Pulsa una tecla O un boton/eje del mando elegido. Esc cancela; Supr borra.");}return 0;}
    }
    return DefWindowProc(h,msg,wp,lp);
}

#include "controls_test.inc"

int umk3_controls_open(SDL_Window *owner,const char *path)
{
    InputMap before=g_input_map;AppConfig config_before=g_app_config;
    embedded=owner!=NULL;done=0;saved=0;player=0;capture=-1;
    HWND owner_hwnd=NULL;
    const char *hint=SDL_GetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);char old_hint[32];int had_hint=hint!=NULL;
    snprintf(old_hint,sizeof old_hint,"%s",hint?hint:"");SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    if(owner){SDL_SysWMinfo info;SDL_VERSION(&info.version);if(SDL_GetWindowWMInfo(owner,&info))owner_hwnd=info.info.win.window;}
    if(path)snprintf(settings,sizeof settings,"%s",path);
    else {GetModuleFileNameA(NULL,settings,sizeof settings);char *slash=strrchr(settings,'\\');if(slash)strcpy(slash+1,"settings.ini");}
    if(!embedded){input_map_init_defaults();app_config_defaults();app_config_load(settings);before=g_input_map;config_before=g_app_config;}
    font=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
    WNDCLASSA wc={0};wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandle(NULL);wc.lpszClassName="UMK3Controls";wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);RegisterClassA(&wc);
    const char *title=online_settings?"UMK3 - Controles online":
        embedded?"UMK3 - Controles (juego pausado)":"UMK3 - Controles";
    win=CreateWindowA(wc.lpszClassName,title,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,650,790,owner_hwnd,NULL,wc.hInstance,NULL);
    if(!win)return 0;
    if(owner_hwnd)EnableWindow(owner_hwnd,FALSE);
    control("STATIC","Una casilla por accion: asigna una tecla o un boton/eje del mando.",0,18,14,610,22,0);
    player_box=control("COMBOBOX","",CBS_DROPDOWNLIST|WS_TABSTOP,18,42,145,150,10);
    const char *players[]={"P1 - Equipo A","P2 - Equipo B","P3 - Relevo A","P4 - Relevo B"};
    for(int p=0;p<4;p++)SendMessageA(player_box,CB_ADDSTRING,0,(LPARAM)players[p]);SendMessage(player_box,CB_SETCURSEL,0,0);
    slot_box=control("COMBOBOX","",CBS_DROPDOWNLIST|WS_TABSTOP,175,42,145,150,11);
    for(int p=1;p<=4;p++){char name[32];snprintf(name,sizeof name,"Joystick asignado %d",p);SendMessageA(slot_box,CB_ADDSTRING,0,(LPARAM)name);}
    type_box=control("COMBOBOX","",CBS_DROPDOWNLIST|WS_TABSTOP,335,42,125,100,12);
    SendMessageA(type_box,CB_ADDSTRING,0,(LPARAM)"3 botones");SendMessageA(type_box,CB_ADDSTRING,0,(LPARAM)"6 botones");
    control("STATIC","Zona muerta %",0,480,26,125,18,0);dead_box=control("EDIT","25",WS_BORDER|ES_NUMBER|WS_TABSTOP,490,46,80,23,13);
    relay_box=control("BUTTON","4 personas: P1 + P3 contra P2 + P4 (relevo 2vs2)",BS_AUTOCHECKBOX|WS_TABSTOP,18,82,600,25,14);
    control("STATIC",online_settings?"La partida sigue activa. Guardar aplica los controles al volver.":
        "Activalo antes de jugar y elegi 2vs2. P1/P2 eligen los dos luchadores del equipo.",0,18,111,610,22,0);
    if(online_settings){EnableWindow(type_box,FALSE);EnableWindow(relay_box,FALSE);}
    control("STATIC","Accion (Genesis)",0,25,146,130,20,0);control("STATIC","Asignacion unica",0,200,146,380,20,0);
    const char *actions[]={"Arriba","Abajo","Izquierda","Derecha","Golpe bajo (A)","Block 1 (B)","Patada baja (C)","Start","Golpe alto (X)","Run 1 (Y)","Patada alta (Z)","Mode","Run 2","Block 2"};
    for(int b=0;b<GB_COUNT;b++){int y=170+b*30;control("STATIC",actions[b],0,25,y+5,155,22,0);bindings[b]=control("BUTTON","",WS_TABSTOP,190,y,405,26,100+b);}
    control("STATIC",online_settings?"Supr borra la asignacion. Tab, Esc y F1-F12 reservadas.":
        "Tab: turbo. Esc y F1-F12 reservadas. Supr borra la asignacion en captura.",0,18,601,610,20,0);
    control("STATIC","Joystick asignado: orden de conexion. Se puede compartir teclado entre jugadores.",0,18,624,610,20,0);
    status_box=control("STATIC","Elegir una casilla para reasignar.",0,18,650,610,38,0);
    control("BUTTON","Guardar",WS_TABSTOP|BS_DEFPUSHBUTTON,18,702,105,30,1);
    control("BUTTON","Cancelar",WS_TABSTOP,135,702,105,30,2);
    control("BUTTON","Cargar teclado",WS_TABSTOP,275,702,145,30,3);
    control("BUTTON","Cargar mando",WS_TABSTOP,435,702,145,30,4);
    render();SetTimer(win,1,30,NULL);ShowWindow(win,SW_SHOW);UpdateWindow(win);
    MSG m;while(!done && GetMessage(&m,NULL,0,0)>0) {
        if(capture>=0 && m.message==WM_CHAR){SDL_Keycode k=(SDL_Keycode)m.wParam;if(k>='A' && k<='Z')k+='a'-'A';int sc=SDL_GetScancodeFromKey(k);if(sc && !reserved(sc))assign_key(sc);continue;}
        if(capture>=0 && (m.message==WM_KEYDOWN || m.message==WM_SYSKEYDOWN)) {
            if(m.wParam==VK_PACKET){TranslateMessage(&m);continue;}
            if(m.wParam==VK_ESCAPE){capture=-1;status("Asignacion cancelada.");}
            else if(m.wParam==VK_DELETE)assign_key(0);
            else {int sc=key_scancode(m.wParam,m.lParam);if(sc && !reserved(sc))assign_key(sc);else status("Tecla reservada. Elegi otra, o Esc para cancelar.");}
            continue;
        }
        if(!IsDialogMessage(win,&m)){TranslateMessage(&m);DispatchMessage(&m);}
    }
    for(int p=0;p<4;p++)if(controllers[p]){SDL_GameControllerClose(controllers[p]);controllers[p]=NULL;}
    if(!saved){g_input_map=before;g_app_config=config_before;}
    if(owner_hwnd){EnableWindow(owner_hwnd,TRUE);SetForegroundWindow(owner_hwnd);}
    if(owner){SDL_RaiseWindow(owner);SDL_ResetKeyboard();SDL_FlushEvents(SDL_KEYDOWN,SDL_KEYUP);}
    if(had_hint)SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,old_hint);else SDL_ResetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);
    return saved;
}
#ifndef UMK3_CONTROLS_EMBEDDED
int main(int argc,char **argv)
{
    SDL_SetMainReady();SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)<0)return 1;
    if(argc==3 && !strcmp(argv[1],"--self-test")){int r=self_test(argv[2]);SDL_Quit();return r;}
    online_settings=argc==3 && !strcmp(argv[1],"--online-settings");
    if(online_settings && strlen(argv[2])>=sizeof settings){SDL_Quit();return 1;}
    const int changed=umk3_controls_open(NULL,online_settings?argv[2]:NULL);
    SDL_Quit();
    return online_settings && changed?23:0;
}
#endif
