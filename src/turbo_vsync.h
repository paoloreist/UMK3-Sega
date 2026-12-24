#ifndef UMK3_TURBO_VSYNC_H
#define UMK3_TURBO_VSYNC_H
#include <SDL.h>
/* Return whether the driver accepted the requested presentation mode. */
static int umk3_turbo_vsync(SDL_Renderer *renderer,int normal_vsync,int turbo){
 return SDL_RenderSetVSync(renderer,normal_vsync && !turbo)==0;
}
#endif
