/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __udivsi3_i4=0x0804a33c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN22CSWDLProgressEventDataC1Eiaii=0x086ddb28 _ZN22CSWDLProgressEventDataD1Ev=0x086ddb7c _ZN27CHBSWDLJobFinishedEventDataC1EP14CHBSWDLJobBasei=0x08f9dad0 _ZN27CHBSWDLJobFinishedEventDataD1Ev=0x08f9db34 */
#include "CHBSWDLDebugLog.h"
#include "CHBSWDLJobBase.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFinish __asm__("d_09d7785c");
extern const CHBTraceInfo traceSetInitialProgress __asm__("d_09d77868");
extern const CHBTraceInfo traceProgress __asm__("d_09d77874");
extern const char msgTotalProgress[] __asm__("s_09948744");
extern const char msgProgress[] __asm__("s_09948774");
extern const char msgProgressAdjusted[] __asm__("s_099487ac");
extern const char msgProgressPercent[] __asm__("s_0994880c");
extern const char msgFinish[] __asm__("s_09948848");
extern const char msgState[] __asm__("s_0994886c");
extern const char msgThreadRunning[] __asm__("s_09948894");
extern unsigned lastPercent __asm__("d_09a5c8d0");

class CHBEvent {
public:
    virtual ~CHBEvent();
    virtual void vf08();
    virtual void post();
};

class CSWDLProgressEventData {
public:
    CSWDLProgressEventData(int kind, signed char percent, int device, int error);
    ~CSWDLProgressEventData();

private:
    int m_0[2];
};

class CHBSWDLJobFinishedEventData {
public:
    CHBSWDLJobFinishedEventData(CHBSWDLJobBase *job, int module);
    ~CHBSWDLJobFinishedEventData();

private:
    CHBSWDLJobBase *m_job;
    int m_module;
};

CHBEvent *createProgressEvent(const CSWDLProgressEventData &data) __asm__("FUN_086eb8a4");
CHBEvent *createJobFinishedEvent(const CHBSWDLJobFinishedEventData &data) __asm__("FUN_08f9e48c");

void CHBSWDLJobBase::setInitialProgress(unsigned steps)
{
    CHBTrace trace(&traceSetInitialProgress);
    m_totalSteps = steps;
    if (m_dataObject)
        trace.info(msgTotalProgress, m_dataObject->name().c_str(), m_totalSteps);
}

void CHBSWDLJobBase::progress(unsigned steps)
{
    CHBTrace trace(&traceProgress);
    trace.info(msgProgress, steps);
    if (m_steps + steps <= m_totalSteps) {
        m_steps += steps;
    } else {
        trace.info(msgProgressAdjusted, m_steps);
        m_steps = m_totalSteps;
    }
    unsigned percent = m_steps * 100 / m_totalSteps;
    if (m_dataObject)
        trace.info(msgProgressPercent, m_dataObject->name().c_str(), m_steps, m_totalSteps, percent);
    if (percent != lastPercent) {
        createProgressEvent(CSWDLProgressEventData(1, percent, 0, 0))->post();
        lastPercent = percent;
    }
}

void CHBSWDLJobBase::finish(int errorCode)
{
    CHBTrace trace(&traceFinish);
    m_errorCode = errorCode;
    trace.info(msgFinish, errorCode);
    swdlDebugLog(msgFinish, m_errorCode);
    if (m_errorCode == 0) {
        m_state = 0;
        m_steps = m_totalSteps;
    }
    createJobFinishedEvent(CHBSWDLJobFinishedEventData(this, m_module))->post();
    deactivate();
    trace.info(msgState, m_state);
    swdlDebugLog(msgState, m_state);
    if (isThreadRunning()) {
        trace.info(msgThreadRunning);
        swdlDebugLog(msgThreadRunning);
        hbSleep(100);
    }
}
