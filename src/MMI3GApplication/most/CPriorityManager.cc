/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPriorityManager.h"

extern const CHBTraceInfo priorityInfo __asm__("d_09d7da58");
extern const char priorityFile[] __asm__("d_099828f0");

int CPriorityManager::priorityOf(unsigned short application)
{
    CHBTrace trace(&priorityInfo);
    if (!application)
        return -1;
    int index = m_priorities.indexOf(application);
    if (index != -1) {
        if (m_priorities.at(index).value == -1) {
            m_priorities.remove(index);
            if (!m_priorities.insert(application, -2))
                hbAssertFailed(67, priorityFile);
        }
        return m_priorities.at(index).value;
    }
    return 0;
}
