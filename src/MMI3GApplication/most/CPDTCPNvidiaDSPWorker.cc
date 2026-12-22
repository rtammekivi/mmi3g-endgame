/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNvidiaChannelC1Ev=0x08739e14 _ZN11CWorkerBaseC2Ev=0x08c781e8 _ZTV21CPDTCPNvidiaDSPWorker=0x095ddb74 _ZN21CPDTCPNvidiaDSPWorkerC1Ev=0x08741704 */

#include "CHBTrace.h"

extern const CHBTraceInfo workerInfo __asm__("d_09cf6b64");
extern const char workerOpening[] __asm__("d_095ddc04");
extern const char workerOpenFailed[] __asm__("d_095ddc28");
extern const char workerOpened[] __asm__("d_095ddc7c");

class CNvidiaChannel {
public:
    CNvidiaChannel();
    int open() __asm__("FUN_08739e9c");

private:
    int m_0[12];
};

class CThread {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void start();
};

CThread *threadFor(const int &priority) __asm__("FUN_087416cc");

class CWorkerBase {
public:
    CWorkerBase();
    virtual ~CWorkerBase();

private:
    int m_4[10];
};

class CPDTCPNvidiaDSPWorker : public CWorkerBase {
public:
    CPDTCPNvidiaDSPWorker();
    virtual ~CPDTCPNvidiaDSPWorker();

private:
    CNvidiaChannel m_44;
};

CPDTCPNvidiaDSPWorker::CPDTCPNvidiaDSPWorker()
{
    CHBTrace trace(&workerInfo);
    trace.info(workerOpening);
    if (!m_44.open()) {
        trace.error(workerOpenFailed);
    } else {
        int priority = 1;
        trace.info(workerOpened);
        threadFor(priority)->start();
    }
}
