#ifndef _I_ENGINE_MUTEX_FACTORY_H
#define _I_ENGINE_MUTEX_FACTORY_H

class IEngineMutex;

class IEngineMutexFactory
{
public:
    virtual IEngineMutex *CreateMutex() = 0;
};

#endif // _I_ENGINE_MUTEX_FACTORY_H