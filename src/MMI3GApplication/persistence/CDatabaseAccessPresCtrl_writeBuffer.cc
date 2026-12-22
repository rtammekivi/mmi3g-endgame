/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

extern const CHBTraceInfo traceWriteBuffer __asm__("d_09d03308");
extern const char textWriteBuffer[] __asm__("s_096bb960");
extern const char textFailed[] __asm__("s_096bb9a0");
extern const char textByte[] __asm__("s_096bb9e4");
extern const char textLastMode[] __asm__("s_096bb9f0");

int CDatabaseAccessPresCtrl::writeBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data)
{
    CHBTrace trace(&traceWriteBuffer);
    trace.info(textWriteBuffer, nameSpace, key);
    if (data.size() <= 0)
        return 0;
    int result = 0;
    sqlite3_stmt *statement = 0;
    int found = prepare(m_writeBuffer, &statement, nameSpace, key);
    if (found > 0) {
        const char *bytes = &data.at(0);
        int size = data.size();
        result = sqlite3_bind_blob(statement, 1, bytes, size, SQLITE_TRANSIENT) == SQLITE_OK;
    } else if (found == 0) {
        const char *bytes = &data.at(0);
        int size = data.size();
        result = sqlite3_bind_blob(statement, 3, bytes, size, SQLITE_TRANSIENT) == SQLITE_OK;
    }
    if (result && sqlite3_step(statement) != SQLITE_DONE) {
        trace.error(textFailed, nameSpace, key);
        result = 0;
    }
    if (trace.isEnabled(8)) {
        int size = data.size();
        for (int i = 0; i < size; ++i)
            trace.info(textByte, i, data.at(i));
    }
    if (statement != 0)
        sqlite3_finalize(statement);
    if (nameSpace == 256 && data.size() > 11)
        trace.warning(textLastMode, data.at(7), data.at(11));
    return result;
}
