#ifndef CASWDLEMERGENCYSOURCEEVENT_HPP
#define CASWDLEMERGENCYSOURCEEVENT_HPP

#include "swdl/CSwdlTimer.hpp"

class CHBEventInfo
{
private:
    char const* mpName;

public:
    CHBEventInfo(char const* pName);
    ~CHBEventInfo();
};

class CASWDLEmergencySourceState
{
private:
    bool mIsAvailable;

public:
    CASWDLEmergencySourceState(bool isAvailable);
    bool isAvailable() const { return mIsAvailable; }
};

class CASWDLEmergencySourceEvent
{
private:
    Int32 mData[4];
    CASWDLEmergencySourceState mState;

    static CHBEventInfo sInfo;

public:
    virtual ~CASWDLEmergencySourceEvent();
    static void send(CASWDLEmergencySourceState const& state);
    bool isAvailable() const { return mState.isAvailable(); }
};

class CASWDLEmergencySourceEventClient : public CHBEventClient
{
public:
    CASWDLEmergencySourceEventClient();
    virtual ~CASWDLEmergencySourceEventClient();
    virtual void processEvent(CASWDLEmergencySourceEvent const& event) = 0;
    static void add(CASWDLEmergencySourceEventClient* pClient);

    template <class T>
    static void registerClient(T* pClient)
    {
        add(pClient);
    }
};

#endif
