#ifndef _SDL_MUTEX_FACTORY_H
#define _SDL_MUTEX_FACTORY_H

#include "iengine_mutex_factory.h"

class IEngineMutex;

class SDLMutexFactory : public IEngineMutexFactory
{
public:
    static SDLMutexFactory *Instance();

    SDLMutexFactory();
    IEngineMutex *CreateMutex();
};

#endif