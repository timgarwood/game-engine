#include "sdl_mutex.h"

SDLMutex::SDLMutex() : m_mutex(SDL_CreateMutex())
{
}

SDLMutex::~SDLMutex()
{
    SDL_DestroyMutex(m_mutex);
}

void SDLMutex::Take()
{
    SDL_LockMutex(m_mutex);
}

void SDLMutex::Release()
{
    SDL_UnlockMutex(m_mutex);
}