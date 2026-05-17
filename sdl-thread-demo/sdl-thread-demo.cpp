#define SDL_MAIN_HANDLED

#include "SDL2/SDL.h"
#include "SDL2/SDL_thread.h"
#include "SDL2/SDL_net.h"
#include "callback.h"
#include "callback_queue.h"
#include "sdl_engine_task_factory.h"
#include "sdl_mutex_factory.h"
#include "sdl_semaphore_factory.h"

void callback_1(void *context, void *payload)
{
    int cvalue = reinterpret_cast<intptr_t>(context);
    int pvalue = reinterpret_cast<intptr_t>(payload);
    printf("Callback 1 called with context: %d\n", cvalue);
    printf("Callback 1 called with payload: %d\n", pvalue);
}

int main(int argc, char *argv[])
{
    SDLEngineTaskFactory taskFactory;
    SDLSemaphoreFactory semaphoreFactory;
    SDLMutexFactory mutexFactory;
    CallbackQueue queue("MyQueue", &semaphoreFactory, &mutexFactory, &taskFactory);
    queue.Start();

    Callback cb1(&queue, callback_1, (void *)3);
    cb1.Send((void *)5);
    Callback cb2(&queue, callback_1, (void *)4);
    cb2.Send((void *)5);
    Callback cb3(&queue, callback_1, (void *)5);
    cb3.Send((void *)5);

    int i = 0;
    while (i < 10)
    {
        printf("Main thread doing other work: %d\n", i);
        SDL_Delay(500);
        i++;
    }
    queue.Stop();
    queue.Join();

    printf("Main thread exiting\n");
}
