/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

extern const CHBTraceInfo tiExecSqlCommand __asm__("d_09d0326c");
extern const char sCommandFailed[] __asm__("s_096bafe8");

int CDatabaseAccessPresCtrl::execSqlCommand(const char *command)
{
    CHBTrace trace(&tiExecSqlCommand);
    if (!m_database)
        return 0;
    short result = sqlite3_exec(m_database, command, 0, 0, 0);
    if (result == SQLITE_OK)
        return 1;
    trace.error(sCommandFailed, command, result);
    return 0;
}
