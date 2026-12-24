#ifndef UMK3_STATUS_OVERLAY57_H
#define UMK3_STATUS_OVERLAY57_H
#include <SDL2/SDL.h>
/* Host renderer notification; no guest writes, settings or clocks. */
typedef struct { int active,enabled; Uint64 until; } PortNotice57;
static void port_notice57_show(PortNotice57*s,int enabled,Uint64 now,Uint64 frequency){s->active=frequency!=0;s->enabled=enabled!=0;s->until=now+frequency*3;}
static unsigned port_notice57_glyph(char c){
 switch(c){case 'A':return 025755;case 'C':return 074447;case 'D':return 065556;case 'E':return 074647;case 'F':return 074744;case 'I':return 072227;case 'L':return 044447;case 'S':return 074717;case 'T':return 072222;case 'U':return 055557;case 'V':return 055552;case 'Z':return 071247;default:return 0;}
}
static void port_notice57_draw(PortNotice57*s,SDL_Renderer*r,Uint64 now){
 if(!s->active)return;if(now>=s->until){s->active=0;return;}
 const char*text=s->enabled?"FLUIDEZ ACTIVADA":"FLUIDEZ DESACTIVADA";
 int w,h;SDL_RenderGetLogicalSize(r,&w,&h);if(!w||!h)SDL_GetRendererOutputSize(r,&w,&h);
 int scale=w>=240?2:1,n=(int)SDL_strlen(text),bw=n*4*scale+12,bh=5*scale+10,x=(w-bw)/2,y=h-bh-8;
 Uint8 red,green,blue,alpha;SDL_BlendMode blend;SDL_GetRenderDrawColor(r,&red,&green,&blue,&alpha);SDL_GetRenderDrawBlendMode(r,&blend);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
 SDL_Rect box={x,y,bw,bh};SDL_SetRenderDrawColor(r,0,0,0,255);SDL_RenderFillRect(r,&box);
 SDL_SetRenderDrawColor(r,s->enabled?100:255,s->enabled?240:200,s->enabled?130:100,255);SDL_RenderDrawRect(r,&box);
 for(int i=0;i<n;i++){unsigned bits=port_notice57_glyph(text[i]);for(int row=0;row<5;row++)for(int col=0;col<3;col++)if(bits&(1u<<(14-row*3-col))){SDL_Rect dot={x+6+i*4*scale+col*scale,y+5+row*scale,scale,scale};SDL_RenderFillRect(r,&dot);}}
 SDL_SetRenderDrawColor(r,red,green,blue,alpha);SDL_SetRenderDrawBlendMode(r,blend);
}
#endif
