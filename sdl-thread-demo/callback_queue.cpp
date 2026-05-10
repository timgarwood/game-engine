#include "callback.h"
#include "callback_queue.h"
#include "iengine_semaphore_factory.h"
#include "iengine_task_factory.h"
#include "iengine_mutex_factory.h"
#include "iengine_mutex.h"
#include "iengine_semaphore.h"
#include "iengine_task.h"
#include <functional>

#define SEM_WAIT_TIMEOUT_MS 100

extern "C"
{
    static int c_threadFunc(void *data)
    {
        CallbackQueue *queue = reinterpret_cast<CallbackQueue *>(data);
        return queue->ThreadFunc(nullptr);
    }
}

CallbackQueue::CallbackQueue(const char *name,
                             IEngineSemaphoreFactory *semaphoreFactory,
                             IEngineMutexFactory *mutexFactory,
                             IEngineTaskFactory *taskFactory) : m_queue(),
                                                                m_mutex(mutexFactory->CreateMutex()),
                                                                m_semaphore(semaphoreFactory->CreateSemaphore(0)),
                                                                m_task(taskFactory->CreateTask(name, std::bind(&CallbackQueue::ThreadFunc, this, std::placeholders::_1)))
{
}

CallbackQueue::~CallbackQueue()
{
    if (m_semaphore != nullptr)
    {
        delete m_semaphore;
        m_semaphore = nullptr;
    }

    if (m_mutex != nullptr)
    {
        delete m_mutex;
        m_mutex = nullptr;
    }
}

void CallbackQueue::QueueCallback(ICallback *callback)
{
    m_mutex->Take();

    m_queue.push(callback);

    m_mutex->Release();

    m_semaphore->Post();
}

int CallbackQueue::ThreadFunc(void *data)
{
    m_semaphore->Wait(SEM_WAIT_TIMEOUT_MS);
    if (m_queue.empty())
    {
        return 0;
    }

    m_mutex->Take();

    ICallback *cb = m_queue.front();
    m_queue.pop();

    m_mutex->Release();

    cb->Invoke();

    return 0;
}

void CallbackQueue::Start()
{
    m_task->Start();
}

void CallbackQueue::Stop()
{
    m_task->Stop();
}

void CallbackQueue::Join()
{
    m_task->Join();
}