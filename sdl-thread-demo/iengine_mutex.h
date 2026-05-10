#ifndef _I_ENGINE_MUTEX_H
#define _I_ENGINE_MUTEX_H

class IEngineMutex
{
public:
    virtual void Take() = 0;
    virtual void Release() = 0;
};

#endif