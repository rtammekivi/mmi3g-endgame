/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTVHI01Adapter.h"

extern const CHBTraceInfo traceRequest __asm__("d_09d78104");
extern const CHBTraceInfo traceToDev __asm__("d_09d780f8");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d780e0");
extern const char msgTuneToRequest[] __asm__("s_09950200");
extern const char msgTuneToBadPid[] __asm__("s_09950230");
extern const char msgTuneToBadType[] __asm__("s_09950264");
extern const char msgTuneUpDown[] __asm__("s_099502bc");
extern const char msgStopTuneUpDown[] __asm__("s_099502f4");
extern const char msgStartTuneUp[] __asm__("s_0995031c");
extern const char msgStartTuneUpBadMode[] __asm__("s_09950350");
extern const char msgStartTuneDown[] __asm__("s_09950390");
extern const char msgStartTuneDownBadMode[] __asm__("s_099503c8");
extern const char msgTuneTo[] __asm__("s_09950408");
extern const char msgTuneToResult[] __asm__("s_09950434");
extern const char msgTuneToProcessing[] __asm__("s_0995046c");
extern const char msgTuneToError[] __asm__("s_099504a4");
extern const char msgTuneToUnhandled[] __asm__("s_099504e4");
extern const char msgTuneUp[] __asm__("s_09950524");
extern const char msgTuneUpResult[] __asm__("s_09950548");
extern const char msgTuneUpProcessing[] __asm__("s_09950580");
extern const char msgTuneUpError[] __asm__("s_099505b8");
extern const char msgTuneUpUnhandled[] __asm__("s_099505f8");
extern const char msgTuneDown[] __asm__("s_09950630");
extern const char msgTuneDownResult[] __asm__("s_09950658");
extern const char msgTuneDownProcessing[] __asm__("s_09950690");
extern const char msgTuneDownError[] __asm__("s_099506c8");
extern const char msgTuneDownUnhandled[] __asm__("s_0995070c");

class CTVTuneToMethod : public CTVMethod {
public:
    int setProgramId(unsigned id) __asm__("FUN_08fab048");
    int setStationType(int type) __asm__("FUN_08fab0a0");
    int startResult() __asm__("FUN_09021a18");

    CTVFlagParameter m_success;
};

class CTVTuneUpMethod : public CTVMethod {
public:
    int setMode(int mode) __asm__("FUN_08fab0f8");
    int startResult() __asm__("FUN_0902071c");

    CTVFlagParameter m_success;
};

class CTVTuneDownMethod : public CTVMethod {
public:
    int setMode(int mode) __asm__("FUN_08fab150");
    int startResult() __asm__("FUN_09020a28");

    CTVFlagParameter m_success;
};

class CTuneAdapter : public CTVHI01Adapter {
public:
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual int startTuneUp(const int &mode) __asm__("FUN_08fab470");
    virtual int startTuneDown(const int &mode) __asm__("FUN_08fab518");

    void requestTuneTo(const unsigned &programId, const int &type) __asm__("FUN_08fab274");
    void requestTuneUpDown(const int &up, const int &mode) __asm__("FUN_08fab39c");
    void requestStopTuneUpDown(const int &up) __asm__("FUN_08fab40c");
    void processEventTuneTo(CTVFuncEvent *event) __asm__("FUN_08fab5c0");
    void processEventTuneUp(CTVFuncEvent *event) __asm__("FUN_08fab6e8");
    void processEventTuneDown(CTVFuncEvent *event) __asm__("FUN_08fab810");

private:
    CTVTuneToMethod *m_tuneTo;
    CTVTuneUpMethod *m_tuneUp;
    CTVTuneDownMethod *m_tuneDown;
    unsigned m_programId;
    unsigned char m_type;
};

void CTuneAdapter::requestTuneTo(const unsigned &programId, const int &type)
{
    CHBTrace trace(&traceRequest);
    trace.info(msgTuneToRequest, programId, type);
    m_programId = programId;
    m_type = NTVHI01Conversion::convertTVTypeToSType(type);
    if (!m_tuneTo->setProgramId(programId)) {
        trace.error(msgTuneToBadPid, programId);
    } else if (!m_tuneTo->setStationType(NTVHI01Conversion::convertTVTypeToSType(type))) {
        trace.error(msgTuneToBadType, NTVHI01Conversion::convertTVTypeToSType(type));
    } else {
        m_tuneTo->startResult();
        m_tuneTo->send(2);
    }
}

void CTuneAdapter::requestTuneUpDown(const int &up, const int &mode)
{
    CHBTrace trace(&traceRequest);
    trace.info(msgTuneUpDown, up, mode);
    if (up)
        startTuneUp(mode);
    else
        startTuneDown(mode);
}

void CTuneAdapter::requestStopTuneUpDown(const int &up)
{
    CHBTrace trace(&traceRequest);
    trace.info(msgStopTuneUpDown);
    if (up)
        m_tuneUp->send(1);
    else
        m_tuneDown->send(1);
}

int CTuneAdapter::startTuneUp(const int &mode)
{
    CHBTrace trace(&traceToDev);
    trace.info(msgStartTuneUp, mode, NTVHI01Conversion::convertSGModeToMOMode(mode));
    int set = m_tuneUp->setMode(NTVHI01Conversion::convertSGModeToMOMode(mode));
    if (!set) {
        trace.error(msgStartTuneUpBadMode, NTVHI01Conversion::convertSGModeToMOMode(mode));
    } else {
        m_tuneUp->startResult();
        m_tuneUp->send(2);
    }
    return set;
}

int CTuneAdapter::startTuneDown(const int &mode)
{
    CHBTrace trace(&traceToDev);
    trace.info(msgStartTuneDown, mode, NTVHI01Conversion::convertSGModeToMOMode(mode));
    int set = m_tuneDown->setMode(NTVHI01Conversion::convertSGModeToMOMode(mode));
    if (!set) {
        trace.error(msgStartTuneDownBadMode, NTVHI01Conversion::convertSGModeToMOMode(mode));
    } else {
        m_tuneDown->startResult();
        m_tuneDown->send(2);
    }
    return set;
}

void CTuneAdapter::processEventTuneTo(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgTuneTo);
    switch (event->m_reason) {
    case CTVFuncEvent::Result:
        trace.info(msgTuneToResult, m_tuneTo->m_success.value());
        if (m_tuneTo->m_success.value())
            m_stub->responseTuneTo(1);
        else
            m_stub->responseTuneTo(0);
        break;
    case CTVFuncEvent::Processing:
        trace.info(msgTuneToProcessing);
        break;
    case CTVFuncEvent::Error:
        trace.error(msgTuneToError, m_tuneTo->errorCode());
        m_stub->responseTuneTo(0);
        if (m_tuneTo->errorCode() == 67)
            m_stub->rejectTuneTo(1);
        break;
    default:
        trace.error(msgTuneToUnhandled, event->m_reason);
        break;
    }
}

void CTuneAdapter::processEventTuneUp(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgTuneUp);
    switch (event->m_reason) {
    case CTVFuncEvent::Result:
        trace.info(msgTuneUpResult, m_tuneUp->m_success.value());
        if (m_tuneUp->m_success.value())
            m_stub->responseTuneUpDown(1);
        else
            m_stub->responseTuneUpDown(0);
        break;
    case CTVFuncEvent::Processing:
        trace.info(msgTuneUpProcessing);
        break;
    case CTVFuncEvent::Error:
        trace.error(msgTuneUpError, m_tuneUp->errorCode());
        m_stub->responseTuneUpDown(0);
        if (m_tuneUp->errorCode() == 67)
            m_stub->rejectTuneUpDown(1);
        break;
    default:
        trace.error(msgTuneUpUnhandled, event->m_reason);
        break;
    }
}

void CTuneAdapter::processEventTuneDown(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgTuneDown);
    switch (event->m_reason) {
    case CTVFuncEvent::Result:
        trace.info(msgTuneDownResult, m_tuneDown->m_success.value());
        if (m_tuneDown->m_success.value())
            m_stub->responseTuneUpDown(1);
        else
            m_stub->responseTuneUpDown(0);
        break;
    case CTVFuncEvent::Processing:
        trace.info(msgTuneDownProcessing);
        break;
    case CTVFuncEvent::Error:
        trace.error(msgTuneDownError, m_tuneDown->errorCode());
        m_stub->responseTuneUpDown(0);
        if (m_tuneDown->errorCode() == 67)
            m_stub->rejectTuneUpDown(1);
        break;
    default:
        trace.error(msgTuneDownUnhandled, event->m_reason);
        break;
    }
}
