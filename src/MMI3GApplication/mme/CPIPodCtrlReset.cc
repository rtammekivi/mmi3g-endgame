/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPIPodCtrl.h"

extern const CHBTraceInfo traceCtrlReset __asm__("d_09cf89a4");

struct CPIPodMapperDetach {
    int detach(void *owner, void *const &entry) __asm__("FUN_084542ac");
};

struct CPIPodCtrlSub {
    char m_pad0[48];
    char *m_entry;
};

void CPIPodCtrl::reset()
{
    CHBTrace trace(&traceCtrlReset);
    CPIPodCtrlSub *sub = (CPIPodCtrlSub *)((char *)this + 116);
    list().reset();
    autoplay().reset();
    mapper().reset();
    name() = ipodEmptyName;
    if (sub->m_entry) {
        ((CPIPodMapperDetach *)m_mapper)->detach((char *)this + 20, (void *)sub->m_entry);
        sub->m_entry = 0;
    }
}
