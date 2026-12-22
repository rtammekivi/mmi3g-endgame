/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CMediaQuery.h"

class CPMMEPlayerDBLCtrl {
public:
    void checkForUpdate(CMediaResultSet *result) __asm__("FUN_087ac5ec");

private:
    void updateTables(int kind, int force) __asm__("FUN_087ac3a0");

    char m_0[0x1fc];
    struct {
        int m_0[2];
        int updateDuringSync;
    } m_sync;
};

extern const CHBTraceInfo traceCheckForUpdate __asm__("d_09cf990c");
extern const unsigned currentSchemaVersion __asm__("d_09933950");
extern const char sNoResult[] __asm__("s_096078f0");
extern const char sLibraryEmpty[] __asm__("s_09607908");
extern const char sLibraryEmpty2[] __asm__("s_09607938");
extern const char sTablesNotEmpty[] __asm__("s_0960796c");
extern const char sTablesEmpty[] __asm__("s_096079ac");
extern const char sNotSynced[] __asm__("s_096079f8");
extern const char sUpdateForced[] __asm__("s_09607a48");

void CPMMEPlayerDBLCtrl::checkForUpdate(CMediaResultSet *result)
{
    CHBTrace trace(&traceCheckForUpdate);
    m_sync.updateDuringSync = 0;
    if (!result) {
        trace.warning(sNoResult);
        return;
    }
    if (result->rowCount() == 0) {
        trace.info(sLibraryEmpty);
        m_sync.updateDuringSync = 1;
        return;
    }
    CMediaRow row;
    result->row(0, row);
    if (row.get(0).toInt() == 0) {
        trace.info(sLibraryEmpty2);
        m_sync.updateDuringSync = 1;
        return;
    }
    int entries = row.get(2).toInt();
    entries += row.get(3).toInt();
    entries += row.get(4).toInt();
    entries += row.get(5).toInt();
    entries += row.get(6).toInt();
    if (entries) {
        trace.info(sTablesNotEmpty);
        return;
    }
    trace.info(sTablesEmpty);
    m_sync.updateDuringSync = 1;
    unsigned version = row.get(1).toUInt();
    if (currentSchemaVersion != version) {
        if (!m_sync.updateDuringSync) {
            trace.info(sNotSynced);
            return;
        }
        trace.info(sUpdateForced);
    }
    updateTables(-1, 0);
}
