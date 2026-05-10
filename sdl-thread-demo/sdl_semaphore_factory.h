#ifndef _SDL_SEMAPHORE_FACTORY_H
#define _SDL_SEMAPHORE_FACTORY_H

#include "iengine_semaphore_factory.h"

class IEngineSemaphore;

class SDLSemaphoreFactory : public IEngineSemaphoreFactory
{
public:
    static SDLSemaphoreFactory *Instance();

    SDLSemaphoreFactory();
    IEngineSemaphore *CreateSemaphore(int initialValue);
};

#endif