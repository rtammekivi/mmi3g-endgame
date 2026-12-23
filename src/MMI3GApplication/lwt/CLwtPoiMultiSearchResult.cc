/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZTV24CLwtPoiMultiSearchResult=0x099229b8 _ZN23CLwtPoiSearchResultBaseC2EP13CNavDataQueue=0x08f2652c _ZN24CLwtPoiMultiSearchResultC1EP13CNavDataQueuePci=0x08f266b0 */
#include "CLwtPoiMultiSearchResult.h"

CLwtPoiMultiSearchResult::CLwtPoiMultiSearchResult(CNavDataQueue *queue, char *jobs, int size)
    : CLwtPoiSearchResultBase(queue), m_jobAmount(0)
{
    for (unsigned short i = 0; i < JobAmount; i++)
        m_jobs[i] = (SLwtPoiResultJob *)(jobs + i * size);
}

void CLwtPoiMultiSearchResult::setRequest(const SLwtPoiRequest &request)
{
    for (unsigned short i = 0; i < JobAmount; i++)
        m_jobs[i]->m_isUsed = 0;
    m_jobAmount = 0;
    CLwtPoiSearchResultBase::setRequest(request);
    isFinished(request, 1);
}

SLwtPoiResultJob *CLwtPoiMultiSearchResult::addJob(const SLwtPoiRequest &request)
{
    if (m_jobAmount < JobAmount) {
        for (unsigned short i = 0; i < JobAmount; i++) {
            if (!m_jobs[i]->m_isUsed) {
                m_jobs[i]->m_isUsed = 1;
                m_jobs[i]->m_handle = request.getHandle();
                m_jobs[i]->m_job = request.getJob();
                m_jobAmount++;
                return m_jobs[i];
            }
        }
    }
    return 0;
}
