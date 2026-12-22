/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CPersistenceStringArrayC1ERKS_=0x0806c508 _ZN23CPersistenceStringArrayD1Ev=0x0804d4b0 _ZN23CPersistenceStringArrayC1Ev=0x080642b0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

extern const CHBTraceInfo tiPrepare __asm__("d_09d032c0");
extern const char sNoDatabase[] __asm__("s_096ba744");
extern const char sSelectError[] __asm__("s_096ba774");
extern const char sUpdate[] __asm__("s_096ba7a4");
extern const char sInsert[] __asm__("s_096ba7f4");
extern const char sStatement[] __asm__("s_096ba840");
extern const char sPrepareFailed[] __asm__("s_096ba874");
extern const char sBindFailed[] __asm__("s_096ba8b0");

int CDatabaseAccessPresCtrl::prepare(const char *table, sqlite3_stmt **statement, const int &nameSpace,
                                     const long long &key)
{
    CHBTrace trace(&tiPrepare);
    if (!m_open || !m_database) {
        trace.error(sNoDatabase);
        return -1;
    }
    int count = select(table, statement, nameSpace, key);
    if (statement && *statement)
        sqlite3_finalize(*statement);
    if (count < 0) {
        trace.error(sSelectError);
        return -1;
    }
    CHBString sql;
    if (count > 0)
        sql.format(sUpdate, table);
    else
        sql.format(sInsert, table);
    if (trace.isEnabled(64))
        trace.debug(sStatement, sql.text());
    if (sqlite3_prepare(m_database, sql.text(), -1, statement, 0)) {
        trace.warning(sPrepareFailed);
        return -1;
    }
    int nameSpaceIndex;
    int keyIndex;
    if (count > 0) {
        nameSpaceIndex = 2;
        keyIndex = 3;
    } else {
        nameSpaceIndex = 1;
        keyIndex = 2;
    }
    if (!statement || sqlite3_bind_int(*statement, nameSpaceIndex, nameSpace)
        || sqlite3_bind_int64(*statement, keyIndex, key)) {
        trace.warning(sBindFailed);
        return -1;
    }
    return count;
}
