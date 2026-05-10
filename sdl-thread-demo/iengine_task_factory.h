#ifndef _I_ENGINE_TASK_FACTORY_H
#define _I_ENGINE_TASK_FACTORY_H

class IEngineTask;

#include <functional>
typedef std::function<int(void*)> EngineTaskFunction;

class IEngineTaskFactory
{
public:
    virtual IEngineTask *CreateTask(const char *name, EngineTaskFunction func) = 0;
};

#endif // _I_ENGINE_TASK_FACTORY_H