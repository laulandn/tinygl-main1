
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
SDL_Texture *zzzTexture = NULL;
SDL_Renderer *zzzRenderer = NULL;
// ...or...
SDL_Surface *zzzSurface=NULL;
// ...or...
// TODO: An offscreen pixmap...
#endif


// TODO: SDL1 
AGLContext aglCreateContext(AGLPixelFormat pix, AGLContext share)
{
    fprintf(stderr,"aglCreateContext....\n"); fflush(stderr);
#ifdef USING_NO_SDL
    // GLUT should have already opened a window, but if not, we'll get our own
    if(!theOnlyLonelyWindow) {
      // TODO: Open a new window just for AGL...
    }
#endif
    if(!theOnlyLonelyWindow) {
      fprintf(stderr,"theOnlyLonelyWindow failed!\n"); fflush(stderr); 
      aglTheError=AGL_BAD_CONTEXT;
      return NULL;
    }  
#ifdef USING_SDL1
    // TODO Get actual current display depth
#endif
#ifdef USING_SDL2
    SDL_GetWindowSize(theOnlyLonelyWindow,&aglWinSizeX,&aglWinSizeY);
    aglTheScreenDepth=SDL_BITSPERPIXEL(SDL_GetWindowPixelFormat(theOnlyLonelyWindow));
#endif
    fprintf(stderr,"aglTheScreenDepth is %d\n",aglTheScreenDepth); fflush(stderr);
    fprintf(stderr,"aglTheRenderDepth is %d\n",aglTheRenderDepth); fflush(stderr);
#ifdef SDL_MACOSCLASSIC_TINYGL
    int tDepth=aglTheRenderDepth;
    if(aglTheRenderDepth==32) {
      // NOTE: This doesn't work in aglSwapBuffers...can't fool SDL...
      fprintf(stderr,"NOTE: Requested 32 bit, switching to 16!\n"); fflush(stderr);
      tDepth=16;
    }
  	osContext = ostgl_create_context(aglWinSizeX,aglWinSizeY,tDepth);
	  ostgl_make_current(osContext);
	  osBuffer=osContext->pixels;
#else
    // If not TinyGL offscreen, then we must be using Mesa
    int format=OSMESA_BGR;
    if(aglTheRenderDepth==32) format=OSMESA_ARGB;  // Not sure this is right...
    int factor=2;
    if(aglTheRenderDepth==32) factor=4;
    // TODO: The context is obviously not QUITE right...
  	osContext=OSMesaCreateContext(format,NULL);
  	osBuffer=(char *)malloc(aglWinSizeX*aglWinSizeY*factor);
    if(!osBuffer) {
      fprintf(stderr,"osBuffer failed!\n"); fflush(stderr); 
      aglTheError=AGL_BAD_CONTEXT;
      return NULL;
    }  
    GLboolean res=OSMesaMakeCurrent((OSMesaContext)osContext,osBuffer,GL_UNSIGNED_BYTE,aglWinSizeX,aglWinSizeY);
    if(!res) {
      fprintf(stderr,"OSMesaMakeCurrent failed!\n"); fflush(stderr); 
      aglTheError=AGL_BAD_CONTEXT;
      return NULL;
    }  
    else { fprintf(stderr,"got OSMesaMakeCurrent\n"); fflush(stderr); } 
#endif
    if(!osBuffer) {
      fprintf(stderr,"osBuffer failed!\n"); fflush(stderr);
      aglTheError=AGL_BAD_CONTEXT;
      return NULL;
    }
    else { fprintf(stderr,"got osBuffer\n"); fflush(stderr); } 
    if(!osContext) {
      fprintf(stderr,"osContext failed!\n"); fflush(stderr);
      aglTheError=AGL_BAD_CONTEXT;
      return NULL;
    }
    else { fprintf(stderr,"got osContext\n"); fflush(stderr); } 
#ifdef USING_SDL1
    // TODO Set up what we'll need
#endif
#ifdef USING_SDL2
    if(aglTheScreenDepth>8) {
      zzzRenderer = SDL_CreateRenderer(theOnlyLonelyWindow, -1, SDL_RENDERER_PRESENTVSYNC);	
      if(!zzzRenderer) {
        fprintf(stderr,"SDL_CreateRenderer failed!\n"); fflush(stderr);
        aglTheError=AGL_BAD_CONTEXT;
        return NULL;
      }  
      else { fprintf(stderr,"got zzzRenderer\n"); fflush(stderr); } 
      zzzTexture = SDL_CreateTexture(zzzRenderer, SDL_GetWindowPixelFormat(theOnlyLonelyWindow), SDL_TEXTUREACCESS_STREAMING, aglWinSizeX,aglWinSizeY);
      if(!zzzTexture) {
        fprintf(stderr,"SDL_CreateTexture failed!\n"); fflush(stderr);
        aglTheError=AGL_BAD_CONTEXT;
        return NULL;
      }  
      else { fprintf(stderr,"got zzzTexture\n"); fflush(stderr); }
    }
    else {
      zzzSurface=SDL_GetWindowSurface(theOnlyLonelyWindow);
      if(!zzzSurface) {
        fprintf(stderr,"SDL_GetWindowSurface failed!\n"); fflush(stderr);
            // Panic!
            SDL_Quit();
            exit(5);
      }  
    }
#endif
#ifdef USING_NO_SDL
    // TODO: Set up offscreen pixmap based on OpenGL offscreen...
#endif
    fprintf(stderr,"aglCreateContext done\n"); fflush(stderr);
    return (AGLContext)osContext;
}
