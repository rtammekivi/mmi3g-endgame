/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

extern const CHBTraceInfo traceCheckTable __asm__("d_09d032b4");
extern const char textNotOpened[] __asm__("s_096ba458");
extern const char queryTable[] __asm__("s_096ba4a8");
extern const char textPrepareFailed[] __asm__("s_096ba4ec");
extern const char textFound[] __asm__("s_096ba52c");
extern const char textNotFound[] __asm__("s_096ba55c");
extern const char textUnknownError[] __asm__("s_096ba590");

int CDatabaseAccessPresCtrl::checkTable(const char *name)
{
    CHBTrace trace(&traceCheckTable);
    sqlite3_stmt *statement = 0;
    if (m_database == 0) {
        trace.error(textNotOpened);
        return -1;
    }
    CHBString query;
    query.format(queryTable, name);
    if (sqlite3_prepare(m_database, query.text(), -1, &statement, 0) != SQLITE_OK) {
        trace.error(textPrepareFailed, query.text());
        return -1;
    }
    short result = sqlite3_step(statement);
    if (statement != 0)
        sqlite3_finalize(statement);
    switch (result) {
    case SQLITE_ROW:
        trace.info(textFound, name);
        return 1;
    case SQLITE_DONE:
        trace.warning(textNotFound, name);
        return 0;
    default:
        trace.error(textUnknownError, name);
        return -1;
    }
}
