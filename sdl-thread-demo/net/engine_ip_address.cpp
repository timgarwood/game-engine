#include "engine_ip_address.h"

EngineIpAddress::EngineIpAddress() : m_ipv4Address(0), m_port(0)
{
}

EngineIpAddress::~EngineIpAddress()
{
}

void EngineIpAddress::SetIpV4Address(uint32_t ip)
{
    m_ipv4Address = ip;
    m_isAny = false;
}

void EngineIpAddress::SetPort(uint16_t port)
{
    m_port = port;
}

void EngineIpAddress::SetIpAddressAny()
{
    m_isAny = true;
    m_ipv4Address = 0;
}

uint32_t EngineIpAddress::GetIpV4Address() const
{
    return m_ipv4Address;
}

uint16_t EngineIpAddress::GetPort() const
{
    return m_port;
}

bool EngineIpAddress::GetIsAny() const
{
    return m_isAny;
}