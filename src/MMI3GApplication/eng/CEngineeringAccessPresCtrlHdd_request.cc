/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 */
#include "CEngineeringAccessPresCtrlHdd.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d046d0");
extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d046dc");
extern const char sRequestWriteStringKey[] __asm__("s_096d8808");
extern const char sStoreSmartParameterButtonStoreMedium[] __asm__("s_096d8844");
extern const char sThePath[] __asm__("s_096d8874");
extern const char sWt[] __asm__("s_096d8884");
extern const char sTheFileCouldBeOpened[] __asm__("s_096d8888");
extern const char sCanTOpenFile[] __asm__("s_096d88a4");
extern const char sNotInTheSwitch[] __asm__("s_096d88b8");
extern const char sRequestReadBufferKey[] __asm__("s_096d8ca0");
extern const char sNotInTheSwitch2[] __asm__("s_096d8cdc");

extern "C" void *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
CHBString smartReportPath(int medium) __asm__("FUN_089330b0");

void CEngineeringAccessPresCtrlHdd::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0xe0030: {
        trace.info(sStoreSmartParameterButtonStoreMedium, m_medium);
        CHBString path = smartReportPath(m_medium);
        trace.info(sThePath, path.c_str());
        m_file = fopen(path.c_str(), sWt);
        if (m_file) {
            trace.info(sTheFileCouldBeOpened);
            m_smartRequester = SMART_REQUESTER_FILE;
            mHddMgrIntProxyPtr->requestSmartParameters(this);
        } else {
            trace.warning(sCanTOpenFile, path.c_str());
            m_listener->responseWriteString(1, key, ENG_TRANSACTION_FAILED);
        }
        break;
    }
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlHdd::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    CHBList<char> buffer;
    hbBufferResize(&buffer, 0, 0);
    switch (key) {
    case 0xe0000:
        m_smartRequester = SMART_REQUESTER_TEXT;
        mHddMgrIntProxyPtr->requestSmartParameters(this);
        break;
    case 0xe0053:
        m_smartRequester = SMART_REQUESTER_RAW;
        mHddMgrIntProxyPtr->requestSmartParameters(this);
        break;
    case 0xe0054:
        mHddMgrIntProxyPtr->requestIdentification(this);
        break;
    case 0xe0055:
        mHddMgrIntProxyPtr->requestSelfTest(this, 0);
        break;
    default:
        trace.info(sNotInTheSwitch2);
        m_listener->responseReadBuffer(1, key, buffer, ENG_INVALID_KEY);
        break;
    }
}
