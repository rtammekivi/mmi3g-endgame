/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"
#include "sqlite.h"

void hbAssertMessage(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char databaseSource[] __asm__("s_096ba378");
extern const CHBTraceInfo traceSetMedium __asm__("d_09d03290");
extern const char textRamClose[] __asm__("s_096bb534");
extern const char flashPath[] __asm__("s_096ba3f0");
extern const char ramPath[] __asm__("s_096ba3d8");
extern const char textRamOpen[] __asm__("s_096bb55c");
extern const char textRamFailed[] __asm__("s_096bb584");
extern const char textFlashClose[] __asm__("s_096bb5b0");
extern const char textFlashOpen[] __asm__("s_096bb5dc");
extern const char textFlashFailed[] __asm__("s_096bb608");

void CDatabaseAccessPresCtrl::requestSetMedium(const int &medium)
{
    CHBTrace trace(&traceSetMedium);
    switch (medium) {
    case 0:
        if (m_stub->medium() != 0) {
            if (m_database == 0 || sqlite3_close(m_database) != SQLITE_OK) {
                hbAssertMessage(876, databaseSource, textRamClose);
            } else {
                m_database = 0;
                copyToRam(flashPath);
                if (sqlite3_open(ramPath, &m_database) != SQLITE_OK) {
                    hbAssertMessage(881, databaseSource, textRamOpen);
                    sqlite3_close(m_database);
                    m_database = 0;
                    trace.error(textRamFailed);
                } else {
                    m_stub->mediumChanged(0);
                }
            }
        }
        break;
    case 1:
        if (m_stub->medium() != 1) {
            if (m_database == 0 || sqlite3_close(m_database) != SQLITE_OK) {
                hbAssertMessage(900, databaseSource, textFlashClose);
            } else {
                m_database = 0;
                copyToFlash();
                if (sqlite3_open(flashPath, &m_database) == SQLITE_OK) {
                    m_stub->mediumChanged(1);
                } else {
                    hbAssertMessage(904, databaseSource, textFlashOpen);
                    sqlite3_close(m_database);
                    m_database = 0;
                    trace.error(textFlashFailed);
                }
            }
        }
        break;
    }
}
