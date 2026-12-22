/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CQdbVersionEventC1ERK9CHBStringi=0x083e8518 _ZN16CQdbVersionEventD1Ev=0x083e8554 _ZN11CGQdbResultC1Ev=0x08f94db4 _ZN11CGQdbResultD1Ev=0x08f94dd0 */
#include "CQdbJob.h"

extern const CHBTraceInfo traceVersion __asm__("d_09cdaad4");
extern const char sCannotDisconnect[] __asm__("s_094ff268");
extern const char sWrongDatabase[] __asm__("s_094ff29c");
extern const char sInvalidPath[] __asm__("s_094ff2f0");
extern const char sCannotConnect[] __asm__("s_094ff314");
extern const char sSelectVersion[] __asm__("s_094ff33c");
extern const char sQueryFailed[] __asm__("s_094ff358");
extern const char sVersionColumn[] __asm__("s_094ff3a0");
extern const char sNoVersionColumn[] __asm__("s_094ff3a8");
extern const char sMoreVersions[] __asm__("s_094ff3f0");
extern const char sReadFailed[] __asm__("s_094ff434");
extern const char sVersionFormat[] __asm__("s_094ff480");
extern const char sBufferOverflow[] __asm__("s_094ff488");

void CQdbJobDbVersion::finish()
{
    CHBTrace trace(&traceVersion);
    CQdbVersionEvent event(m_version, m_session);
    event.send();
    if (m_qdb.disconnect())
        trace.error(sCannotDisconnect, m_qdb.path().c_str(), m_qdb.errorMessage().c_str());
}

int CQdbJobDbVersion::execute()
{
    CHBTrace trace(&traceVersion);
    CHBString path;
    do {
        if (m_database == DATABASE_ALL) {
            trace.error(sWrongDatabase);
            break;
        }
        path = databasePath(m_database);
        if (path.isEmpty()) {
            trace.error(sInvalidPath);
            break;
        }
        m_qdb.setPath(path);
        if (m_qdb.connect(1)) {
            trace.error(sCannotConnect, m_qdb.path().c_str());
            break;
        }
        CGQdbResult result;
        if (m_qdb.query(sSelectVersion, result, 0)) {
            trace.error(sQueryFailed);
            break;
        }
        int column = result.columnIndex(sVersionColumn);
        if (column < 0) {
            trace.error(sNoVersionColumn);
            break;
        }
        if (result.rowCount() != 1) {
            trace.error(sMoreVersions);
            break;
        }
        unsigned long long version;
        if (!result.getInt64(0, column, &version)) {
            trace.error(sReadFailed);
            break;
        }
        if (!m_version.format(sVersionFormat, version)) {
            trace.error(sBufferOverflow);
            break;
        }
    } while (0);
    finish();
    return 1;
}
