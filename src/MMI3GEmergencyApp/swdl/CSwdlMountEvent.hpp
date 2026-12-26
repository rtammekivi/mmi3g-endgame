#ifndef CSWDLMOUNTEVENT_HPP
#define CSWDLMOUNTEVENT_HPP

#include "swdl/CSwdlTimer.hpp"

class CSwdlMountEvent
{
private:
    Int32 mData[4];

public:
    bool mSuccess;

    virtual ~CSwdlMountEvent();
};

class CSwdlMountEventClient : public CHBEventClient
{
public:
    CSwdlMountEventClient();
    virtual ~CSwdlMountEventClient();
    virtual void processEvent(CSwdlMountEvent const& event) = 0;
    static void add(CSwdlMountEventClient* pClient);

    template <class T>
    static void registerClient(T* pClient)
    {
        add(pClient);
    }
};

#endif
