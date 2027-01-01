/* sdl3_io_compat.h - SDL2 style SDL_RWFromFP() and value readers on SDL3 (public domain). */
#ifndef SDL3_IO_COMPAT_H
#define SDL3_IO_COMPAT_H

#include <stdio.h>
#include <SDL3/SDL.h>

static size_t SDLCALL CompatFileRead(void *fp, void *ptr, size_t size, SDL_IOStatus *status)
{
    return fread(ptr, 1, size, (FILE *)fp);
}

static size_t SDLCALL CompatFileWrite(void *fp, const void *ptr, size_t size, SDL_IOStatus *status)
{
    return fwrite(ptr, 1, size, (FILE *)fp);
}

static Sint64 SDLCALL CompatFileSeek(void *fp, Sint64 offset, SDL_IOWhence whence)
{
    int from = whence == SDL_IO_SEEK_CUR ? SEEK_CUR : whence == SDL_IO_SEEK_END ? SEEK_END : SEEK_SET;
    return fseek((FILE *)fp, (long)offset, from) ? -1 : (Sint64)ftell((FILE *)fp);
}

static bool SDLCALL CompatFileClose(void *fp)
{
    return fclose((FILE *)fp) == 0;
}

static bool SDLCALL CompatFileKeep(void *fp)
{
    return fflush((FILE *)fp) == 0;
}

static SDL_INLINE SDL_IOStream *CompatIOFromFP(FILE *fp, int autoclose)
{
    SDL_IOStreamInterface io;

    SDL_INIT_INTERFACE(&io);
    io.read = CompatFileRead;
    io.write = CompatFileWrite;
    io.seek = CompatFileSeek;
    io.close = autoclose ? CompatFileClose : CompatFileKeep;
    return SDL_OpenIO(&io, fp);
}

static SDL_INLINE Uint16 CompatReadU16LE(SDL_IOStream *io)
{
    Uint16 v = 0;
    SDL_ReadU16LE(io, &v);
    return v;
}
#endif
