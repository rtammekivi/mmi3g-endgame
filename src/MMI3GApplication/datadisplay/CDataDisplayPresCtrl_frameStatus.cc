/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDErrorInfoD1Ev=0x0807d524 _ZN15CDDVisibilitiesC1Ev=0x0917112c _ZN15CDDVisibilitiesD1Ev=0x0917115c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatusFrame __asm__("d_09d00f08");
extern const char s_0969c838[] __asm__("s_0969c838");
extern const char s_0969c840[] __asm__("s_0969c840");
extern const char s_0969c848[] __asm__("s_0969c848");
extern const char s_0969c880[] __asm__("s_0969c880");
extern const char s_0969c8ac[] __asm__("s_0969c8ac");
extern const char s_0969c22c[] __asm__("s_0969c22c");
extern const char s_0969c8dc[] __asm__("s_0969c8dc");
extern const char s_0969c900[] __asm__("s_0969c900");
extern const char s_0969c914[] __asm__("s_0969c914");
extern const char s_0969c93c[] __asm__("s_0969c93c");
extern const char s_0969c950[] __asm__("s_0969c950");
extern const char s_0969c970[] __asm__("s_0969c970");
extern const char s_0969c998[] __asm__("s_0969c998");
extern const char s_0969c9b8[] __asm__("s_0969c9b8");
extern const char s_0969c318[] __asm__("s_0969c318");
extern const char s_0969c9e0[] __asm__("s_0969c9e0");
extern const char s_0969ca10[] __asm__("s_0969ca10");

struct CDDErrorInfo {
    char m_0[24];
    ~CDDErrorInfo();
};

struct CDDValue {
    int get() __asm__("FUN_0809d03c");
};

struct CDDVisibilities {
    CDDVisibilities();
    ~CDDVisibilities();
    int m_visibility;
    int m_command;
};

struct CDDFrameStatus {
    char m_pad0[0x1a8];
    CDDValue m_frame;
    char m_pad1a9[0x1c0 - 0x1a9];
    CDDValue m_command;
    char m_pad1c1[0x1d8 - 0x1c1];
    CDDValue m_visibility;

    int setFrame(int frame) __asm__("FUN_088bc2c0");
    int setCommand(int cmd) __asm__("FUN_088bc304");
    int setError(int e) __asm__("FUN_08c5ae20");
    unsigned char getErrorCode() __asm__("FUN_080b40c0");
    CDDErrorInfo getErrorInfo() __asm__("FUN_08409f6c");
};

struct CDDModel {
    CDDFrameStatus *frameStatus() __asm__("FUN_09203eaa");
};

class CDDDisplayHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setStateLine(CDDVisibilities &v);
    virtual void setList(CDDVisibilities &v);
    virtual void setRGI(CDDVisibilities &v);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void setDsiState(const int &state);
};

struct CDataDisplayState {
    int m_mainState;
    int m_initState;
};

struct CDDElementList {
    int size() const { return m_size; }
    int m_size;
};

struct CDDNotification {
    char m_pad0[16];
    int m_frameArrived;
};

class CDDPresCtrlBase {
public:
    virtual void b0();
    char m_pad4[16];
};

class CDataDisplayPresCtrl : public CDDPresCtrlBase, public CDDDisplayHandler {
public:
    void processStatusFrame(int error) __asm__("FUN_088c4f08");
    int isAllNotified() __asm__("FUN_088bc784");
    void setMainState(int s) __asm__("FUN_088c3440");
    void administrateTxBuffer() __asm__("FUN_088bca14");
    void sendFrameDataNew(const int &frame, int b) __asm__("FUN_088c26ec");
    static int toVisibility(const int &v) __asm__("FUN_088bd190");
    static int toCommand(const unsigned int &v) __asm__("FUN_088bd1b0");
    const char *visibilityName(const CDDVisibilities &v) __asm__("FUN_088bd1ec");
    void stopTimer(int id) __asm__("FUN_088bd7cc");
    void processGetTxBufferFreeElements() __asm__("FUN_088bd628");
    void hideAllFrames() __asm__("FUN_088c3298");
    void processToSendElements() __asm__("FUN_088c4c74");
    void handleError(const unsigned char &code, const CDDErrorInfo &info) __asm__("FUN_088c3d88");
    int isHideAllFramesPending() const { return m_hideAllFramesStep != 0; }

    char m_pad18[0x198 - 24];
    CDDModel *m_model;
    char m_pad19c[0x1ac - 0x19c];
    int m_isStateLineChanged;
    int m_isListItemChanged;
    char m_pad1b4[0x21c - 0x1b4];
    CDataDisplayState m_state;
    char m_pad224[0x228 - 0x224];
    CDDElementList m_elements;
    char m_pad22c[0x2bc - 0x22c];
    CDDNotification m_notification;
    char m_pad2d0;
    char m_pad2d1[0x2d4 - 0x2d1];
    int m_feedbackArrived;
    char m_hideAllFramesStep;
    char m_numOfErrors;
};

void CDataDisplayPresCtrl::processStatusFrame(int error)
{
    CHBTrace trace(&traceProcessStatusFrame);
    CDDFrameStatus *status = m_model->frameStatus();
    int frame = status->m_frame.get();
    unsigned int cmd = status->m_command.get();
    trace.info(s_0969c848, frame, cmd, error ? s_0969c838 : s_0969c840);
    if (cmd < 2)
        m_feedbackArrived = 1;
    else
        trace.info(s_0969c880);
    if (error == 0) {
        m_numOfErrors = 0;
        if (frame == 0) {
            if (m_notification.m_frameArrived == 0) {
                trace.warning(s_0969c8ac);
                m_notification.m_frameArrived = 1;
                if (isAllNotified()) {
                    m_state.m_mainState = 2;
                    trace.warning(s_0969c22c);
                    setMainState(1);
                }
            } else {
                trace.warning(s_0969c8dc);
            }
        } else if (cmd == 3) {
            trace.info(s_0969c900);
            administrateTxBuffer();
            status->setFrame(frame);
            status->setCommand(3);
            status->setError(0);
            sendFrameDataNew(frame, 0);
        } else {
            CDDVisibilities vis;
            switch (frame) {
            case 1:
                vis.m_visibility = toVisibility(status->m_visibility.get());
                vis.m_command = toCommand(cmd);
                if (trace.isEnabled(64))
                    trace.debug(s_0969c914, visibilityName(vis));
                setStateLine(vis);
                {
                    int v = vis.m_visibility;
                    if (v == 1) {
                        trace.info(s_0969c93c);
                        m_isStateLineChanged = v;
                    }
                }
                break;
            case 2:
                vis.m_visibility = toVisibility(status->m_visibility.get());
                vis.m_command = toCommand(cmd);
                setList(vis);
                if (trace.isEnabled(64))
                    trace.debug(s_0969c950, visibilityName(vis));
                {
                    int v = vis.m_visibility;
                    if (v == 2) {
                        trace.info(s_0969c970);
                        vis.m_visibility = 1;
                        setRGI(vis);
                    } else if (v == 1) {
                        trace.info(s_0969c93c);
                        m_isListItemChanged = v;
                    }
                }
                break;
            case 3:
                vis.m_visibility = toVisibility(status->m_visibility.get());
                vis.m_command = toCommand(cmd);
                setRGI(vis);
                if (trace.isEnabled(64))
                    trace.debug(s_0969c998, visibilityName(vis));
                if (vis.m_visibility == 2) {
                    trace.info(s_0969c9b8);
                    vis.m_visibility = 1;
                    setList(vis);
                }
                break;
            default:
                trace.info(s_0969c318, frame);
                break;
            }
            if (m_feedbackArrived) {
                m_pad2d0 = 0;
                stopTimer(1);
                setDsiState(2);
                trace.info(s_0969c9e0);
            }
            if (cmd < 2)
                processGetTxBufferFreeElements();
            if (vis.m_command == 2 && isHideAllFramesPending())
                hideAllFrames();
            else if (m_feedbackArrived && m_elements.size() > 0)
                processToSendElements();
        }
    } else {
        trace.warning(s_0969ca10);
        CDDFrameStatus *err = m_model->frameStatus();
        unsigned char code = err->getErrorCode();
        CDDErrorInfo info = err->getErrorInfo();
        handleError(code, info);
    }
}
