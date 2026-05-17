
#ifndef _CALLBACK_H
#define _CALLBACK_H

#include <functional>
#include "callback_queue.h"
#include "icallback.h"

class ICallbackQueue;

// CallbackFunctionType defines the signature for callback functions.
typedef std::function<void(void *, void *)> CallbackFunctionType;

// Callback represents a function and its context to be executed by a CallbackQueue.
class Callback : public ICallback
{
public:
    // Constructor: associates the callback with a queue, function, and context.
    Callback(ICallbackQueue *queue, CallbackFunctionType func, void *context);
    // Destructor.
    virtual ~Callback();

    // Sends the callback with a payload to the queue.
    void Send(void *payload);
    // Invokes the callback function with its context and payload.
    void Invoke();

private:
    // Reference to the associated CallbackQueue.
    ICallbackQueue *m_queue;
    // Context pointer for the callback.
    void *m_context;
    // Payload pointer for the callback.
    void *m_payload;
    // The function to be called.
    CallbackFunctionType m_func;
};

#endif // _CALLBACK_H