/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CMediaQuery.h"

CMediaDMSFacade *getDmsFacade(const CHBString &name) __asm__("FUN_08f5b488");

extern const CHBTraceInfo traceUpdateTables __asm__("d_09cf9924");
extern const char sUpdateInProgress[] __asm__("s_096077fc");
extern const char sMme[] __asm__("s_09607818");
extern const char sFacadeNull[] __asm__("s_0960781c");
extern const char sExecutingUpdate[] __asm__("s_0960782c");
extern const char sqlAllTablesUpdate[] __asm__("s_09607858");
extern const char sqlAllTablesPurge[] __asm__("s_0960786c");
extern const char sqlAllTablesExtraDelete[] __asm__("s_0960787c");
extern const char sqlAllTablesExtraUpdate[] __asm__("s_09607894");
extern const char sExecutingPurge[] __asm__("s_096078ac");
extern const char sqlAllTablesExtraDummyPurge[] __asm__("s_096078d4");

class CPMMEPlayerDBLCtrl {
public:
    void updateTables(int mediumID, int force) __asm__("FUN_087ac3a0");

private:
    int m_0[5];
    int m_20[5];
    CMediaDMSFacade *m_dmsFacade;
    int m_44[(0x104 - 44) / 4];
    unsigned long long m_mediumID;
    int m_10c[(0x164 - 0x10c) / 4];
    int m_mode;
    int m_168[(0x1fc - 0x168) / 4];
    struct SSync {
        int m_0[2];
        int isUpdateNeeded;
        int isUpdateForced;
        int isUpdating;
        int m_20[3];
        CMediaResultSet *query;
        int extraUpdate;
        int forcedExtraUpdate;
        int dummyPurge;
    } m_sync;
};

void CPMMEPlayerDBLCtrl::updateTables(int mediumID, int force)
{
    CHBTrace trace(&traceUpdateTables);
    if (m_sync.isUpdating) {
        trace.info(sUpdateInProgress);
        return;
    }
    CMediaDMSFacade *facade;
    if (m_dmsFacade) {
        facade = m_dmsFacade;
    } else {
        facade = getDmsFacade(CHBString(sMme));
    }
    if (facade == 0) {
        trace.info(sFacadeNull);
        return;
    }
    m_sync.isUpdating = 1;
    CHBVariant64 id(mediumID < 0 ? m_mediumID : (unsigned long long)mediumID);
    trace.info(sExecutingUpdate);
    facade->execute((CMediaDMSListener *)m_20, CHBString(sqlAllTablesUpdate), 0, &id, 1);
    facade->execute((CMediaDMSListener *)m_20, CHBString(sqlAllTablesPurge), 0, 0, 1);
    facade->execute((CMediaDMSListener *)m_20, CHBString(sqlAllTablesExtraDelete), 0, 0, 1);
    if (force) {
        m_sync.forcedExtraUpdate = facade->execute((CMediaDMSListener *)m_20, CHBString(sqlAllTablesExtraUpdate), 0, &id, 1);
    } else {
        m_sync.extraUpdate = facade->execute((CMediaDMSListener *)m_20, CHBString(sqlAllTablesExtraUpdate), 0, &id, 1);
    }
    trace.info(sExecutingPurge);
    m_sync.dummyPurge = facade->execute((CMediaDMSListener *)m_20, CHBString(sqlAllTablesExtraDummyPurge), 0, 0, 1);
}
