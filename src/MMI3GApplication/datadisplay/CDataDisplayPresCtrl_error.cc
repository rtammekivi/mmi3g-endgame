/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDErrorInfoD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessInternalError __asm__("d_09d00e9c");
extern const CHBTraceInfo traceProcessError __asm__("d_09d00ea8");
extern const char s_0969cc44[] __asm__("s_0969cc44");
extern const char s_0969cc64[] __asm__("s_0969cc64");
extern const char s_0969cc8c[] __asm__("s_0969cc8c");
extern const char s_0969cca4[] __asm__("s_0969cca4");

struct CDDErrorInfo {
    char m_0[24];
    ~CDDErrorInfo();
};

class CDDAttribute {
public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void setInternalError();

    unsigned char getErrorCode() __asm__("FUN_080b40c0");
    CDDErrorInfo getErrorInfo() __asm__("FUN_08409f6c");
};

class CDDModel {
public:
    CDDAttribute *power() __asm__("FUN_09203e70");
    CDDAttribute *version() __asm__("FUN_09203e82");
    CDDAttribute *frameRequest() __asm__("FUN_09203e96");
    CDDAttribute *frame() __asm__("FUN_09203eaa");
    CDDAttribute *activeFrame() __asm__("FUN_09203ebe");
    CDDAttribute *attr3ed2() __asm__("FUN_09203ed2");
    CDDAttribute *attr3ee6() __asm__("FUN_09203ee6");
    CDDAttribute *attr3efa() __asm__("FUN_09203efa");
    CDDAttribute *attr3f0e() __asm__("FUN_09203f0e");
    CDDAttribute *attr3f22() __asm__("FUN_09203f22");
    CDDAttribute *attr3f36() __asm__("FUN_09203f36");
    CDDAttribute *attr3f4a() __asm__("FUN_09203f4a");
    CDDAttribute *attr3f5e() __asm__("FUN_09203f5e");
};

struct CDDMessage {
    char m_pad0[26];
    unsigned short m_funcId;
};

class CDataDisplayPresCtrl {
public:
    void processInternalError(const CDDMessage &msg) __asm__("FUN_088c5664");
    void processError(const CDDMessage &msg) __asm__("FUN_088c5788");
    void processStatusPower(int error) __asm__("FUN_088c534c");
    void processStatusVersion(int error) __asm__("FUN_088c44cc");
    void processStatusFrameRequest(int error) __asm__("FUN_088c4220");
    void processStatusFrame(int error) __asm__("FUN_088c4f08");
    void processStatusTxBuffer(int error) __asm__("FUN_088c4d74");
    void handleError(const unsigned char &code, const CDDErrorInfo &info) __asm__("FUN_088c3d88");

    char m_pad0[0x198];
    CDDModel *m_model;
};

void CDataDisplayPresCtrl::processInternalError(const CDDMessage &msg)
{
    CHBTrace trace(&traceProcessInternalError);
    trace.warning(s_0969cc44, msg.m_funcId);
    switch (msg.m_funcId) {
    case 0x300:
        m_model->power()->setInternalError();
        processStatusPower(1);
        break;
    case 0x302:
        m_model->version()->setInternalError();
        processStatusVersion(1);
        break;
    case 0x330:
        m_model->frameRequest()->setInternalError();
        processStatusFrameRequest(1);
        break;
    case 0x332:
        m_model->frame()->setInternalError();
        processStatusFrame(1);
        break;
    default:
        trace.error(s_0969cc64);
        break;
    }
}

void CDataDisplayPresCtrl::processError(const CDDMessage &msg)
{
    CHBTrace trace(&traceProcessError);
    trace.warning(s_0969cc8c, msg.m_funcId);
    switch (msg.m_funcId) {
    case 0x300:
        processStatusPower(1);
        break;
    case 0x302:
        processStatusVersion(1);
        break;
    case 0x330:
        processStatusFrameRequest(1);
        break;
    case 0x332:
        processStatusFrame(1);
        break;
    case 0x405:
        processStatusTxBuffer(1);
        break;
    case 0x336: {
        CDDAttribute *a = m_model->activeFrame();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x3dc: {
        CDDAttribute *a = m_model->attr3ed2();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x3de: {
        CDDAttribute *a = m_model->attr3ee6();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x3da: {
        CDDAttribute *a = m_model->attr3efa();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x3e0: {
        CDDAttribute *a = m_model->attr3f0e();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x3e2: {
        CDDAttribute *a = m_model->attr3f22();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x3e4: {
        CDDAttribute *a = m_model->attr3f36();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x390: {
        CDDAttribute *a = m_model->attr3f4a();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    case 0x394: {
        CDDAttribute *a = m_model->attr3f5e();
        unsigned char code = a->getErrorCode();
        handleError(code, a->getErrorInfo());
        break;
    }
    default:
        trace.error(s_0969cca4);
        break;
    }
}
