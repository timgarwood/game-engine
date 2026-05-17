#ifndef _SDL_ENGINE_TASK_FACTORY_H
#define _SDL_ENGINE_TASK_FACTORY_H

#include "iengine_task_factory.h"

class SDLEngineTaskFactory : public IEngineTaskFactory
{
public:
    SDLEngineTaskFactory();
    virtual ~SDLEngineTaskFactory();

    virtual IEngineTask *CreateTask(const char *name, EngineTaskFunction func);
};

#endif