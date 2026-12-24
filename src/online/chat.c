#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <SDL.h>
#include <stdio.h>
#include <string.h>
int chat_read(char *);
int chat_submit(const char *);
int chat_status(unsigned);
typedef struct { unsigned id,when; int state; char text[97]; } Line;
static Line lines[4];
static char draft[97];
static int opening_t;
static int open_chat,dirty=1,chars,full,started,testing,slot,muted;
static Uint8 captured[SDL_NUM_SCANCODES];
static Uint32 hint;
static SDL_Texture *texture;
static void push_line(int id,const char *str){
 memmove(lines+1,lines,3*sizeof(Line));
 lines[0]=(Line){.id=id,.when=SDL_GetTicks()};
 SDL_strlcpy(lines[0].text,str,sizeof(lines[0].text));dirty=1;
}
static void finish(void){
 open_chat=chars=full=0;draft[0]=0;dirty=1;
 SDL_StopTextInput();
}
int chat_key_block(int sc){return open_chat||(sc>=0&&sc<SDL_NUM_SCANCODES&&captured[sc]);}
static void add(const char *s){
 int n=(int)strlen(draft);
 for(const unsigned char *p=(const unsigned char*)s;*p&&chars<48;p++){
  if(*p>=32&&*p<=126)draft[n++]=*p;
  else if((*p==194||*p==195)&&p[1]>=128&&p[1]<=191&&(*p!=194||p[1]>=161)){
   draft[n++]=*p;draft[n++]=*++p;
  }else continue;
  chars++;
 }
 draft[n]=0;dirty=1;full=0;
}
int chat_event(SDL_Event *e){
 if(e->type==SDL_RENDER_DEVICE_RESET||e->type==SDL_RENDER_TARGETS_RESET){dirty=1;return 0;}
 if(e->type==SDL_WINDOWEVENT&&e->window.event==SDL_WINDOWEVENT_FOCUS_LOST){
  if(open_chat)finish();
  memset(captured,0,sizeof(captured));return 0;
 }
 if(e->type==SDL_TEXTINPUT&&open_chat){if(!opening_t || SDL_strcasecmp(e->text.text,"t"))add(e->text.text);opening_t=0;return 1;}
 if(e->type==SDL_TEXTEDITING&&open_chat)return 1;
 if(e->type!=SDL_KEYDOWN&&e->type!=SDL_KEYUP)return 0;
 int sc=e->key.keysym.scancode;
 SDL_Keycode k=e->key.keysym.sym;
 opening_t=0;if(e->type==SDL_KEYUP){
  if(sc>0&&sc<SDL_NUM_SCANCODES&&captured[sc]){captured[sc]=0;return 1;}
  return open_chat;
 }
 if(!open_chat&&(k!=SDLK_t||(e->key.keysym.mod & (KMOD_ALT|KMOD_CTRL|KMOD_GUI))))return 0;
 if(sc>0&&sc<SDL_NUM_SCANCODES)captured[sc]=1;
 if(e->key.repeat&&k!=SDLK_BACKSPACE)return 1;
 if(!open_chat){
  opening_t=open_chat=dirty=1;hint=0;SDL_StartTextInput();return 1;
 }
 if(k==SDLK_ESCAPE){finish();return 1;}
 if(k==SDLK_F2){muted=!muted;dirty=1;return 1;}
 if(k==SDLK_BACKSPACE&&chars){
  size_t n=strlen(draft);do{n--;}while(n&&((draft[n]&192)==128));
  draft[n]=0;chars--;dirty=1;full=0;
 }
 if(k==SDLK_RETURN||k==SDLK_KP_ENTER){
  if(!draft[strspn(draft," ")]){finish();return 1;}
  int id=chat_submit(draft);
  if(!id){full=dirty=1;return 1;}
  if(testing)fprintf(stderr,"CHAT_QA sent slot=%d id=%d len=%d\n",slot,id,chars);
  push_line(id,draft);finish();
 }
 return 1;
}
static void qa_key(SDL_Keycode k){
 SDL_Event e={0};e.type=SDL_KEYDOWN;e.key.keysym.sym=k;e.key.keysym.scancode=SDL_GetScancodeFromKey(k);
 SDL_PushEvent(&e);e.type=SDL_KEYUP;SDL_PushEvent(&e);
}
static void qa_text(const char *text){
 SDL_Event e={0};e.type=SDL_TEXTINPUT;SDL_strlcpy(e.text.text,text,sizeof(e.text.text));SDL_PushEvent(&e);
}
static void qa_open(void){
 SDL_Event e={0};e.type=SDL_KEYDOWN;e.key.keysym.sym=SDLK_t;e.key.keysym.scancode=SDL_SCANCODE_T;
 SDL_PushEvent(&e);qa_text("t");e.type=SDL_KEYUP;SDL_PushEvent(&e);
}
void chat_frame(int hidden,int frame){
 if(!started){
  started=1;hint=SDL_GetTicks()+4500;
  testing=hidden&&getenv("UMK3_QA_CHAT")&&getenv("GENESIS_NET_SLOT");
  if(testing)slot=atoi(getenv("GENESIS_NET_SLOT"));
 }
 static int last_test_frame=-1;
 if(testing && frame>last_test_frame){
  last_test_frame=frame;
  if(frame==80){qa_key(SDLK_t);qa_text("cancel");qa_key(SDLK_ESCAPE);}
  if(frame==90||frame==265||frame==950){qa_open();qa_text(slot?"P2: pi\xc3\xb1""a!x":"P1: \xc2\xbf""c\xc3\xb3mo va?x");qa_key(SDLK_BACKSPACE);}
  if((frame==91||frame==266||frame==951)&&(!open_chat||!chat_key_block(SDL_SCANCODE_A)||!chat_key_block(SDL_SCANCODE_RETURN)))fprintf(stderr,"CHAT_QA input error\n");
  if(frame==95||frame==270||frame==955){qa_key(SDLK_RETURN);}
  if(frame==96||frame==271||frame==956){if(open_chat||chat_key_block(SDL_SCANCODE_RETURN))fprintf(stderr,"CHAT_QA input error\n");}
 }
 char msg[97];
 while(chat_read(msg)){
  if(testing)fprintf(stderr,"CHAT_QA received slot=%d valid=%d frame=%d\n",slot,!strcmp(msg,slot?"P1: \xc2\xbf""c\xc3\xb3mo va?":"P2: pi\xc3\xb1""a!"),frame);
  if(!muted)push_line(0,msg);
 }
 Uint32 now=SDL_GetTicks();
 if(hint&&SDL_TICKS_PASSED(now,hint)){hint=0;dirty=1;}
 for(int i=0;i<4;i++){
  Line *l=&lines[i];if(!l->text[0])continue;
  if(l->id&&!l->state&&(l->state=chat_status(l->id))){
    if(testing)fprintf(stderr,"CHAT_QA ack slot=%d id=%u state=%d\n",slot,l->id,l->state);
    l->when=now;dirty=1;
  }
  if(l->when&&now-l->when>=5200){l->when=0;dirty=1;}
 }
}
#define W 704
#define LH 28
#define H (LH*6)
static int pixels_used;
static void label(HDC dc,int y,COLORREF color,const char *s){
 WCHAR wide[140];int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s,-1,wide,140);
 if(n>1){SetTextColor(dc,color);TextOutW(dc,12,y+2,wide,n-1);}
}
static void paint(SDL_Renderer *renderer){
 BITMAPINFO bi={0};bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
 bi.bmiHeader.biWidth=W;bi.bmiHeader.biHeight=-H;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
 void *bits=0;HDC dc=CreateCompatibleDC(NULL);if(!dc)return;
 HBITMAP bmp=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&bits,NULL,0);
 HFONT font=CreateFontW(-21,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,FIXED_PITCH,L"Consolas");
 if(bmp&&font){
  HGDIOBJ old=SelectObject(dc,bmp),of=SelectObject(dc,font);
  SetBkMode(dc,TRANSPARENT);memset(bits,0,W*H*4);
  int y=0;char buf[140];
  for(int i=open_chat?3:1;i>=0;i--){
   Line *l=lines+i;if(!l->text[0]||(!open_chat&&!l->when)||(!l->id&&muted))continue;
   const char *tag=!l->id?"Rival":l->state==1?"Vos":l->state<0?"Fall\xc3\xb3":"...";
   snprintf(buf,sizeof(buf),"%s  %s",tag,l->text);
   label(dc,y,!l->id?RGB(255,210,114):l->state<0?RGB(255,114,100):RGB(110,224,244),buf);y+=LH;
  }
  if(open_chat){
   snprintf(buf,sizeof(buf),"> %s_",draft);label(dc,y,RGB(255,255,255),buf);y+=LH;
   snprintf(buf,sizeof(buf),"Enter Enviar   Esc Salir   F2 %s   %02d/48",muted?"Escuchar":"Silenciar",chars);
   label(dc,y,RGB(192,202,225),full?"Cola llena. Intent\xc3\xa1 enviar de nuevo.":buf);y+=LH;
  }else if(hint&&!y){label(dc,y,RGB(211,224,240),"T   Chat con el rival");y+=LH;}
  GdiFlush();pixels_used=y;
  for(int i=0;i<W*y;i++){
   Uint32 *p=(Uint32*)bits+i;*p=(*p&0xffffff)?0xff000000|*p:0xd0101520;
  }
  if(!texture){
   texture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,W,H);
   if(texture){SDL_SetTextureBlendMode(texture,SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(texture,SDL_ScaleModeLinear);}
  }
  if(texture&&y)SDL_UpdateTexture(texture,NULL,bits,W*4);
  SelectObject(dc,of);SelectObject(dc,old);
 }
 if(font)DeleteObject(font);if(bmp)DeleteObject(bmp);DeleteDC(dc);
}
void chat_overlay(SDL_Renderer *r){
 if(dirty){paint(r);dirty=0;}
 if(!texture||!pixels_used)return;
 static int tested=0;
 if(testing&&open_chat&&!tested){tested=1;fprintf(stderr,"CHAT_QA overlay pixels=%d\n",pixels_used);}
 int w,h;SDL_RenderGetLogicalSize(r,&w,&h);if(!w||!h)SDL_GetRendererOutputSize(r,&w,&h);
 int dw=w*88/100,dh=dw*pixels_used/W;
 SDL_Rect src={0,0,W,pixels_used},dst={(w-dw)/2,h-dh-5,dw,dh};
 SDL_RenderCopy(r,texture,&src,&dst);
}
