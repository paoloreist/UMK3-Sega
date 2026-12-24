#include "chat.c"
#undef main
#include "input_map.c"
#define CHECK(v) do{if(!(v)){fprintf(stderr,"Failed %d: %s\n",__LINE__,#v);return 1;}}while(0)
uint16_t gamepad_player_mask(int player){return 0x20;}
int gamepad_player_connected(int player){return 1;}
static char result[97];static int n;
int chat_submit(const char *s){SDL_strlcpy(result,s,sizeof(result));return ++n;}
int chat_status(unsigned id){return 1;}
int chat_read(char *str){return 0;}
static void key(int k,int down){
 SDL_Event e={0};e.type=down?SDL_KEYDOWN:SDL_KEYUP;e.key.keysym.scancode=SDL_GetScancodeFromKey(k);e.key.keysym.sym=k;chat_event(&e);
}
static void text(const char *str){
 SDL_Event e={0};e.type=SDL_TEXTINPUT;SDL_strlcpy(e.text.text,str,sizeof(e.text.text));chat_event(&e);
}
int main(void){
 CHECK(SDL_Init(SDL_INIT_VIDEO)==0);input_map_init_defaults();
 Uint8 ks[SDL_NUM_SCANCODES]={0};ks[SDL_SCANCODE_RETURN]=ks[SDL_SCANCODE_A]=1;
 CHECK(input_map_keyboard_snapshot(0,ks,sizeof ks)&128);
 key(SDLK_t,1);text("t");key(SDLK_t,0);CHECK(open_chat&&!chars);
 key(SDLK_a,1);text("ta");CHECK(!input_map_keyboard_snapshot(0,ks,sizeof ks));CHECK(input_current_mask(0)==0x20);
 key(SDLK_RETURN,1);CHECK(!open_chat&&n==1&&!strcmp(result,"ta"));
 CHECK(!input_map_keyboard_snapshot(0,ks,sizeof ks));
 key(SDLK_RETURN,0);key(SDLK_a,0);CHECK(input_map_keyboard_snapshot(0,ks,sizeof ks)&128);
 key(SDLK_t,1);key(SDLK_t,0);text("123456789012345678901234567890");text("123456789012345678901234567890");
 CHECK(chars==48);key(SDLK_F2,1);key(SDLK_F2,0);CHECK(muted);
 key(SDLK_ESCAPE,1);key(SDLK_ESCAPE,0);CHECK(!open_chat&&!chars&&n==1);
 SDL_Quit();puts("PASS T, Enter, held keys, keyboard suppression, gamepad, Esc, mute and length limit");
 return 0;
}