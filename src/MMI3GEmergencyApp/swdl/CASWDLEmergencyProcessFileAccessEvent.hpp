#ifndef CASWDLEMERGENCYPROCESSFILEACCESSEVENT_HPP
#define CASWDLEMERGENCYPROCESSFILEACCESSEVENT_HPP

#include "framework/core/oswrapper/CHBThread.hpp"
#include "swdl/CASWDLFileAccess.hpp"
#include "swdl/CSwdlFileAccessEvent.hpp"

class CASWDLEmergencyProcessFileAccessEvent : public CSwdlFileAccessEventClient
{
private:
    ISwdlFileAccessListener* mpListener;
    HBOSTypes::ThreadContextID mThreadID;
    bool mIsThreadFinished;

    void processOpened(CSwdlFileAccessEvent const& event);
    void processRead(CSwdlFileAccessEvent const& event);
    void processError(CSwdlFileAccessEvent const& event);

public:
    CASWDLEmergencyProcessFileAccessEvent(ISwdlFileAccessListener* pListener);
    virtual ~CASWDLEmergencyProcessFileAccessEvent();
    virtual void processEvent(CSwdlFileAccessEvent const& event);
    void setWaitForThread(HBOSTypes::ThreadContextID threadID);
};

#endif
