
#ifndef _CALLBACK_QUEUE_H
#define _CALLBACK_QUEUE_H

#include <queue>
#include "icallback_queue.h"

// Forward declaration of Callback class
class ICallback;
class IEngineSemaphoreFactory;
class IEngineMutexFactory;
class IEngineTaskFactory;
class IEngineTask;
class IEngineSemaphore;
class IEngineMutex;

// CallbackQueue manages a thread-safe queue of Callback objects.
// It provides methods to queue callbacks, stop the queue, join the thread, and run the thread function.
class CallbackQueue : public ICallbackQueue
{
public:
    // Constructor: initializes the queue and starts the thread.
    CallbackQueue(const char *name,
                  IEngineSemaphoreFactory *semaphoreFactory,
                  IEngineMutexFactory *mutexFactory,
                  IEngineTaskFactory *taskFactory);

    // Destructor: cleans up resources.
    virtual ~CallbackQueue();

    // Adds a Callback to the queue.
    void QueueCallback(ICallback *callback);
    // The main thread function for processing callbacks.
    int ThreadFunc(void *data);

    // Starts the callback processing thread.
    void Start();
    // Stops the callback processing thread.
    void Stop();
    // Waits for the callback processing thread to finish.
    void Join();

private:
    // The queue of ICallback pointers.
    std::queue<ICallback *> m_queue;
    // task
    IEngineTask *m_task;
    // Mutex for thread safety.
    IEngineMutex *m_mutex;
    // Semaphore for signaling.
    IEngineSemaphore *m_semaphore;
};

#endif // _CALLBACK_QUEUE_H