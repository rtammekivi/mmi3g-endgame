#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CSwdlProgress.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_GProgressCtrl_ctor);
TRACE_SCOPE_DEF(project_devctrl_swdl_GProgressCtrl_processEvent);

CGProgressCtrl::CGProgressCtrl(Int32 numProcesses)
{
    TRACE_SCOPE(project_devctrl_swdl_GProgressCtrl_ctor);
    mNumProcesses = numProcesses;
    mProcess = 0;
    mPercent = 0;
    mResult = 0;
    registerClient(this);
    localTraceServerScope.sendFormattedMessage("CGProgressCtrl::CGProgressCtrl(%d)\n ", numProcesses);
}

CGProgressCtrl::~CGProgressCtrl()
{
    unregisterClient(this);
}

UInt16 CGProgressCtrl::getProcess() const
{
    return mProcess;
}

UInt16 CGProgressCtrl::getNumProcesses() const
{
    return mNumProcesses;
}

Int32 CGProgressCtrl::getPercent() const
{
    return mPercent;
}

Int32 CGProgressCtrl::getResult() const
{
    return mResult;
}
