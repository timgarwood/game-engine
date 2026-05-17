#ifndef _IENGINE_TCP_SERVER_H
#define _IENGINE_TCP_SERVER_H

class Callback;

class IEngineTCPServer
{
    virtual void Listen(Callback *callback) = 0;
    virtual void StopListening() = 0;
};

#endif