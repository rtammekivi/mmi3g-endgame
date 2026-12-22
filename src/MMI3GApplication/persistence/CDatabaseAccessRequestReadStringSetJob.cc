/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CPersistenceStringArrayC1ERKS_=0x0806c508 _ZN23CPersistenceStringArrayD1Ev=0x0804d4b0 _ZN23CPersistenceStringArrayC1Ev=0x080642b0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiExecute __asm__("d_09d03454");

int CDatabaseAccessRequestReadStringSetJob::execute()
{
    CHBTrace trace(&tiExecute);
    CPersistenceStringArray values;
    int complete = 1;
    for (int i = 0; i < m_count; i++) {
        CHBString value;
        if (m_owner->readString(m_nameSpace, m_key + i, value) != 1) {
            complete = 0;
            break;
        }
        values.append(value);
    }
    if (complete)
        m_owner->stub()->responseReadStringSet(m_nameSpace, m_key, values, 0);
    else
        m_owner->stub()->responseReadStringSet(m_nameSpace, m_key, values, 2);
    return 1;
}
