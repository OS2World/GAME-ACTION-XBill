/* sdl3_surface_compat.h - SDL2 style SDL_CreateRGBSurface on SDL3 (public domain). */
#ifndef SDL3_SURFACE_COMPAT_H
#define SDL3_SURFACE_COMPAT_H

#include <SDL3/SDL.h>

static SDL_INLINE SDL_Surface *CompatCreateRGBSurface(int flags, int w, int h, int depth,
                                                      Uint32 r, Uint32 g, Uint32 b, Uint32 a)
{
    SDL_PixelFormat format;
    (void)flags;
    if (!r && !g && !b && !a && depth == 32)
        format = SDL_PIXELFORMAT_XRGB8888;
    else if (!r && !g && !b && !a && depth == 16)
        format = SDL_PIXELFORMAT_RGB565;
    else
        format = SDL_GetPixelFormatForMasks(depth, r, g, b, a);
    return SDL_CreateSurface(w, h, format);
}

static SDL_INLINE SDL_Surface *CompatCreateRGBSurfaceFrom(void *pixels, int w, int h, int depth, int pitch,
                                                          Uint32 r, Uint32 g, Uint32 b, Uint32 a)
{
    SDL_PixelFormat format = (!r && !g && !b && !a && depth == 32) ? SDL_PIXELFORMAT_XRGB8888
                             : SDL_GetPixelFormatForMasks(depth, r, g, b, a);
    return SDL_CreateSurfaceFrom(w, h, format, pixels, pitch);
}

#endif
