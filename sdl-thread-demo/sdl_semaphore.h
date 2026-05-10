#ifndef _SDL_SEMAPHORE_H
#define _SDL_SEMAPHORE_H

#include "iengine_semaphore.h"
#include "SDL2/SDL.h"
#include "SDL2/SDL_mutex.h"

class SDLSemaphore : public IEngineSemaphore
{
public:
    SDLSemaphore(int initialCount);
    virtual ~SDLSemaphore();

    virtual void Post();
    virtual void Wait();
    virtual void Wait(int timeoutMs);

private:
    SDL_sem *m_semaphore;
};

#endif