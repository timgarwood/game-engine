#ifndef _ENGINE_SDL_TCP_SERVER_H
#define _ENGINE_SDL_TCP_SERVER_H

#include "engine_ip_address.h"
#include "iengine_tcp_server.h"
#include "iengine_task_factory.h"
#include "SDL2/SDL_net.h"

class IEngineTask;
class Callback;

class SDLTCPServer : public IEngineTCPServer
{
public:
    SDLTCPServer(EngineIpAddress address, IEngineTaskFactory *taskFactory);
    virtual ~SDLTCPServer();

    virtual void Listen(Callback *callback);
    virtual void StopListening();

private:
    int ListenInternal(void *data);

    EngineIpAddress m_address;
    IEngineTask *m_task;
    Callback *m_callback;
    TCPsocket m_serverSocket;
};

#endif