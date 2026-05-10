#include "sdl_semaphore.h"
#include "sdl_semaphore_factory.h"

static SDLSemaphoreFactory *s_sdlSemaphoreFactoryInstance = nullptr;

static SDLSemaphoreFactory *Instance()
{
    if (!s_sdlSemaphoreFactoryInstance)
    {
        s_sdlSemaphoreFactoryInstance = new SDLSemaphoreFactory();
    }
    return s_sdlSemaphoreFactoryInstance;
}

SDLSemaphoreFactory::SDLSemaphoreFactory()
{
}

IEngineSemaphore *SDLSemaphoreFactory::CreateSemaphore(int initialValue)
{
    return new SDLSemaphore(initialValue);
}