#include "sdl_mutex.h"
#include "sdl_mutex_factory.h"

static SDLMutexFactory *s_sdlMutexFactoryInstance = nullptr;

static SDLMutexFactory *Instance()
{
    if (!s_sdlMutexFactoryInstance)
    {
        s_sdlMutexFactoryInstance = new SDLMutexFactory();
    }
    return s_sdlMutexFactoryInstance;
}

SDLMutexFactory::SDLMutexFactory()
{
}

IEngineMutex *SDLMutexFactory::CreateMutex()
{
    return new SDLMutex();
}