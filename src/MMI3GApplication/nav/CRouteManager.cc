/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN15CRouteContainerC1Ev=0x08217e80 _ZN13CRouteWatcherC1EP13CRouteManager=0x0820b08c _ZN13CRouteManagerC1Ev=0x081ffc84 _ZN13CRoutePreviewC1EP13CRouteManager=0x081ff8f4 _ZN15CRouteDeviationC1EP13CRouteManager=0x081ffa14 _ZN15CRouteRemainingC1EP13CRouteManager=0x081ffc14 _ZN9CRouteJobC1EP14CRouteCalcTask=0x081fd4a0 _ZN14CRouteJobQueueC1EP13CRouteManager=0x082027b0 _ZN15CRouteInfoStateC1Ei=0x082026c4 _ZN12CNonHriStateC1Ev=0x081fd1b4 */
#include "CRouteManager.h"

extern const char textAlive[] __asm__("s_09419d5c");
extern const char textInfoChanged[] __asm__("s_09419cf8");

void prepareWork() __asm__("FUN_08203a44");

void CRouteManager::checkCalculations()
{
    if (!m_job.isEmpty()) {
        if (m_job.get()->isActive())
            m_job.get()->stop();
        else
            m_job.reset(0);
    }
    if (m_remaining.isActive())
        m_remaining.stop();
    if (m_preview.isActive())
        m_preview.stop();
    if (m_deviation.isActive())
        m_deviation.stop();
}

void CRouteManager::checkRouteForChanges()
{
    SRouteEngine &engine = m_engine;
    if (!engine.m_reporter->isIdle(0))
        return;
    CRoute *active = m_routes.route(ROUTE_ACTIVE);
    if (!active)
        return;
    if (m_infoState.update(active)) {
        engine.m_reporter->sendChange(active->handle(), m_infoState.first(), m_infoState.last());
    }
    if (m_isNonHriActive) {
        int change;
        if (checkNonHri(active, &change)) {
            logMessage(routeLogInfo, textInfoChanged, change, m_nonHri.count(), m_nonHri.index());
            engine.m_reporter->sendInfoChange(active->handle(), change, m_nonHri.count(), m_nonHri.index());
        }
    }
}

CRouteManager::CRouteManager()
    : m_preview(this), m_deviation(this), m_remaining(this), m_watcher(this), m_job(0), m_jobs(this), m_25538(0),
      m_2553c(0), m_25540(0), m_infoState(-1), m_isNonHriActive(0)
{
    m_routes.restore();
}

int CRouteManager::work(unsigned count)
{
    int isBusy = 0;
    if (!(count & 63))
        logMessage(routeLogInfo, textAlive);
    prepareWork();
    m_engine.m_reporter->isIdle(1);
    if (m_routes.hasChanges()) {
        isBusy = 1;
        m_routes.sendChanges();
    } else if (m_routes.hasTimeout()) {
        m_routes.sendChanges();
    }
    checkRouteForChanges();
    checkCalculations();
    checkRemaining();
    checkRouteAfterInterDestination();
    exchangeJobs();
    SRouteEngine &engine = m_engine;
    if (engine.m_reporter->work(this))
        isBusy = 1;
    if (engine.m_reporter->work(this))
        isBusy = 1;
    if (engine.m_reporter->work(this))
        isBusy = 1;
    return isBusy;
}
