#ifndef CONOFFIPCCLIENT_HPP
#define CONOFFIPCCLIENT_HPP

#include "swdl/CSwdlTimer.hpp"

class COnOffIPCEvent;

class COnOffIPCClient : public CHBEventClient
{
public:
    COnOffIPCClient();
    virtual ~COnOffIPCClient();
    virtual void processEvent(COnOffIPCEvent const& event) = 0;
    static void add(COnOffIPCClient* pClient);
    static void remove(COnOffIPCClient* pClient);

    template <class T>
    static void registerClient(T* pClient)
    {
        add(pClient);
    }

    template <class T>
    static void unregisterClient(T* pClient)
    {
        remove(pClient);
    }
};

#endif
