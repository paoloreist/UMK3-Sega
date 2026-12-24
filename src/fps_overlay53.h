#ifndef UMK3_FPS_OVERLAY53_H
#define UMK3_FPS_OVERLAY53_H
#include <SDL2/SDL.h>
#include <stdio.h>
/* Host presentation measurement only. No guest RAM, clocks or audio changes. */
typedef struct { int visible, ready; Uint64 start, count; double value, max_ms, window_max_ms; Uint64 previous; } PortFPS53;
static void port_fps53_reset(PortFPS53 *s) { s->start=0; s->count=0; s->ready=0; s->previous=0;s->max_ms=0;s->window_max_ms=0; }
static int port_fps53_event(PortFPS53 *s, const SDL_Event *e) {
    if(e->type!=SDL_KEYDOWN || e->key.keysym.sym!=SDLK_F3) return 0;
    if(!e->key.repeat) {s->visible=!s->visible;port_fps53_reset(s);}
    return 1;
}
static void port_fps53_presented(PortFPS53 *s, Uint64 now, Uint64 frequency) {
    if(!s->visible || !frequency) return;
    if(s->previous && now>=s->previous){double ms=(double)(now-s->previous)*1000.0/(double)frequency;if(ms>s->window_max_ms)s->window_max_ms=ms;}
    s->previous=now;
    if(!s->start || now<s->start) {s->start=now;s->count=0;return;}
    ++s->count;
    if(now-s->start>=frequency/2) {
        s->value=(double)s->count*(double)frequency/(double)(now-s->start);
        s->max_ms=s->window_max_ms;s->window_max_ms=0;
        s->ready=1;s->count=0;s->start=now;
    }
}
static unsigned port_fps53_glyph(char c) {
    /* 3x5 pixel glyphs, rows packed high to low. */
    static const unsigned digits[]={075557,026227,071747,071717,055711,074717,074757,071111,075757,075717};
    if(c>='0' && c<='9')return digits[c-'0'];
    if(c=='M')return 057755;if(c=='A')return 025755;if(c=='X')return 055255;
    if(c=='F')return 074744;if(c=='P')return 075744;if(c=='S')return 074717;
    if(c=='.')return 000002;if(c=='-')return 000700;return 0;
}
static void port_fps53_draw(PortFPS53 *s,SDL_Renderer *r) {
    if(!s->visible)return;
    char text[64];if(s->ready)snprintf(text,sizeof text,"FPS %.1f MAX %.1f MS",s->value,s->max_ms);else snprintf(text,sizeof text,"FPS -- MAX -- MS");
    int w,h;SDL_RenderGetLogicalSize(r,&w,&h);if(!w || !h)SDL_GetRendererOutputSize(r,&w,&h);
    Uint8 red,green,blue,alpha;SDL_BlendMode blend;
    SDL_GetRenderDrawColor(r,&red,&green,&blue,&alpha);SDL_GetRenderDrawBlendMode(r,&blend);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
    int n=(int)SDL_strlen(text),x=4,y=4;
    SDL_Rect box={x,y,n*4+4,9};SDL_SetRenderDrawColor(r,0,0,0,255);SDL_RenderFillRect(r,&box);
    SDL_SetRenderDrawColor(r,255,225,100,255);
    for(int i=0;i<n;i++){unsigned bits=port_fps53_glyph(text[i]);for(int row=0;row<5;row++)for(int col=0;col<3;col++)if(bits&(1u<<(14-row*3-col)))SDL_RenderDrawPoint(r,x+2+i*4+col,y+2+row);}
    SDL_SetRenderDrawColor(r,red,green,blue,alpha);SDL_SetRenderDrawBlendMode(r,blend);
}
#endif
