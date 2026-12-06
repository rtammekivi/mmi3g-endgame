/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceClose __asm__("d_09cf9690");
extern const char textName[] __asm__("s_096040b0");
extern const char textFound[] __asm__("s_096040c0");
extern const char textNone[] __asm__("s_096040d0");

struct CRecorderTarget;
CRecorderTarget *findTarget(const char *name) __asm__("FUN_08461f58");
void releaseTarget(CRecorderTarget *t) __asm__("FUN_084620fc");
void closeTarget(CRecorderTarget *t) __asm__("FUN_08461f9c");

class CRecorderSession {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

class CPMMEMediaRecorderDMS {
public:
    void close() __asm__("FUN_087a6030");

private:
    char m_0[12];
    CRecorderSession *m_session;
};

void CPMMEMediaRecorderDMS::close()
{
    CHBTrace trace(&traceClose);
    if (m_session) {
        if (m_session->vf8()) {
            CRecorderTarget *t = findTarget(textName);
            if (t) {
                trace.error(textFound);
                releaseTarget(t);
                closeTarget(t);
            }
        }
        m_session->vf4();
        m_session = 0;
    } else {
        trace.error(textNone);
    }
}
