#ifndef _I_ENGINE_SEMAPHORE_H
#define _I_ENGINE_SEMAPHORE_H

class IEngineSemaphore
{
public:
    virtual void Post() = 0;
    virtual void Wait() = 0;
    virtual void Wait(int timeoutMs) = 0;
};

#endif