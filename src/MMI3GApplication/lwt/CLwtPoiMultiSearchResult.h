#ifndef CLWTPOIMULTISEARCHRESULT_H
#define CLWTPOIMULTISEARCHRESULT_H

#pragma interface

#include "CLwtPoiSearchResultBase.h"

struct SLwtPoiResultJob {
    int m_isUsed;
    unsigned short m_handle;
    unsigned short m_job;
};

class CLwtPoiMultiSearchResult : public CLwtPoiSearchResultBase {
public:
    enum { JobAmount = 8 };

    CLwtPoiMultiSearchResult(CNavDataQueue *queue, char *jobs, int size);
    virtual ~CLwtPoiMultiSearchResult();
    virtual void setRequest(const SLwtPoiRequest &request) __asm__("FUN_08f26708");

    SLwtPoiResultJob *addJob(const SLwtPoiRequest &request) __asm__("FUN_08f26764");
    void removeJob(SLwtPoiResultJob *job) __asm__("FUN_08f267e8");

    SLwtPoiResultJob *m_jobs[JobAmount];
    unsigned short m_jobAmount;
};

#endif
