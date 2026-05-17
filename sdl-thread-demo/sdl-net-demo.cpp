#define SDL_MAIN_HANDLED

// std lib includes

// sdl includes
#include "SDL2/SDL.h"
#include "SDL2/SDL_thread.h"
#include "SDL2/SDL_net.h"

// platform includes
#include "callback.h"
#include "callback_queue.h"
#include "sdl_engine_task_factory.h"
#include "sdl_mutex_factory.h"
#include "sdl_semaphore_factory.h"
#include "engine_sdl_tcp_server.h"

void callback_1(void *context, void *payload)
{
    printf("Got a connection!\n");
}

int main(int argc, char *argv[])
{
    SDLEngineTaskFactory taskFactory;
    SDLSemaphoreFactory semaphoreFactory;
    SDLMutexFactory mutexFactory;
    EngineIpAddress listenIpAddress;
    listenIpAddress.SetIpAddressAny();
    listenIpAddress.SetPort(12345);

    CallbackQueue queue("MyQueue", &semaphoreFactory, &mutexFactory, &taskFactory);
    queue.Start();

    Callback callback(&queue, callback_1, nullptr);

    SDLTCPServer server(listenIpAddress, &taskFactory);
    server.Listen(&callback);

    int i = 0;
    while (i < 10)
    {
        printf("Main thread doing other work: %d\n", i);
        SDL_Delay(500);
        i++;
    }

    queue.Stop();
    queue.Join();

    server.StopListening();

    printf("Main thread exiting\n");
}
