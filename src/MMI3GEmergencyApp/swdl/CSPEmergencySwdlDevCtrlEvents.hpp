#ifndef CSPEMERGENCYSWDLDEVCTRLEVENTS_HPP
#define CSPEMERGENCYSWDLDEVCTRLEVENTS_HPP

#pragma interface

#include "swdl/CHBServiceEvents.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlData.hpp"

class CSPEmergencySwdlDevCtrlResponseEvent : public CHBServiceResponseEvent
{
private:
    SEmergencySwdlDevCtrlResponse mData;

public:
    CSPEmergencySwdlDevCtrlResponseEvent(CHBServiceReference const& destination, UInt32 type, UInt32 attribute);
    virtual ~CSPEmergencySwdlDevCtrlResponseEvent();
    SEmergencySwdlDevCtrlResponse& getData() { return mData; }
    SEmergencySwdlDevCtrlResponse const& getData() const { return mData; }
};

class CSPEmergencySwdlDevCtrlRequestEvent : public CHBServiceRequestEvent
{
private:
    SEmergencySwdlDevCtrlRequest mData;

public:
    CSPEmergencySwdlDevCtrlRequestEvent(CHBServiceReference const& source, UInt32 type);
    CSPEmergencySwdlDevCtrlRequestEvent(IHBIStream const& stream);
    virtual ~CSPEmergencySwdlDevCtrlRequestEvent();
    SEmergencySwdlDevCtrlRequest& getData() { return mData; }
    SEmergencySwdlDevCtrlRequest const& getData() const { return mData; }
};

#endif
