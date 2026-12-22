/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x08935de0 _ZThn100_N29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEvent=0x089379e0 _ZZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE6buffer=0x09d0477c _ZGVZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE6buffer=0x09d04770 _ZZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE5array=0x09d0478c _ZGVZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE5array=0x09d04768 _ZZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE6string=0x09d0489c _ZGVZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE6string=0x09d04760 _ZZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE9charArray=0x09d0479c _ZZN29CEngineeringAccessPresCtrlSds12processEventERK32CSPHPersistenceNotificationEventE5state=0x09d04778 __tcf_1=0x08935dfc __tcf_2=0x08935d04 _ZN7CHBListIlEC1Ev=0x08099b5c _ZN7CHBListIlED1Ev=0x080728e0 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceProcessPersistenceEvent __asm__("d_09d04718");
extern const char sNameSpaceKeyEngKey[] __asm__("s_096da3cc");
extern const char sId[] __asm__("s_096da3f4");
extern const char sReadBuffer[] __asm__("s_096da3fc");
extern const char sSis[] __asm__("s_096da408");
extern const char sLanguageList[] __asm__("s_096da128");
extern const char sRest[] __asm__("s_096da40c");
extern const char sByte[] __asm__("s_096da414");
extern const char sCharArrayString[] __asm__("s_096da420");
extern const char sProcessEventWrongKeyReadBufferNotInterested[] __asm__("s_096da43c");
extern const char sReadArray[] __asm__("s_096da494");
extern const char sLastRule[] __asm__("s_096da0c8");
extern const char sVoiceEnrollments[] __asm__("s_096da0d4");
extern const char sClippingCounter[] __asm__("s_096da0e8");
extern const char sMicMinLevel[] __asm__("s_096da0fc");
extern const char sMicMaxLevel[] __asm__("s_096da10c");
extern const char sG2pError[] __asm__("s_096da11c");
extern const char sProcessEventWrongKeyReadArrayNotInterested[] __asm__("s_096da4a0");
extern const char sProcessEventWrongIdNotInterested[] __asm__("s_096da4f8");

class CSPHPersistenceNotificationEvent : public CEngineeringNotificationEvent {
};

EngKey sysKeyToEngKey(CEngineeringAccessPresCtrlSds *self, EngKey sysKey) __asm__("FUN_08935bc8");

static inline int isStringKey(EngKey key)
{
    return key == 0x2042c || key == 0x20433 || key == 0x20435 || key == 0x20437 || key == 0x20438;
}

void CEngineeringAccessPresCtrlSds::processEvent(const CSPHPersistenceNotificationEvent &event)
{
    CHBTrace trace(&traceProcessPersistenceEvent);
    static int state;
    int nameSpace = mSPHPersistenceProxyPtr->getNameSpace(state);
    EngKey key = mSPHPersistenceProxyPtr->getKey(state);
    EngKey engKey = sysKeyToEngKey(this, key);
    trace.info(sNameSpaceKeyEngKey, nameSpace, key, engKey);
    static CHBList<char> buffer;
    static CHBList<long> array;
    hbBufferResize(&buffer, 0, 0);
    array.resize(0, 0);
    static char charArray[256];
    static CHBString string;
    if (trace.isEnabled(64))
        trace.debug(sId, event.m_id);
    switch (event.m_id) {
    case 0x80000003:
        trace.info(sReadBuffer);
        if (nameSpace == 0) {
            trace.info(sSis);
            buffer = mSPHPersistenceProxyPtr->getData(state);
            if (key == 0x20439) {
                trace.info(sLanguageList);
            } else if (isStringKey(key)) {
                trace.info(sRest);
                unsigned char i;
                for (i = 0; i < buffer.count(); ++i) {
                    charArray[i] = buffer[i];
                    trace.info(sByte, i, charArray[i]);
                }
                charArray[i] = 0;
                string = charArray;
                if (trace.isEnabled(64))
                    trace.debug(sCharArrayString, charArray, string.c_str());
                m_listener->responseReadString(1, engKey, string, 0);
            } else {
                trace.warning(sProcessEventWrongKeyReadBufferNotInterested);
            }
        }
        break;
    case 0x80000007:
        trace.info(sReadArray);
        if (nameSpace == 0) {
            trace.info(sSis);
            array = mSPHPersistenceProxyPtr->getArray(state);
            switch (key) {
            case 0x2042d:
                trace.info(sLastRule);
                break;
            case 0x2042e:
                trace.info(sVoiceEnrollments);
                break;
            case 0x2042f:
                trace.info(sClippingCounter);
                break;
            case 0x20430:
                trace.info(sMicMinLevel);
                break;
            case 0x20431:
                trace.info(sMicMaxLevel);
                break;
            case 0x20434:
                trace.info(sG2pError);
                break;
            default:
                trace.warning(sProcessEventWrongKeyReadArrayNotInterested);
                break;
            }
        }
        break;
    default:
        trace.warning(sProcessEventWrongIdNotInterested);
        break;
    }
}
