#ifndef CLWTPOISEARCHLISTRESULT_H
#define CLWTPOISEARCHLISTRESULT_H

#pragma interface

#include "CLwtNameListRequest.h"
#include "CLwtPoiMultiSearchResult.h"
#include "CLwtPoiSearchResult.h"

struct SLwtPoiListJob : SLwtPoiResultJob {
    enum { TextSize = 128, MaximumEntries = 30 };

    int m_maximum;
    unsigned m_columnFlags;
    unsigned m_flags;
    unsigned m_details;
    char m_position[TextSize];
    char m_text[TextSize];
};

class CLwtPoiSearchListResult : public CLwtPoiMultiSearchResult {
public:
    enum ListState { ListFailed = 1, ListSearching = 2, ListFinished = 3 };

    CLwtPoiSearchListResult(CNavDataQueue *queue);
    virtual ~CLwtPoiSearchListResult();
    virtual int isFinished(const SLwtPoiRequest &request, int isActive) __asm__("FUN_08f25b64");
    virtual int handleResult(const CLwtPoiResultHandle &handle) __asm__("FUN_08f263c4");

    SLwtPoiListJob *addListJob(const SLwtPoiRequest &request) __asm__("FUN_08f25a60");
    void sendListGetStatus(const CLwtPoiResultHandle &handle) __asm__("FUN_08f25d40");
    int isComplete(const CLwtPoiResultHandle &handle, const SLwtPoiListJob &job) __asm__("FUN_08f25f74");
    int sendList(const CLwtPoiResultHandle &handle, const SLwtPoiListJob &job) __asm__("FUN_08f261e8");

private:
    int m_reserved[2];
    CLwtEntryDetails m_details;
    SLwtPoiListJob m_listJobs[JobAmount];
    unsigned short m_statusHandle;
};

#endif
