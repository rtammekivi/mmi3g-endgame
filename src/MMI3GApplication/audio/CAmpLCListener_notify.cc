/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCListener __asm__("d_09cd91a4");
extern const char msgReasonConnected[] __asm__("s_0949812c");
extern const char msgReasonDisconnected[] __asm__("s_09498148");
extern const char msgReasonInstsChange[] __asm__("s_09498168");
extern const char msgReasonResult[] __asm__("s_09498188");
extern const char msgReasonStatus[] __asm__("s_094981a0");
extern const char msgReasonProcessing[] __asm__("s_094981b8");
extern const char msgReasonError[] __asm__("s_094981d4");
extern const char msgReasonStatusTimeout[] __asm__("s_094981ec");
extern const char msgReasonMethodTimeout[] __asm__("s_0949820c");
extern const char msgReasonUnknown[] __asm__("s_0949822c");

enum {
    REASON_STATUS = 1,
    REASON_ERROR = 4,
    REASON_PROCESSING = 6,
    REASON_RESULT = 7,
    REASON_METHOD_TIMEOUT = 8,
    REASON_STATUS_TIMEOUT = 10,
    REASON_CONNECTED = 11,
    REASON_DISCONNECTED = 12,
    REASON_INSTS_CHANGE = 13
};

enum { OP_STATUS, OP_RESULT, OP_ERROR, OP_TIMEOUT };

struct CAmpListenerEvent {
    int m_0[5];
    int m_reason;
};

class CAmpListenerFunction {
public:
    int send(int operation) __asm__("FUN_08c5ae20");
};

struct CAmpPendingValue {
    int m_value;
    bool m_pending;
};

class CAmpLCState {
public:
    void fromAmp(CAmpListenerEvent *event, unsigned opType) __asm__("FUN_0836e220");
    void resetSettings() __asm__("FUN_0836fda0");
    void stopTimer() __asm__("FUN_08381fb0");

    int m_0[7];
    int m_connected;
    int m_32[10];
    int m_step;
    int m_timer;
    int m_80[21];
    CAmpListenerFunction *m_fblockInfo;
    int m_168[25];
    CAmpPendingValue m_pending[3];
    int m_requested;
};

class CAmpLCListener {
public:
    void notify(CAmpListenerEvent *event) __asm__("FUN_0836f208");

private:
    int m_0[4];
    CAmpLCState *m_amp;
};

void CAmpLCListener::notify(CAmpListenerEvent *event)
{
    CHBTrace trace(&traceAmpLCListener);
    switch (event->m_reason) {
    case REASON_CONNECTED:
        trace.info(msgReasonConnected);
        m_amp->m_connected = 1;
        m_amp->resetSettings();
        m_amp->m_fblockInfo->send(1);
        break;
    case REASON_DISCONNECTED:
        trace.info(msgReasonDisconnected);
        m_amp->m_connected = 0;
        m_amp->m_step = 13;
        m_amp->m_pending[0].m_value = 0;
        m_amp->m_pending[0].m_pending = false;
        m_amp->m_pending[1].m_value = 0;
        m_amp->m_pending[1].m_pending = false;
        m_amp->m_pending[2].m_value = 0;
        m_amp->m_pending[2].m_pending = false;
        m_amp->m_requested = 0;
        if (m_amp->m_timer) {
            m_amp->stopTimer();
            m_amp->m_timer = 0;
        }
        break;
    case REASON_INSTS_CHANGE:
        trace.info(msgReasonInstsChange);
        break;
    case REASON_RESULT:
        trace.info(msgReasonResult);
        m_amp->fromAmp(event, OP_RESULT);
        break;
    case REASON_STATUS:
        trace.info(msgReasonStatus);
        m_amp->fromAmp(event, OP_STATUS);
        break;
    case REASON_PROCESSING:
        trace.info(msgReasonProcessing);
        break;
    case REASON_ERROR:
        trace.info(msgReasonError);
        m_amp->fromAmp(event, OP_ERROR);
        break;
    case REASON_STATUS_TIMEOUT:
        trace.info(msgReasonStatusTimeout);
        m_amp->fromAmp(event, OP_TIMEOUT);
        break;
    case REASON_METHOD_TIMEOUT:
        trace.info(msgReasonMethodTimeout);
        m_amp->fromAmp(event, OP_TIMEOUT);
        break;
    default:
        trace.error(msgReasonUnknown, event->m_reason);
        m_amp->fromAmp(event, OP_ERROR);
        break;
    }
}
