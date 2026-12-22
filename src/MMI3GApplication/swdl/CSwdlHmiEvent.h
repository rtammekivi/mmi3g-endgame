#ifndef CSWDLHMIEVENT_H
#define CSWDLHMIEVENT_H

#include "CHBString.h"

class CSwdlHmiEventData {
public:
    CSwdlHmiEventData(int id, int, int popup, const CHBString &from, const CHBString &to, int, int);
    ~CSwdlHmiEventData();

    int m_0[11];
};

struct CSwdlHmiEvent {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();
};

CSwdlHmiEvent *createHmiEvent(const CSwdlHmiEventData &data) __asm__("FUN_08612d84");

#endif
