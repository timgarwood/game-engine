#include "callback.h"
#include "icallback_queue.h"

// Constructor: initializes the callback with a queue, function, and context.
Callback::Callback(ICallbackQueue *queue, CallbackFunctionType func, void *context)
    : m_queue(queue), m_context(context), m_func(func)
{
}

// Destructor.
Callback::~Callback()
{
}

// Sends the callback to the associated queue with the given payload.
void Callback::Send(void *payload)
{
    m_payload = payload;
    m_queue->QueueCallback(this);
}

// Invokes the callback function with the stored context and payload.
void Callback::Invoke()
{
    m_func(m_context, m_payload);
}