/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetTxGain __asm__("d_09d0fe48");
extern const char s_0985600c[];
extern const char s_09856040[];
extern const char s_098561f0[];

int mostSetTxGain(int isHigh) __asm__("FUN_093719a8");
short startNetServiceThread(const char *name) __asm__("FUN_08ddf080");

struct SNetServiceBuffer {
    int m_0[15];
};

void resetNetServiceBuffer(SNetServiceBuffer *buffer) __asm__("FUN_08de4c84");
int openNetService(int isSlave, SNetServiceBuffer *buffer, int channel, int handle) __asm__("FUN_09370a70");

class CNetServiceListener {
public:
    virtual void listener0();
    virtual void listener1();
    virtual void listener2();
    virtual void listener3();
    virtual void listener4();
    virtual void listener5();
    virtual void listener6();
    virtual void listener7();
    virtual void listener8();
    virtual void listener9();
    virtual void listener10();
    virtual void started(const int &isRunning);
};

class CNetServiceOwner {
public:
    int handle() const { return m_handle; }
    CNetServiceListener &listener() { return m_listener; }

private:
    char m_owner[116];
    CNetServiceListener m_listener;
    char m_120[632];
    int m_handle;
};

class CHBNetServiceWrapper {
public:
    void setTxGain(int gain) __asm__("FUN_08ddee90");
    void start(int mode) __asm__("FUN_08ddf0a0");

private:
    enum { Low, High };
    enum { Master = 1 };

    char m_0[84];
    int m_isSlave;
    CNetServiceOwner *m_owner;
    SNetServiceBuffer m_buffer;
    short m_thread;
};

void CHBNetServiceWrapper::setTxGain(int gain)
{
    CHBTrace trace(&traceSetTxGain);
    switch (gain) {
    case Low:
        trace.info(s_0985600c);
        mostSetTxGain(0);
        break;
    case High:
        trace.info(s_09856040);
        mostSetTxGain(1);
        break;
    }
}

void CHBNetServiceWrapper::start(int mode)
{
    resetNetServiceBuffer(&m_buffer);
    m_isSlave = mode != Master;
    int channel = mode == Master ? 256 : 0xffff;
    if (openNetService(m_isSlave, &m_buffer, channel, m_owner->handle()) == 0)
        m_thread = startNetServiceThread(s_098561f0);
    else
        m_owner->listener().started(0);
}
