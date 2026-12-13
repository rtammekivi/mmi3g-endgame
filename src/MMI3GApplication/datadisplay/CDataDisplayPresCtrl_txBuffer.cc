/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDErrorInfoD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessToSendElements __asm__("d_09d00f80");
extern const CHBTraceInfo traceProcessStatusTxBuffer __asm__("d_09d00ed8");
extern const char s_0969c684[] __asm__("s_0969c684");
extern const char s_0969c6b8[] __asm__("s_0969c6b8");
extern const char s_0969c6ec[] __asm__("s_0969c6ec");
extern const char s_0969c71c[] __asm__("s_0969c71c");
extern const char s_0969c748[] __asm__("s_0969c748");
extern const char s_0969c770[] __asm__("s_0969c770");
extern const char s_0969c79c[] __asm__("s_0969c79c");
extern const char s_0969c7c8[] __asm__("s_0969c7c8");
extern const char s_0969c800[] __asm__("s_0969c800");

struct CDDElement {
    int m_0;
    int m_type;
};

struct CDDElementList {
    CDDElement &at(int i) __asm__("FUN_088bef50");
    int size() const { return m_size; }
    int m_size;
};

struct CDDErrorInfo {
    char m_0[24];
    ~CDDErrorInfo();
};

struct CDDValue {
    int get() __asm__("FUN_0809d03c");
};

struct CDDTxBufferAttribute {
    char m_pad0[0x1a8];
    CDDValue m_freeElements;

    unsigned char getErrorCode() __asm__("FUN_080b40c0");
    CDDErrorInfo getErrorInfo() __asm__("FUN_08409f6c");
};

struct CDDModel {
    CDDTxBufferAttribute *txBufferFreeElements() __asm__("FUN_09203f72");
};

struct CDataDisplayState {
    int m_mainState;
    int m_initState;
};

class CDataDisplayPresCtrl {
public:
    void processToSendElements() __asm__("FUN_088c4c74");
    void processStatusTxBuffer(int error) __asm__("FUN_088c4d74");
    void sendElements() __asm__("FUN_088c4870");
    void processGetTxBufferFreeElements() __asm__("FUN_088bd628");
    void stopTimer(int id) __asm__("FUN_088bd7cc");
    void continueInit() __asm__("FUN_088c04a0");
    void handleError(const unsigned char &code, const CDDErrorInfo &info) __asm__("FUN_088c3d88");

    char m_pad0[0x198];
    CDDModel *m_model;
    char m_pad19c[0x21c - 0x19c];
    CDataDisplayState m_state;
    char m_pad224[0x228 - 0x224];
    CDDElementList m_elements;
    char m_pad22c[0x2da - 0x22c];
    unsigned char m_numFreeElems;
    unsigned char m_numPendingElems;
    int m_isRequestForElementsSend;
};

void CDataDisplayPresCtrl::processToSendElements()
{
    CHBTrace trace(&traceProcessToSendElements);
    if (trace.isEnabled(64))
        trace.debug(s_0969c684, m_elements.m_size, m_numFreeElems);
    int reserve = 0;
    if (m_elements.size() > 0) {
        if (m_elements.at(0).m_type == 19 || m_elements.at(0).m_type == 20)
            reserve = 2;
    }
    if (m_numFreeElems > reserve + 1) {
        if (trace.isEnabled(64))
            trace.debug(s_0969c6b8, m_elements.m_size, m_numFreeElems, reserve);
        if (m_elements.m_size > 0)
            sendElements();
    } else {
        trace.warning(s_0969c6ec);
        processGetTxBufferFreeElements();
    }
}

void CDataDisplayPresCtrl::processStatusTxBuffer(int error)
{
    CHBTrace trace(&traceProcessStatusTxBuffer);
    m_isRequestForElementsSend = 0;
    stopTimer(3);
    if (error == 0) {
        m_numFreeElems = m_model->txBufferFreeElements()->m_freeElements.get();
        trace.info(s_0969c71c, m_numFreeElems - m_numPendingElems, m_numFreeElems, m_numPendingElems);
        if (m_numFreeElems >= m_numPendingElems) {
            m_numFreeElems = m_numFreeElems - m_numPendingElems;
            m_numPendingElems = 0;
        } else {
            trace.warning(s_0969c748);
            m_numFreeElems = 0;
            m_numPendingElems = 0;
        }
        if (m_elements.m_size != 0)
            trace.warning(s_0969c770, m_numFreeElems);
        else
            trace.info(s_0969c79c, m_numFreeElems);
        if (m_state.m_mainState == 3 && m_state.m_initState == 1) {
            trace.warning(s_0969c7c8);
            m_state.m_initState = 2;
            continueInit();
            return;
        }
        processToSendElements();
    } else {
        trace.warning(s_0969c800);
        CDDTxBufferAttribute *err = m_model->txBufferFreeElements();
        unsigned char code = err->getErrorCode();
        CDDErrorInfo info = err->getErrorInfo();
        handleError(code, info);
    }
}
