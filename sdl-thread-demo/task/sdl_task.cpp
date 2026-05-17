#include "sdl_task.h"
#include "SDL2/SDL.h"

extern "C"
{
    static int c_threadFunc(void *data)
    {
        SDLTask *task = reinterpret_cast<SDLTask *>(data);
        task->StartInternal();
        return 0;
    }
}
SDLTask::SDLTask(const char *name, EngineTaskFunction function) : m_name(name),
                                                                  m_function(function),
                                                                  m_running(true),
                                                                  m_task(nullptr)
{
}

SDLTask::~SDLTask()
{
    m_running = false;
    if (m_task != nullptr)
    {
        SDL_WaitThread(m_task, nullptr);
    }
}

void SDLTask::Start()
{
    m_task = SDL_CreateThread(c_threadFunc, m_name, this);
}

void SDLTask::StartInternal()
{
    while (m_running)
    {
        m_function(nullptr);
    }
}

void SDLTask::Stop()
{
    m_running = false;
}

void SDLTask::Join()
{
    SDL_WaitThread(m_task, nullptr);
}