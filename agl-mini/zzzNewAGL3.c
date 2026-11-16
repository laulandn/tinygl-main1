
/* This is a tiny fake implementation AGL, attempting to be compatible with Apple's */
/* It uses either Mesa or TinyGL's offscreen rendering */

#include <stdio.h>
#include <stdlib.h>

#include "zzzNewAGL.h"


#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif


GLenum aglGetError()
{
  return aglTheError;
}


GLboolean aglDestroyContext(AGLContext ctx)
{
#ifdef SDL_MACOSCLASSIC_TINYGL
  ostgl_delete_context((ostgl_context_t *)ctx);
#else
  // TODO: Destroy mesa os context here
#endif
  return TRUE;
}


AGLContext aglGetCurrentContext(void)
{
  // We ignore...we only support a single static context...
  return NULL;
}

