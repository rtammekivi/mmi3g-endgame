/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CRouteJobC1ERS_=0x081ffe50 _ZN9CRouteJobD1Ev=0x081fd4b0 _ZN12CRouteJobRefC1EP14CRouteCalcTask=0x081ffe9c _ZN9CRouteJobcv12CRouteJobRefEv=0x081ffeac _ZN9CRouteJobaSE12CRouteJobRef=0x081fd6d4 */
#include "CRouteManager.h"

CRouteJob::operator CRouteJobRef()
{
    return CRouteJobRef(release());
}

void CRouteManager::exchangeJobs()
{
    m_job = m_jobs.exchange(m_job);
}
