/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZGVZN29CEngineeringAccessPresCtrlTim17requestReadStringERKxE5value=0x09d04a20 _ZZN29CEngineeringAccessPresCtrlTim17requestReadStringERKxE5value=0x09d04a38 __tcf_0=0x0893da34 atexit=0x0804bfac */
#include "CEngineeringAccessPresCtrlTim.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04a08");
extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d049f0");
extern const CHBTraceInfo traceRequestReadString __asm__("d_09d049e4");
extern const char sRequestReadIntKey[] __asm__("s_096dd7d4");
extern const char sRequestReadInt[] __asm__("s_096dd7f0");
extern const char sRequestWriteStringKey[] __asm__("s_096dd828");
extern const char sRequestWriteString[] __asm__("s_096dd848");
extern const char sRequestReadStringKey[] __asm__("s_096dd884");
extern const char sUndefined[] __asm__("s_096dd8a4");
extern const char sStop[] __asm__("s_096dd8b0");
extern const char sPlay[] __asm__("s_096dd8b8");
extern const char sPause[] __asm__("s_096dd8c0");
extern const char sFastForward[] __asm__("s_096dd8c8");
extern const char sFastBackward[] __asm__("s_096dd8d8");
extern const char sRecord[] __asm__("s_096dd8e8");
extern const char sRequestReadString[] __asm__("s_096dd8f0");

extern const char *sTimClassName __asm__("d_09a503d4");
extern const char *sTimInvalidKey __asm__("d_09a503c0");
extern const char *sOn __asm__("d_09a503cc");
extern const char *sOff __asm__("d_09a503d0");
extern const char *sYes __asm__("d_09a503c8");
extern const char *sNo __asm__("d_09a503c4");

void CEngineeringAccessPresCtrlTim::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, sTimClassName, key);
    int value = 0;
    m_status = ENG_OK;
    if (mSPHTIMTunerProxyPtr) {
        switch (key) {
        case 0x70006:
            value = mSPHTIMTunerProxyPtr->getPlay(m_60).position;
            break;
        case 0x70007:
            value = mSPHTIMTunerProxyPtr->getSignal(m_60).level;
            break;
        case 0x70008:
            value = mSPHTIMTunerProxyPtr->getSignal(m_60).quality;
            break;
        case 0x70013:
            value = mSPHTIMTunerProxyPtr->getMemory(m_60).used;
            break;
        default:
            trace.warning(sRequestReadInt, sTimClassName, sTimInvalidKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadInt(1, key, value, m_status);
}

void CEngineeringAccessPresCtrlTim::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, sTimClassName, key);
    m_status = ENG_OK;
    if (mSPHTIMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x7000b:
            mSPHTIMTunerEngineeringProxyPtr->requestCommand(1, 0, 0);
            break;
        case 0x7000c:
            mSPHTIMTunerEngineeringProxyPtr->requestCommand(2, 0, 0);
            break;
        case 0x7000d:
            mSPHTIMTunerEngineeringProxyPtr->requestCommand(3, 0, 0);
            break;
        case 0x7000e:
            mSPHTIMTunerEngineeringProxyPtr->requestSetMode(1);
            break;
        case 0x7000f:
            mSPHTIMTunerEngineeringProxyPtr->requestSetMode(0);
            break;
        case 0x70011:
            mSPHTIMTunerEngineeringProxyPtr->requestCommand(4, 0, 0);
            break;
        case 0x70012:
            mSPHTIMTunerEngineeringProxyPtr->requestCommand(5, 0, 0);
            break;
        default:
            trace.warning(sRequestWriteString, sTimClassName, sTimInvalidKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    if (m_status != ENG_OK)
        m_listener->responseWriteString(1, key, m_status);
}

void CEngineeringAccessPresCtrlTim::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, sTimClassName, key);
    static CHBString value;
    value = sUndefined;
    m_status = ENG_OK;
    if (mSPHTIMTunerProxyPtr && mSPHTIMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x70005:
            switch (mSPHTIMTunerProxyPtr->getPlay(m_60).state) {
            case 1:
                value = sStop;
                break;
            case 2:
                value = sPlay;
                break;
            case 3:
                value = sPause;
                break;
            case 4:
                value = sFastForward;
                break;
            case 5:
                value = sFastBackward;
                break;
            case 6:
                value = sRecord;
                break;
            }
            break;
        case 0x70010:
            value = mSPHTIMTunerEngineeringProxyPtr->getActive(m_60) == 0 ? sOff : sOn;
            break;
        case 0x70014:
            value = mSPHTIMTunerProxyPtr->getMemory(m_60).full == 1 ? sYes : sNo;
            break;
        default:
            trace.warning(sRequestReadString, sTimClassName, sTimInvalidKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadString(1, key, value, m_status);
}
