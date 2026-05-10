#ifndef _SDL_TASK_H
#define _SDL_TASK_H

#include "iengine_task.h"
#include "iengine_task_factory.h"

class SDL_Thread;

class SDLTask : public IEngineTask
{
public:
    SDLTask(const char *name, EngineTaskFunction func);
    virtual ~SDLTask();

    virtual void Start();
    void StartInternal();
    virtual void Stop();
    virtual void Join();

private:
    const char *m_name;
    bool m_running;
    SDL_Thread *m_task;
    EngineTaskFunction m_function;
};

#endif