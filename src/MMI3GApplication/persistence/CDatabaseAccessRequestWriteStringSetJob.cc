/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CPersistenceStringArrayC1ERKS_=0x0806c508 _ZN23CPersistenceStringArrayD1Ev=0x0804d4b0 _ZN23CPersistenceStringArrayC1Ev=0x080642b0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiExecute __asm__("d_09d03478");
extern const char sBegin[] __asm__("s_096bcbec");
extern const char sCommit[] __asm__("s_096bcc00");
extern const char sRollback[] __asm__("s_096bcc14");

int CDatabaseAccessRequestWriteStringSetJob::execute()
{
    CHBTrace trace(&tiExecute);
    if (!m_owner->execSqlCommand(sBegin)) {
        m_owner->stub()->responseWriteStringSet(m_nameSpace, m_key, 4);
        return 0;
    }
    bool stored = true;
    for (int i = 0; i < m_count; i++) {
        const CHBString &value = m_data.at(i);
        if (m_owner->writeString(m_nameSpace, m_key + i, value) != 1) {
            stored = false;
            break;
        }
    }
    if (stored && m_owner->execSqlCommand(sCommit)) {
        m_owner->stub()->responseWriteStringSet(m_nameSpace, m_key, 0);
    } else {
        m_owner->execSqlCommand(sRollback);
        m_owner->stub()->responseWriteStringSet(m_nameSpace, m_key, 4);
    }
    return 1;
}
