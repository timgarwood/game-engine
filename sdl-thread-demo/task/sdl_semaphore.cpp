#include "sdl_semaphore.h"

SDLSemaphore::SDLSemaphore(int initialCount) : m_semaphore(SDL_CreateSemaphore(initialCount))
{
}

SDLSemaphore::~SDLSemaphore()
{
    SDL_DestroySemaphore(m_semaphore);
}

void SDLSemaphore::Post()
{
    SDL_SemPost(m_semaphore);
}

void SDLSemaphore::Wait()
{
    SDL_SemWait(m_semaphore);
}

void SDLSemaphore::Wait(int timeoutMs)
{
    SDL_SemWaitTimeout(m_semaphore, timeoutMs);
}