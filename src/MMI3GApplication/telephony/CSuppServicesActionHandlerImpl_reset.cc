/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
#include "CSuppServicesActionHandlerImpl.h"

void CSuppServicesActionHandlerImpl::reset()
{
    m_services->getFSM().m_result = 0;
    m_services->getFSM().m_reason = 0;
    clearLists();
}
