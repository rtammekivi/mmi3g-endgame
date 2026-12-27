#include "framework/core/base/HBError.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "onoff/COnOffIPC.hpp"

TRACE_SCOPE_DEF(project_devctrl_onoff_COnOffIPC__tor);
TRACE_SCOPE_DEF(project_devctrl_onoff_COnOffIPC_execute);

COnOffIPC::COnOffIPC()
{
    TRACE_SCOPE(project_devctrl_onoff_COnOffIPC__tor);
    localTraceServerScope.sendFormattedMessage(
        "COnOffIPC::COnOffIPC->Opening IPC Channel 2 ");
    mDevice.open("/dev/ipc/ch2", 1);
#line 41
    HB_CHEAP_ASSERT(mDevice.isOpen() || mDevice.lastError() <= 2);
}

COnOffIPC::~COnOffIPC()
{
#line 46
    HB_CHEAP_ASSERT(mDevice.close() || mDevice.lastError() <= 2);
}

Int32 COnOffIPC::execute()
{
    Int32 delay = 100;
    TRACE_SCOPE(project_devctrl_onoff_COnOffIPC_execute);
    SOnOffIpcStatus status;
    Int32 readResult = mDevice.read(&status, sizeof(status), 2000);
    if (mDevice.lastError() != 1)
    {
        if (readResult == sizeof(status))
        {
            COnOffIPCEvent::create(status)->send();
        }
        else if (mDevice.lastError() == 2)
        {
            delay = 2000;
        }
        else
        {
            localTraceServerScope.sendFormattedError("readResult is %i, expected is %i, last error is %i ", readResult,
                sizeof(status), mDevice.lastError());
#line 76
            HB_CHEAP_ASSERT(mDevice.lastError() <= 2);
            if (!mDevice.isOpen())
            {
                delay = -1;
            }
        }
    }
    return delay;
}
