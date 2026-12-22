#ifndef CGTMCDATA_H
#define CGTMCDATA_H

#pragma interface

#include "CGTmcShmDevCtrl.h"
#include "CSGTmcDataClientClientBase.h"

class CTmcDataFSM;

class CGTmcData : public CGTmcComponent, public CSGTmcDataClientClientBase {
public:
    static void *operator new(unsigned size) throw();
    CGTmcData(const CHBString &name, CTmcDataFSM *fsm);
    virtual ~CGTmcData();
    virtual void onRegistered(int result) __asm__("FUN_080eb1e4");
    virtual void onDetails(const CTmcMessageRequests &requests, int clientId) __asm__("FUN_080eb270");
    virtual void v16();
    virtual void onRefresh() __asm__("FUN_080eb348");
    CHBString name() const __asm__("FUN_080e3460");

private:
    CHBString m_name;
    int m_isUnregistered;
    CTmcDataFSM *m_fsm;
};

#endif
