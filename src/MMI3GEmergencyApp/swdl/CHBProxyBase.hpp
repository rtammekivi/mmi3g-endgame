#ifndef CHBPROXYBASE_HPP
#define CHBPROXYBASE_HPP

#include "swdl/CHBServiceEvents.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlTypes.hpp"

class CHBClientBase;

struct SHBProxyInfo
{
    Int32 mMajorVersion;
    Int32 mMinorVersion;
    Int32 mNumAttributes;
    Int32 mNumRequests;
    Int32 mNumResponses;
    Int32 mReserved;
    UInt32 const* mpRequestIndices;
    UInt32 const* mpRequests;
};

class CHBProxyBase
{
private:
    Int32 mReserved0[3];

protected:
    Int32 mRequestID;

private:
    Int32 mReserved1[4];

protected:
    CHBVersion mVersion;

private:
    Int32 mReserved2[14];

protected:
    CHBProxyBase(char const* pName, UInt32 instance, UInt32 numAttributes, SHBProxyInfo const& info,
        EHBAttributeState* pAttributeStates, EHBAttributeState* pResponseStates);
    void close();
    void setAttributeState(UInt32 attribute, EHBAttributeState state);
    void dispatch(UInt32 attribute, UInt32 id, UInt32 type, Int32 requestID);
    void registerRequest(UInt32 request, Int32 requestID, CHBClientBase* pClient);
    void sendRequest(CHBServiceRequestEvent* pEvent);

public:
    virtual ~CHBProxyBase();
};

#endif
