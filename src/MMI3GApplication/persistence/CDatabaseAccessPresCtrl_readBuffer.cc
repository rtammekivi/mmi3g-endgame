/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN16CPersistenceDataC1Ei=0x08386b84 */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

extern const CHBTraceInfo tiRequestReadBuffer __asm__("d_09d033b0");
extern const char sReadBuffer[] __asm__("s_096bbb5c");
extern const char sByte[] __asm__("s_096bb9e4");
extern const char sLastMode[] __asm__("s_096bbba8");
extern const char sReadFailed[] __asm__("s_096bbbd4");

void CDatabaseAccessPresCtrl::requestReadBuffer(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&tiRequestReadBuffer);
    sqlite3_stmt *statement = 0;
    if (select(m_writeBuffer, &statement, nameSpace, key) > 0 && sqlite3_column_type(statement, 2) == SQLITE_BLOB) {
        const char *blob = (const char *)sqlite3_column_blob(statement, 2);
        short size = sqlite3_column_bytes(statement, 2);
        CPersistenceData data(size);
        data.insert(0, size, blob);
        m_stub->responseReadBuffer(nameSpace, key, data, 0);
        trace.info(sReadBuffer, nameSpace, key, size);
        if (trace.isEnabled(8)) {
            for (int i = 0; i < size; i++)
                trace.info(sByte, i, blob[i]);
        }
        if ((nameSpace == 0x100) & (size > 11))
            trace.warning(sLastMode, blob[7], blob[11]);
    } else if (!handleDefaultBufferValue(nameSpace, key)) {
        CPersistenceData empty;
        m_stub->responseReadBuffer(nameSpace, key, empty, 2);
        trace.warning(sReadFailed, nameSpace, key);
    }
    if (statement)
        sqlite3_finalize(statement);
}
