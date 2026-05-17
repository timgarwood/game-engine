#ifndef _I_ENGINE_TASK_H
#define _I_ENGINE_TASK_h

class IEngineTask
{
public:
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual void Join() = 0;
};

#endif