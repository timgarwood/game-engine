#ifndef _ENGINE_IP_ADDRESS_H
#define _ENGINE_IP_ADDRESS_H

#include <inttypes.h>

class EngineIpAddress
{
public:
    EngineIpAddress();
    ~EngineIpAddress();

    void SetIpAddressAny();
    void SetIpV4Address(uint32_t ip);
    void SetPort(uint16_t port);

    uint32_t GetIpV4Address() const;
    uint16_t GetPort() const;
    bool GetIsAny() const;

private:
    bool m_isAny;
    uint32_t m_ipv4Address;
    uint16_t m_port;
};

#endif