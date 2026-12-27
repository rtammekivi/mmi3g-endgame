#include "onoff/COnOffIPC.hpp"

COnOffIPCStatusEvent::COnOffIPCStatusEvent(SOnOffIpcStatus const& status)
    : mStatus(status)
{
}
