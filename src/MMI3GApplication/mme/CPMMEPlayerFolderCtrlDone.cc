/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderDone __asm__("d_09cfa168");
extern const char msgFolderDone[] __asm__("s_09610078");

class CPFolderQueryIf {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual int result();
};

class CPMMEPlayerFolderCtrlDone {
public:
    void stopQuery(int *cookie) __asm__("FUN_0879cea0");
    void queryDone(int cookie) __asm__("FUN_087b81b8");

    char m_pad0[0x2fc];
    struct {
        int m_0;
        CPFolderQueryIf *m_query;
    } m_2fc;
    char m_pad304[0x43c - 0x304];
    struct {
        char m_pad[60];
        int m_result;
    } m_43c;
    int m_pending;
};

void CPMMEPlayerFolderCtrlDone::queryDone(int cookie)
{
    CHBTrace trace(&traceFolderDone);
    if (m_pending == cookie && m_pending != 0) {
        if (m_2fc.m_query != 0) {
            stopQuery(&m_43c.m_result);
            m_43c.m_result = m_2fc.m_query->result();
        }
    } else {
        trace.error(msgFolderDone);
    }
}
