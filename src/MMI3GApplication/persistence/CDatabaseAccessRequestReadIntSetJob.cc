/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CPersistenceIntArrayC1ERKS_=0x0831b288 _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN20CPersistenceIntArrayC1Ev=0x08099b5c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiExecute __asm__("d_09d0349c");

int CDatabaseAccessRequestReadIntSetJob::execute()
{
    CHBTrace trace(&tiExecute);
    bool complete = true;
    CPersistenceIntArray values;
    for (int i = 0; i < m_count; i++) {
        int value;
        if (m_owner->readInt(m_nameSpace, m_key + i, value) != 1) {
            complete = false;
            break;
        }
        values.append(value);
    }
    if (complete)
        m_owner->stub()->responseReadIntSet(m_nameSpace, m_key, values, 0);
    else
        m_owner->stub()->responseReadIntSet(m_nameSpace, m_key, values, 2);
    return 1;
}
