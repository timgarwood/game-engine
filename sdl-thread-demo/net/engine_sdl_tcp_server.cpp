// std lib includes
#include <functional>

// sdl includes
#include "SDL2/SDL_net.h"

// platform includes
#include "callback.h"
#include "engine_sdl_tcp_server.h"
#include "iengine_task.h"

SDLTCPServer::SDLTCPServer(EngineIpAddress address, IEngineTaskFactory *taskFactory) : m_address(address)
{
    IPaddress ip;
    ip.host = m_address.GetIpV4Address();
    if (m_address.GetIsAny())
    {
        ip.host = INADDR_ANY;
    }
    ip.port = m_address.GetPort();
    m_serverSocket = SDLNet_TCP_Open(&ip);
    if (!m_serverSocket)
    {
        printf("Failed to open TCP socket: %s\n", SDLNet_GetError());
        return;
    }

    m_task = taskFactory->CreateTask("SDLTCPServerTask", std::bind(&SDLTCPServer::ListenInternal, this, std::placeholders::_1));
}

SDLTCPServer::~SDLTCPServer()
{
}

void SDLTCPServer::Listen(Callback *callback)
{
    m_callback = callback;
    m_task->Start();
}

int SDLTCPServer::ListenInternal(void *data)
{
    while (true)
    {
        TCPsocket client = SDLNet_TCP_Accept(m_serverSocket);
        printf("Accept returned!\n");
        if (client)
        {
            printf("Client connected!\n");
            m_callback->Send(client);
        }
        SDL_Delay(100);
    }

    return 0;
}

void SDLTCPServer::StopListening()
{
    SDLNet_TCP_Close(m_serverSocket);

    // stop the listen task
    m_task->Stop();
    printf("Stopped listening task\n");

    // wait for the listen task to finish
    m_task->Join();
    printf("Listen task finished\n");
}