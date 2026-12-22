/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

int removeFile(const char *path) __asm__("FUN_08049c04");

extern const char databaseSource[] __asm__("s_096ba378");
extern const CHBTraceInfo traceIntegrityCheck __asm__("d_09d032f0");
extern const char textInFlash[] __asm__("s_096bb2e8");
extern const char textCorrupted[] __asm__("s_096bb338");
extern const char backupPath[] __asm__("s_096bb1a0");
extern const char textRestoring[] __asm__("s_096bb390");
extern const char ramPath[] __asm__("s_096ba3d8");
extern const char textOpenFailed[] __asm__("s_096bb3e0");
extern const char textCreating[] __asm__("s_096bb430");
extern const char textCreated[] __asm__("s_096bb478");
extern const char textCreateFailed[] __asm__("s_096bb4c0");

int CDatabaseAccessPresCtrl::integrityCheckDatabase()
{
    CHBTrace trace(&traceIntegrityCheck);
    if (m_stub->medium() == 1) {
        trace.error(textInFlash);
        return 0;
    }
    int result = checkIntegrity();
    if (!result) {
        int restored = 0;
        trace.error(textCorrupted);
        sqlite3_close(m_database);
        if (isValidDatabase(backupPath) == 1) {
            if (sqlite3_open(backupPath, &m_database) == SQLITE_OK) {
                int valid = checkIntegrity();
                if (sqlite3_close(m_database) != SQLITE_OK)
                    hbAssertFailed(471, databaseSource);
                if (valid == 1) {
                    trace.error(textRestoring);
                    copyToRam(backupPath);
                    if (sqlite3_open(ramPath, &m_database) == SQLITE_OK) {
                        restored = 1;
                    } else {
                        sqlite3_close(m_database);
                        m_database = 0;
                        trace.error(textOpenFailed);
                    }
                } else {
                    removeFile(backupPath);
                }
            } else {
                sqlite3_close(m_database);
                m_database = 0;
            }
        }
        if (!restored) {
            trace.error(textCreating);
            removeFile(ramPath);
            if (sqlite3_open(ramPath, &m_database) == SQLITE_OK) {
                if (createTables() == 1) {
                    trace.error(textCreated);
                } else {
                    trace.error(textCreateFailed);
                    sqlite3_close(m_database);
                    m_database = 0;
                }
            } else {
                sqlite3_close(m_database);
                m_database = 0;
            }
        }
    }
    return result;
}
