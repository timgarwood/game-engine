#ifndef _I_CALLBACK_QUEUE_H
#define _I_CALLBACK_QUEUE_H

class ICallback;

class ICallbackQueue
{
public:
    virtual void QueueCallback(ICallback *callback) = 0;
};

#endif