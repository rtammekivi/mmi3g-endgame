/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceLogDevInfoEvent __asm__("d_09cfe0e0");
extern const char sErrorInternal[] __asm__("s_0966f18c");
extern const char sStatusTimeout[] __asm__("s_0966f1ac");
extern const char sMethodTimeout[] __asm__("s_0966f1cc");
extern const char sNotificationTimeout[] __asm__("s_0966f1ec");

struct SLogDevEvent {
    int m_0[5];
    int m_type;
    unsigned short m_24;
    unsigned short m_functionId;
};

class CCarComfortBaseHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void processStatus(const SLogDevEvent *const event, int error);
    virtual void processProcessing(const SLogDevEvent *const event);
    void processLogDevInfoEvent(const SLogDevEvent *const event) __asm__("FUN_088573f8");
    void onAttached() __asm__("FUN_0885736c");
    void onDetached() __asm__("FUN_088573ac");
};

void CCarComfortBaseHandler::processLogDevInfoEvent(const SLogDevEvent *const event)
{
    CHBTrace trace(&traceLogDevInfoEvent);
    switch (event->m_type) {
    case 11:
        onAttached();
        break;
    case 12:
        onDetached();
        break;
    case 7:
        processStatus(event, 0);
        break;
    case 1:
        processStatus(event, 0);
        break;
    case 6:
        processProcessing(event);
        break;
    case 4:
        processStatus(event, 1);
        break;
    case 14:
        trace.warning(sErrorInternal, event->m_functionId);
        break;
    case 10:
        trace.warning(sStatusTimeout, event->m_functionId);
        break;
    case 8:
        trace.warning(sMethodTimeout, event->m_functionId);
        break;
    case 9:
        trace.warning(sNotificationTimeout, event->m_functionId);
        break;
    }
}
