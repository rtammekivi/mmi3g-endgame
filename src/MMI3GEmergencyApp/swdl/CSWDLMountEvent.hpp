#ifndef CSWDLMOUNTEVENT_HPP
#define CSWDLMOUNTEVENT_HPP

#include "swdl/CSwdlTimer.hpp"

enum ESwdlMountResult
{
    MOUNT_RESULT_NONE = 0,
    MOUNT_RESULT_MOUNT_FAILED = 1,
    MOUNT_RESULT_MOUNTED = 2,
    MOUNT_RESULT_UNMOUNT_FAILED = 3,
    MOUNT_RESULT_UNMOUNTED = 4
};

class CSWDLMountEvent
{
private:
    Int32 mData[4];
    ESwdlMountResult mResult;

public:
    virtual ~CSWDLMountEvent();
    static void send(ESwdlMountResult const& result);
    ESwdlMountResult getResult() const { return mResult; }
};

class CSWDLMountEventClient : public CHBEventClient
{
public:
    CSWDLMountEventClient();
    virtual ~CSWDLMountEventClient();
    virtual void processEvent(CSWDLMountEvent const& event) = 0;
    static void add(CSWDLMountEventClient* pClient);
    static void remove(CSWDLMountEventClient* pClient);
};

#endif
