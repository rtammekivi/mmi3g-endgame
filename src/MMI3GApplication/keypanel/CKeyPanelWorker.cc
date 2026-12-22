/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBChannelC1Ev=0x0807ff34 _ZN10CHBChannelD1Ev=0x0807ff4c _ZN9CHBThreadC2Ev=0x08c781e8 _ZTV15CKeyPanelWorker=0x0959b4ec _ZN15CKeyPanelWorkerC1Ev=0x085fc024 _ZN15CKeyPanelBufferC1Ev=0x085fd044 _ZN15CKeyPanelBufferD1Ev=0x085fd074 */
#include "CBitInterpreter.h"

enum { OPEN_READ = 1, READ_SIZE = 254, RETRY_WAIT = 2000 };

int getWatchdogTimeout() __asm__("FUN_08084014");

class CHBThread {
public:
    CHBThread();
    virtual ~CHBThread();

private:
    int m_data[10];
};

class CKeyPanelReceiver {
public:
    virtual ~CKeyPanelReceiver();
    virtual void slot2();
    virtual void process();
};

CKeyPanelReceiver &getReceiver(const CKeyPanelBuffer &buffer) __asm__("FUN_085fc250");

class CKeyPanelWorker : public CHBThread {
public:
    CKeyPanelWorker();
    virtual ~CKeyPanelWorker();
    int run() __asm__("FUN_085fc288");

private:
    CHBChannel m_channel;
    int m_timeout;
};

extern const CHBTraceInfo traceCtor __asm__("d_09ce2ab0");
extern const CHBTraceInfo traceRun __asm__("d_09ce2aa4");
extern const char sFile[] __asm__("s_0959b544");
extern const char sTimeout[] __asm__("s_0959b558");
extern const char sOpening[] __asm__("s_0959b568");
extern const char sChannel[] __asm__("s_0959b5c8");
extern const char sReceived[] __asm__("s_0959b5d8");
extern const char sBytes[] __asm__("s_0959b604");

CKeyPanelWorker::CKeyPanelWorker()
{
    CHBTrace trace(&traceCtor);
    m_timeout = getWatchdogTimeout() / 4;
    trace.info(sTimeout, m_timeout);
    trace.info(sOpening);
    m_channel.open(sChannel, OPEN_READ);
    if (!m_channel.isOpen() && m_channel.getFailures() > 2)
        hbAssertFailed(43, sFile);
}

int CKeyPanelWorker::run()
{
    CHBTrace trace(&traceRun);
    int wait = 0;
    CKeyPanelBuffer buffer;
    int received = m_channel.read(&buffer, READ_SIZE, m_timeout);
    if (received > 0) {
        trace.info(sReceived, received);
        if (trace.isEnabled(8) && trace.isEnabled(64))
            trace.debug(sBytes, buffer.get(0), buffer.get(1), buffer.get(2), buffer.get(3), buffer.get(4), buffer.get(5), buffer.get(6), buffer.get(7), buffer.get(8), buffer.get(9), buffer.get(10), buffer.get(11));
        getReceiver(buffer).process();
    } else {
        if (m_channel.getFailures() > 1)
            wait = RETRY_WAIT;
        if (m_channel.getFailures() > 2)
            hbAssertFailed(76, sFile);
    }
    return wait;
}
