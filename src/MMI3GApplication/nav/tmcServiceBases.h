#ifndef TMCSERVICEBASES_H
#define TMCSERVICEBASES_H

#pragma interface
#include "CHBTrace.h"
#include "tmcEvents.h"

class CHBRefCounted {
public:
    CHBRefCounted();
    virtual ~CHBRefCounted();

private:
    int m_data[4];
};

class CTmcWndServiceBase {
public:
    CTmcWndServiceBase();
    virtual ~CTmcWndServiceBase();
    virtual int slot0(); virtual int slot1(); virtual int slot2(); virtual int slot3(); virtual int slot4(); virtual int slot5(); virtual int slot6(); virtual int slot7();
    virtual void updateBusy();
    virtual void updateWindowPane();
    virtual int slot10(); virtual int slot11();

private:
    int m_data[26];
};

class CTmcWndReplyBase {
public:
    CTmcWndReplyBase();
    virtual ~CTmcWndReplyBase();
    virtual int slot0(); virtual int slot1(); virtual int slot2();
    virtual void responseWindowPane(const CTmcEventList &events, const int &msgIndex, const int &msgId, const int &windowId,
                                    const int &totalEvents);
    virtual int slot3(); virtual int slot4(); virtual int slot5(); virtual int slot6();

private:
    int m_data[26];
};

#endif
