
/* This is a tiny fake implementation AGL, attempting to be compatible with Apple's */
/* It uses either Mesa or TinyGL's offscreen rendering */

#include <stdio.h>
#include <stdlib.h>

#include "zzzNewAGL.h"


// This should be kept in sync with macosgl.c in SDL2, as much as possible...


#define USING_NO_SDL 1


#ifdef USING_SDL2
#include <SDL2/SDL.h>
#undef USING_NO_SDL
#endif
#ifdef USING_SDL1
#include <SDL/SDL.h>
#undef USING_NO_SDL
#endif


#ifdef USING_SDL2
extern SDL_Texture *zzzTexture;
extern SDL_Renderer *zzzRenderer;
// ...or...
extern SDL_Surface *zzzSurface;
// ...or...
// TODO: An offscreen pixmap...
#endif


#ifdef USING_SDL2
extern void sdl2Convert_16bpp_to_1bpp(SDL_Surface* src16, SDL_Surface* dest1);
#endif


#ifdef USING_SDL2
void aglSwapBuffersSDL2Surface(AGLContext ctx)
{
#ifdef SDL_MACOSCLASSIC_TINYGL
    int tFormat=SDL_PIXELFORMAT_RGB565;
    if(aglTheRenderDepth==32) tFormat=SDL_PIXELFORMAT_ARGB8888;
    // Note: If doesn't match actual win size, we're wrong for win, right for buffer...
    aglWinSizeX=((ostgl_context_t *)ctx)->width;  // probably not needed...
    aglWinSizeY=((ostgl_context_t *)ctx)->height;  // probably not needed...
    aglTheRenderDepth=((ostgl_context_t *)ctx)->depth;  // probably not needed...
    SDL_Surface *src = SDL_CreateRGBSurfaceWithFormatFrom(((ostgl_context_t *)ctx)->pixels, aglWinSizeX, aglWinSizeY, aglTheRenderDepth, aglWinSizeX * (aglTheRenderDepth / 8), tFormat);
    if(aglTheScreenDepth==1) {
      sdl2Convert_16bpp_to_1bpp(src,zzzSurface);
    }
    else {
	    SDL_BlitSurface(src, NULL, zzzSurface, NULL);
	  }
	  SDL_UpdateWindowSurface(theOnlyLonelyWindow);
	  SDL_FreeSurface(src);
#endif
}
#endif


#ifdef USING_SDL2
void aglSwapBuffersSDL2Texture(AGLContext ctx)
{
    SDL_Surface *src=NULL;
    SDL_Surface *dst=NULL;
    int tFormat=SDL_PIXELFORMAT_RGB565;
    if(aglTheRenderDepth==32) tFormat=SDL_PIXELFORMAT_ARGB8888;
    //fprintf(stderr,"aglSwapBuffers FYI window is %d by %d\n",aglWinSizeX,aglWinSizeY);
    int tDepth=aglTheRenderDepth;
#ifdef SDL_MACOSCLASSIC_TINYGL
    // Note: If doesn't match actual win size, we're wrong for win, right for buffer...
    aglWinSizeX=((ostgl_context_t *)ctx)->width;  // probably not needed...
    aglWinSizeY=((ostgl_context_t *)ctx)->height;  // probably not needed...
    aglTheRenderDepth=((ostgl_context_t *)ctx)->depth;  // probably not needed...
#else
    // Shouldn't we get mesa stuff here?
#endif
    // Would error checking here slow things down too much?
  	src = SDL_CreateRGBSurfaceWithFormatFrom(osBuffer, aglWinSizeX, aglWinSizeY, aglTheRenderDepth, (aglWinSizeX * aglTheRenderDepth / 8), tFormat);
  	dst = SDL_CreateRGBSurfaceWithFormatFrom(NULL, aglWinSizeX, aglWinSizeY, 0, 0, SDL_GetWindowPixelFormat(theOnlyLonelyWindow));
  	if (SDL_LockTexture(zzzTexture, NULL, &dst->pixels, &dst->pitch) == 0)	{
   		if (SDL_BlitSurface(src, NULL, dst, NULL) != 0) { 
  		  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "surface blit failed: %s", SDL_GetError()); 
          // Panic!
          SDL_Quit();
          exit(5);
  		}
	  	SDL_UnlockTexture(zzzTexture);
	  }
  	else { 
  	  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "zzzTexture lock failed: %s", SDL_GetError());
      // Panic!
      SDL_Quit();
      exit(5);
  	}
	  if(dst) SDL_FreeSurface(dst);
	  if(src) SDL_FreeSurface(src);
	  SDL_RenderClear(zzzRenderer);
	  SDL_RenderCopy(zzzRenderer, zzzTexture, NULL, NULL);
	  SDL_RenderPresent(zzzRenderer);
}
#endif


void aglSwapBuffers(AGLContext ctx)
{
#ifdef USING_SDL1
  // TODO
#endif
#ifdef USING_SDL2
  if(aglTheScreenDepth>8) aglSwapBuffersSDL2Texture(ctx);
  else aglSwapBuffersSDL2Surface(ctx);
#endif
#ifdef USING_NO_SDL
    // TODO: If we have color quickdraw, blit from offscreen pixmap to window
#endif
}

