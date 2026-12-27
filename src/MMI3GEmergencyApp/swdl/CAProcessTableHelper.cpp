#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CAProcessTableHelper.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CAProcessTableHelper_pid_to_name);
TRACE_SCOPE_DEF(project_devctrl_swdl_CAProcessTableHelper_name_to_pid);

bool CAProcessTableHelper::isRunning(CSwdlString const& name)
{
    return nameToPid(name.getBuffer()) != -1;
}
