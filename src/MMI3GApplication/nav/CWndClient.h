#ifndef CWNDCLIENT_H
#define CWNDCLIENT_H

#pragma interface
#include "tmcServiceBases.h"

class CWndClient : public CHBRefCounted, public CTmcWndServiceBase, public CTmcWndReplyBase {
public:
    CWndClient();
    virtual ~CWndClient();
    virtual int request0();
    virtual void receiveWindowPane(const CTmcEventList &events, const int &msgId, const int &msgIndex, const int &totalEvents)
        __asm__("FUN_085aba00");
    virtual int slot0(); virtual int slot1(); virtual int slot2();
    virtual void requestWindowPane(const int &windowSize, const int &offset, const int &msgId, const int &windowId)
        __asm__("FUN_085ab8f4");

private:
    int m_windowId;
    int m_busy;
    int m_windowSize;
};

#endif
