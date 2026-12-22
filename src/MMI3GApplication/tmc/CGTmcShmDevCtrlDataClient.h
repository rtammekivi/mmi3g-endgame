#ifndef CGTMCSHMDEVCTRLDATACLIENT_H
#define CGTMCSHMDEVCTRLDATACLIENT_H

#pragma interface

#include "CGTmcCentralBuilder.h"
#include "CSGTmcDataClientClientBase.h"

class CGTmcShmDevCtrlDataClient : public CSGTmcDataClientClientBase, public CTmcTask, public CTmcDataListener {
public:
    static void *operator new(unsigned size) throw();
    CGTmcShmDevCtrlDataClient(const CHBString &name, CGTmcDataHandler *dataHandler, CTmcSharedMemory *memory);
    virtual ~CGTmcShmDevCtrlDataClient();
    virtual void memInit(const int &address, const int &length, const int &pid, const CHBString &path, const int &offset)
        __asm__("FUN_080e2f58");
    virtual void v56();
    virtual void onMessages(const CTmcEventList &events, const CTmcIdList &storageIds);
    virtual void onDetails(const CTmcEventList &events, const CTmcIdList &storageIds);
    virtual void setDataHandler(CGTmcDataHandler *dataHandler);

private:
    CGTmcDataHandler *m_dataHandler;
};

#endif
