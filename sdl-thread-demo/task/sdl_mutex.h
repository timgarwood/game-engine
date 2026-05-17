#ifndef _SDL_MUTEX_H
#define _SDL_MUTEX_H

#include "iengine_mutex.h"
#include "SDL2/SDL.h"
#include "SDL2/SDL_mutex.h"

class SDLMutex : public IEngineMutex
{
public:
    SDLMutex();
    virtual ~SDLMutex();

    virtual void Take();
    virtual void Release();

private:
    SDL_mutex *m_mutex;
};

#endif