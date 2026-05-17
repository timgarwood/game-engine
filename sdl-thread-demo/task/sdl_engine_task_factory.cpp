#include "sdl_engine_task_factory.h"
#include "sdl_task.h"

SDLEngineTaskFactory::SDLEngineTaskFactory()
{
}

SDLEngineTaskFactory::~SDLEngineTaskFactory()
{
}

IEngineTask *SDLEngineTaskFactory::CreateTask(const char *name, EngineTaskFunction func)
{
    return new SDLTask(name, std::move(func));
}