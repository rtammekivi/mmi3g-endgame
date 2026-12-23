#ifndef CLWTPOIDETAILRESULT_H
#define CLWTPOIDETAILRESULT_H

#pragma interface

#include "CLwtPoiDetailBuilder.h"
#include "CLwtPoiMultiSearchResult.h"

struct SLwtPoiDetailJob : public SLwtPoiResultJob {
    char m_name[128];
    short m_country;
};

class CLwtPoiDetailResult : public CLwtPoiMultiSearchResult {
public:
    CLwtPoiDetailResult(CNavDataQueue *queue);
    virtual ~CLwtPoiDetailResult();
    virtual int isFinished(const SLwtPoiRequest &request, int isActive) __asm__("FUN_08f25100");
    virtual int handleResult(const CLwtPoiResultHandle &handle) __asm__("FUN_08f25384");

private:
    SLwtPoiDetailJob *addDetailJob(const SLwtPoiRequest &request) __asm__("FUN_08f25024");
    CLwtPoiResultEntry *findEntry(const char *name, const CLwtPoiResultList *list, unsigned short amount) __asm__("FUN_08f25158");
    int sendDetails(int error, const CLwtPoiResultEntry *entry, const SLwtPoiDetailJob *job) __asm__("FUN_08f251bc");

    CLwtPoiDetailBuilder m_builder;
    SLwtPoiDetailJob m_details[JobAmount];
};

#endif
