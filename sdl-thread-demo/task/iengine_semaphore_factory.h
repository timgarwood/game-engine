#ifndef _I_ENGINE_SEMAPHORE_FACTORY_H
#define _I_ENGINE_SEMAPHORE_FACTORY_H

class IEngineSemaphore;

class IEngineSemaphoreFactory
{
public:
    virtual IEngineSemaphore *CreateSemaphore(int initialCount) = 0;
};

#endif // _I_ENGINE_SEMAPHORE_FACTORY_H