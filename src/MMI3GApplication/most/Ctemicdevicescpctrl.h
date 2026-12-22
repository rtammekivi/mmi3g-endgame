#ifndef CTEMICDEVICESCPCTRL_H
#define CTEMICDEVICESCPCTRL_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo deviceControlTrace __asm__("d_09d08e98");

struct CtemicscpApiEvent {
    char m_0[20];
    int m_type;
};

class Ctemicdevicescpctrl : public CtemicscpEventHandler, public CtemicscpapiListener {
public:
    Ctemicdevicescpctrl(const char *name);
    virtual ~Ctemicdevicescpctrl();
    virtual void processEvent(CtemicscpEvent *event) __asm__("FUN_089ed7d4");
    virtual int onCommand(Ctemicscpapi *api, const int &type) = 0;
    virtual int onDisconnected(Ctemicscpapi *api, const int &type) = 0;
    virtual int onConnected(Ctemicscpapi *api, const int &type) = 0;
    virtual int onReset(Ctemicscpapi *api, const int &type) = 0;
    virtual int onError(Ctemicscpapi *api, const int &type) = 0;

private:
    void setConnected(int connected) __asm__("FUN_089ed7c4");

    int m_connected;
    Ctemicscpapi *m_api;
};

#endif
