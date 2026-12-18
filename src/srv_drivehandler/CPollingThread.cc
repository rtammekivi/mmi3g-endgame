/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN13ConnectionMsgC1Ei=0x08064cbc _ZN13ConnectionMsgD1Ev=0x080653c8 _ZN15CHBWorkerThreadD2Ev=0x08073008 _ZTV14CPollingThread=0x0807a024 _ZN14CPollingThreadD1Ev=0x080653d8 _ZN14CPollingThreadD0Ev=0x08065438 _ZdlPv=0x08054dcc */
#include "CHBTrace.h"

extern "C" int fprintf(void *stream, const char *fmt, ...);
extern char hbStderr[] __asm__("d_0807ffb0");
void hbShutdown() __asm__("FUN_08046874");

extern const CHBTraceInfo tracePollingExecute __asm__("d_08080acc");
extern const CHBTraceInfo tracePollingDtor __asm__("d_08080ad8");

class CPMldrWrapper {
public:
    bool shutdown() __asm__("FUN_08063fd8");
    int openDll() __asm__("FUN_08064908");
    int state() __asm__("FUN_080641a8");
    bool pollDrive() __asm__("FUN_080646ac");
};

struct ConnectionMsg {
    ConnectionMsg(int status);
    ~ConnectionMsg();
    void post() __asm__("FUN_080663d0");
    int m_status;
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    void stop() __asm__("FUN_08073190");

private:
    char m_4[40];
};

class CPollingThread : public CHBWorkerThread {
public:
    virtual ~CPollingThread();
    int execute() __asm__("FUN_080663f0");
    void reopen() __asm__("FUN_080654a0");

    int m_state;
    int m_frequency;
    CPMldrWrapper *m_wrapper;
    unsigned m_count;
    unsigned m_retries;
    unsigned m_reopenRetries;
};

int CPollingThread::execute()
{
    bool failed = true;
    CHBTrace trace(&tracePollingExecute);
    int frequency = m_frequency;
    trace.info("Polling frequency: %d ", frequency);
    int oldState = m_state;
    if (m_wrapper->state()) {
        if (m_wrapper->pollDrive()) {
            trace.info("Communication OK!");
            failed = false;
        } else {
            trace.info("Communication Problem!");
        }
    } else {
        trace.info("Communication interrupted!");
    }
    switch (m_state) {
    case 0:
        if (!failed) {
            m_state = 1;
        } else {
            m_state = 3;
            m_count = 0;
        }
        break;
    case 1:
        if (failed) {
            m_state = 2;
            m_count = 0;
        }
        break;
    case 2:
        if (!failed) {
            m_count = 0;
            m_state = 1;
        } else if (++m_count >= m_retries) {
            m_state = 4;
            m_count = 0;
        } else {
            trace.info("Countdown %d", m_retries - m_count);
        }
        break;
    case 3:
        if (!failed) {
            m_count = 0;
            m_state = 1;
        } else if (++m_count >= m_reopenRetries) {
            m_state = 4;
            m_count = 0;
        } else {
            trace.info("Countdown %d", m_reopenRetries - m_count);
            trace.info("Closing the DLL...");
            m_wrapper->shutdown();
            trace.info("Trying to re-open the DLL...");
            reopen();
        }
        break;
    case 4:
        if (!failed) {
            m_count = 0;
            m_state = 1;
        } else if (++m_count >= m_reopenRetries) {
            trace.info("Closing the DLL...");
            m_wrapper->shutdown();
            trace.info("Trying to re-open the DLL...");
            reopen();
            m_count = 0;
        } else {
            trace.info("Countdown %d", m_reopenRetries - m_count);
        }
        break;
    default:
        trace.error("Unknown connection state!");
        m_state = 0;
        m_count = 0;
        break;
    }
    if (oldState != m_state) {
        trace.info("Sending connection status %d to the upper layers", m_state);
        ConnectionMsg msg(m_state);
        msg.post();
    }
    return frequency;
}

CPollingThread::~CPollingThread()
{
    CHBTrace trace(&tracePollingDtor);
    trace.info("Destructor of PollingThread called");
    m_wrapper->shutdown();
}

void CPollingThread::reopen()
{
    CHBTrace trace(&tracePollingExecute);
    switch (m_wrapper->openDll()) {
    case 0:
        trace.info("DLL opened successfully!");
        break;
    case 3: {
        const char *msg = "Wrong DLL version!";
        trace.error(msg);
        fprintf(hbStderr, msg);
        stop();
        trace.info("Shutting down the application...");
        hbShutdown();
        break;
    }
    default:
        trace.warning("DLL could not be opened!");
        break;
    }
}
