/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

extern const CHBTraceInfo tiSelect __asm__("d_09d032cc");
extern const char sNoDatabase[] __asm__("s_096ba63c");
extern const char sSelect[] __asm__("s_096ba66c");
extern const char sPrepareFailed[] __asm__("s_096ba6c8");
extern const char sBindFailed[] __asm__("s_096ba708");

int CDatabaseAccessPresCtrl::select(const char *table, sqlite3_stmt **statement, const int &nameSpace,
                                    const long long &key)
{
    CHBTrace trace(&tiSelect);
    if (!m_open || !m_database) {
        trace.error(sNoDatabase);
        return -1;
    }
    CHBString sql;
    sql.format(sSelect, table);
    if (sqlite3_prepare(m_database, sql.text(), -1, statement, 0)) {
        trace.error(sPrepareFailed, sql.text());
        return -1;
    }
    if (!statement || sqlite3_bind_int(*statement, 1, nameSpace) || sqlite3_bind_int64(*statement, 2, key)) {
        trace.warning(sBindFailed);
        return -1;
    }
    switch (sqlite3_step(*statement)) {
    case SQLITE_ROW:
        return 1;
    case SQLITE_DONE:
        return 0;
    default:
        return -1;
    }
}
