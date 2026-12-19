/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CDDPowerStatusC1ERKS_=0x0915fd18 _ZN14CDDPowerStatusD1Ev=0x0915fd2c */
#include "CHBTrace.h"

class CDataDisplayPresCtrl;
void ddRawArm(CDataDisplayPresCtrl *ctrl) __asm__("ddRawArm");

class CDDTimer {
public:
    void start(int ms, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
};

class CDDAttribute {
public:
    int requestUpdate() __asm__("FUN_08c5d65c");
    void addListener(void *listener) __asm__("FUN_08c6dc20");
    int set(int value) __asm__("FUN_08c5ae20");
};

class CDDFrameAttribute {
public:
    char *setFrame(int frame) __asm__("FUN_088bc348");
};

class CDDModel {
public:
    CDDAttribute *attr3e70() __asm__("FUN_09203e70");
    CDDAttribute *attr3e82() __asm__("FUN_09203e82");
    CDDAttribute *attr3e96() __asm__("FUN_09203e96");
    CDDAttribute *attr3eaa() __asm__("FUN_09203eaa");
    CDDAttribute *activeFrame() __asm__("FUN_09203ebe");
    CDDAttribute *attr3ed2() __asm__("FUN_09203ed2");
    CDDAttribute *attr3ee6() __asm__("FUN_09203ee6");
    CDDAttribute *attr3efa() __asm__("FUN_09203efa");
    CDDAttribute *attr3f0e() __asm__("FUN_09203f0e");
    CDDAttribute *attr3f22() __asm__("FUN_09203f22");
    CDDAttribute *attr3f36() __asm__("FUN_09203f36");
    CDDAttribute *attr3f4a() __asm__("FUN_09203f4a");
    CDDAttribute *attr3f5e() __asm__("FUN_09203f5e");
    CDDAttribute *txBufferFreeElements() __asm__("FUN_09203f72");
};

struct CDDPowerSource {
    char m_pad[0xbc];
    char m_status[8];
};

class CDDPowerStatus {
public:
    CDDPowerStatus(const CDDPowerStatus &other);
    ~CDDPowerStatus();

    int m_0;
    int m_klemme15;
    int m_8;
    int m_12;
};

struct CDDInt {
    int m_value;
};

struct CDDState {
    const int &powerState() const { return m_powerState; }

    char m_pad[100];
    int m_powerState;
};

class CDataDisplayPresCtrl {
public:
    void dumpStatus() __asm__("FUN_088bc7c8");
    int isAllNotified() __asm__("FUN_088bc784");
    int titleCell() __asm__("FUN_088bc95c");
    void administrateTxBuffer() __asm__("FUN_088bca14");
    void activateFrame(const int &frame) __asm__("FUN_088bcc84");
    void onConnected() __asm__("FUN_088bcdfc");
    void startTimer(int id, int ms) __asm__("FUN_088bd5ac");
    void processGetTxBufferFreeElements() __asm__("FUN_088bd628");
    bool canSendToFBlock(bool fromQueue) __asm__("FUN_088bd6b4");
    void stopTimer(int id) __asm__("FUN_088bd7cc");
    void stopAllTimers() __asm__("FUN_088bd834");
    int queued() const { return m_queued; }
    const int &combiPowerState() const { return m_combiPowerState; }

    char m_pad0[0x80];
    int m_combiPowerState;
    char m_pad84[0xa4 - 0x84];
    char m_titleCell;
    char m_pada5[0x158 - 0xa5];
    char m_listener[0x198 - 0x158];
    CDDModel *m_model;
    CDDState *m_state;
    CDDPowerSource *m_power;
    char m_pad1a4[4];
    int m_activeFrame;
    int m_isStateLineChanged;
    int m_isListItemChanged;
    char m_pad1b4[0x21c - 0x1b4];
    int m_mainState;
    int m_initState;
    unsigned char m_requestedFrames;
    char m_pad225[3];
    int m_queued;
    char m_pad22c[0x2ac - 0x22c];
    CDDTimer *m_timers[4];
    char m_pad2bc[4];
    int m_notified[4];
    char m_pad2d0[4];
    int m_feedbackArrived;
    unsigned char m_hideAllFramesStep;
    unsigned char m_numOfErrors;
    unsigned char m_numFreeElems;
    unsigned char m_numPendingElems;
    int m_isRequestForElementsSend;
};

const char *ddInitStateName(CDataDisplayPresCtrl *self, const int *state) __asm__("FUN_088bc6bc");
const char *ddFrameEnumName(CDataDisplayPresCtrl *self, const int *frame) __asm__("FUN_088bcc08");
int ddFrameToDDP(const int &frame) __asm__("FUN_088bcc54");

extern int g_ddBlockedElements __asm__("d_09a50290");

extern const CHBTraceInfo traceDumpStatus __asm__("d_09d01130");
extern const CHBTraceInfo traceTitleCell __asm__("d_09d00e6c");
extern const CHBTraceInfo traceAdministrateTxBuffer __asm__("d_09d00f68");
extern const CHBTraceInfo traceActivateFrame __asm__("d_09d00e60");
extern const CHBTraceInfo traceConnected __asm__("d_09d00ecc");
extern const CHBTraceInfo traceStartTimer __asm__("d_09d00e3c");
extern const CHBTraceInfo traceGetTxBufferFreeElements __asm__("d_09d00e90");
extern const CHBTraceInfo traceCanSendToFBlock __asm__("d_09d00e0c");
extern const CHBTraceInfo traceStopTimer __asm__("d_09d00e30");
extern const CHBTraceInfo traceStopAllTimers __asm__("d_09d00e48");

extern const char strDumpLine[] __asm__("s_096990b4");
extern const char strDumpTitle[] __asm__("s_096990dc");
extern const char strDumpKlemme15[] __asm__("s_096990fc");
extern const char strDumpPowerState[] __asm__("s_09699124");
extern const char strOn[] __asm__("d_0969914c");
extern const char strOff[] __asm__("d_09699150");
extern const char strDumpCombiPowerState[] __asm__("s_09699154");
extern const char strDumpInitState[] __asm__("s_0969917c");
extern const char strDumpMainState[] __asm__("s_096991a4");
extern const char strDumpRequestedFrames[] __asm__("s_096991cc");
extern const char strDumpAllNotified[] __asm__("s_096991f4");
extern const char strDumpFeedbackArrived[] __asm__("s_0969921c");
extern const char strDumpHideAllFramesStep[] __asm__("s_09699244");
extern const char strDumpNumOfErrors[] __asm__("s_0969926c");
extern const char strDumpNumFreeElems[] __asm__("s_09699294");
extern const char strDumpRequestSent[] __asm__("s_096992bc");
extern const char strDumpActiveFrame[] __asm__("s_096992e4");
extern const char strDumpStateLineChanged[] __asm__("s_0969930c");
extern const char strDumpListItemChanged[] __asm__("s_09699334");
extern const char strTitleCellSmall[] __asm__("s_0969935c");
extern const char strTitleCellWide[] __asm__("s_0969937c");
extern const char strTitleCellNone[] __asm__("s_0969939c");
extern const char strAdministrateTxBuffer[] __asm__("s_096993b4");
extern const char strAdministrateTxBufferError[] __asm__("s_096993d8");
extern const char strActivateFrameNow[] __asm__("s_0969943c");
extern const char strActivateFrameActive[] __asm__("s_09699458");
extern const char strStateConnected[] __asm__("s_096994a8");
extern const char strStartTimerFailed[] __asm__("s_096996f8");
extern const char strGetTxBufferSent[] __asm__("s_09699724");
extern const char strGetTxBufferOngoing[] __asm__("s_09699758");
extern const char strCanSendBlocked[] __asm__("s_09699788");
extern const char strFromQueue[] __asm__("s_096997ac");
extern const char strEmpty[] __asm__("d_096997b8");
extern const char strCanSendFree[] __asm__("s_096997bc");
extern const char strQueue[] __asm__("s_096997e4");
extern const char strSpace[] __asm__("d_096997ec");
extern const char strCanSendExceeded[] __asm__("s_096997f0");
extern const char strCanSendFailed[] __asm__("s_09699818");
extern const char strStopTimerFailed[] __asm__("s_0969983c");
extern const char strStopAllTimers[] __asm__("s_0969985c");

int CDataDisplayPresCtrl::isAllNotified()
{
    for (unsigned char i = 0; i < 4; i++) {
        if (m_notified[i] == 0)
            return 0;
    }
    return 1;
}

void CDataDisplayPresCtrl::dumpStatus()
{
    CHBTrace trace(&traceDumpStatus);
    CDDPowerStatus power(*(CDDPowerStatus *)m_power->m_status);
    int powerState = m_state->powerState();
    trace.warning(strDumpLine);
    trace.warning(strDumpTitle);
    trace.warning(strDumpLine);
    trace.warning(strDumpKlemme15, power.m_klemme15);
    trace.warning(strDumpPowerState, powerState);
    trace.warning(strDumpCombiPowerState, combiPowerState() == 2 ? strOn : strOff);
    trace.warning(strDumpInitState, ddInitStateName(this, &m_initState));
    trace.warning(strDumpMainState, m_mainState);
    trace.warning(strDumpRequestedFrames, m_requestedFrames);
    trace.warning(strDumpAllNotified, isAllNotified());
    trace.warning(strDumpFeedbackArrived, m_feedbackArrived);
    trace.warning(strDumpHideAllFramesStep, m_hideAllFramesStep);
    trace.warning(strDumpNumOfErrors, m_numOfErrors);
    trace.warning(strDumpNumFreeElems, m_numFreeElems);
    trace.warning(strDumpRequestSent, m_isRequestForElementsSend);
    trace.warning(strDumpActiveFrame, m_activeFrame);
    trace.warning(strDumpStateLineChanged, m_isStateLineChanged);
    trace.warning(strDumpListItemChanged, m_isListItemChanged);
}

int CDataDisplayPresCtrl::titleCell()
{
    CHBTrace trace(&traceTitleCell);
    if (m_titleCell == 2) {
        trace.info(strTitleCellSmall);
        return 14;
    } else if (m_titleCell == 1) {
        trace.info(strTitleCellWide);
        return 5;
    } else {
        trace.warning(strTitleCellNone);
        return 0xff;
    }
}

void CDataDisplayPresCtrl::administrateTxBuffer()
{
    CHBTrace trace(&traceAdministrateTxBuffer);
    if (m_numFreeElems != 0) {
        m_numFreeElems--;
        if (m_isRequestForElementsSend != 0)
            m_numPendingElems++;
        trace.info(strAdministrateTxBuffer, m_numFreeElems, m_numPendingElems);
    } else {
        trace.error(strAdministrateTxBufferError, m_numFreeElems, m_numPendingElems);
    }
}

void CDataDisplayPresCtrl::activateFrame(const int &frame)
{
    CHBTrace trace(&traceActivateFrame);
    if (frame != m_activeFrame) {
        if (trace.isEnabled(64))
            trace.debug(strActivateFrameNow, ddFrameEnumName(this, &frame));
        m_activeFrame = frame;
        int ddpFrame = ddFrameToDDP(frame);
        administrateTxBuffer();
        ((CDDFrameAttribute *)m_model->activeFrame())->setFrame(ddpFrame);
        m_model->activeFrame()->set(0);
    } else {
        if (trace.isEnabled(64))
            trace.debug(strActivateFrameActive, ddFrameEnumName(this, &frame));
    }
}

void CDataDisplayPresCtrl::onConnected()
{
    CHBTrace trace(&traceConnected);
    m_mainState = 1;
    trace.warning(strStateConnected);
    for (unsigned char i = 0; i < 4; i++)
        m_notified[i] = 0;
    m_model->attr3e70()->requestUpdate();
    m_model->attr3e82()->requestUpdate();
    m_model->attr3e96()->requestUpdate();
    m_model->attr3eaa()->requestUpdate();
    m_model->attr3e70()->addListener(m_listener);
    m_model->attr3e82()->addListener(m_listener);
    m_model->attr3e96()->addListener(m_listener);
    m_model->attr3eaa()->addListener(m_listener);
    m_model->activeFrame()->addListener(m_listener);
    m_model->attr3ed2()->addListener(m_listener);
    m_model->attr3ee6()->addListener(m_listener);
    m_model->attr3efa()->addListener(m_listener);
    m_model->attr3f0e()->addListener(m_listener);
    m_model->attr3f22()->addListener(m_listener);
    m_model->attr3f36()->addListener(m_listener);
    m_model->attr3f4a()->addListener(m_listener);
    m_model->attr3f5e()->addListener(m_listener);
    m_model->txBufferFreeElements()->addListener(m_listener);
    ddRawArm(this);
}

void CDataDisplayPresCtrl::startTimer(int id, int ms)
{
    CHBTrace trace(&traceStartTimer);
    CDDTimer *timer = m_timers[id];
    if (((timer != 0) & (ms != 0)) != 0)
        timer->start(ms, -1);
    else
        trace.error(strStartTimerFailed, id, ms);
}

void CDataDisplayPresCtrl::processGetTxBufferFreeElements()
{
    CHBTrace trace(&traceGetTxBufferFreeElements);
    if (m_isRequestForElementsSend == 0) {
        m_isRequestForElementsSend = 1;
        trace.info(strGetTxBufferSent);
        m_model->txBufferFreeElements()->set(1);
        startTimer(3, 2000);
    } else {
        trace.info(strGetTxBufferOngoing);
    }
}

bool CDataDisplayPresCtrl::canSendToFBlock(bool fromQueue)
{
    CHBTrace trace(&traceCanSendToFBlock);
    if (g_ddBlockedElements > 0) {
        trace.warning(strCanSendBlocked, g_ddBlockedElements);
        g_ddBlockedElements--;
        return false;
    }
    if (trace.isEnabled(64))
        trace.debug(strCanSendFree, m_numFreeElems, queued(), fromQueue ? strFromQueue : strEmpty);
    if (m_numFreeElems <= 1)
        trace.warning(strCanSendExceeded, fromQueue ? strQueue : strSpace);
    if (m_numFreeElems <= 8)
        processGetTxBufferFreeElements();
    bool ok = false;
    if (m_numFreeElems > 1 && (m_queued == 0 || fromQueue))
        ok = true;
    else
        trace.warning(strCanSendFailed);
    return ok;
}

void CDataDisplayPresCtrl::stopTimer(int id)
{
    CHBTrace trace(&traceStopTimer);
    CDDTimer *timer = m_timers[id];
    if (timer != 0)
        timer->stop();
    else
        trace.error(strStopTimerFailed, id);
}

void CDataDisplayPresCtrl::stopAllTimers()
{
    CHBTrace trace(&traceStopAllTimers);
    trace.info(strStopAllTimers);
    for (unsigned char i = 0; i < 4; i++) {
        if (m_timers[i] != 0)
            stopTimer(i);
    }
}
