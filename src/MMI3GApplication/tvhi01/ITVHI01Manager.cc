/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

#pragma interface

class CTVHI01Connection {
public:
    void setConnected() __asm__("FUN_084268d8");
};

class CTVHI01Listener {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void setAvailable(int isAvailable);
};

class ITVHI01Manager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual int onConnected(int isConnected);
    virtual void vf1c();
    virtual void requestActivate(const int &isActive);
    void receivedConnected() __asm__("FUN_093a5344");

private:
    CTVHI01Listener *m_listener;
    CTVHI01Connection *m_connection;
    int m_isConnected;
    int m_isRequested;
};

extern const CHBTraceInfo traceFromLogDev __asm__("d_09da5268");
extern const char textReceivedConnected[] __asm__("s_09a2478c");

void ITVHI01Manager::receivedConnected()
{
    CHBTrace trace(&traceFromLogDev);
    trace.info(textReceivedConnected);
    m_isConnected = 1;
    m_connection->setConnected();
    onConnected(1);
    m_listener->setAvailable(1);
    if (m_isRequested)
        requestActivate(1);
}
