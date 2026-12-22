/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CMediaQuery.h"

extern const CHBTraceInfo traceCheck4Updates __asm__("d_09cf98f4");
extern const char sUpdateForced[] __asm__("s_09607ff8");
extern const char sqlCheck4Updates[] __asm__("s_09608030");
extern const char sNoFacade[] __asm__("s_09608048");

class CPMMEPlayerDBLCtrl {
public:
    void check4Updates() __asm__("FUN_087ad0e8");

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
        int m_16[4];
        CMediaResultSet *query;
    } m_sync;
};

void CPMMEPlayerDBLCtrl::check4Updates()
{
    CHBTrace trace(&traceCheck4Updates);
    SSync &sync = m_sync;
    int forced = sync.isUpdateForced;
    if (forced) {
        trace.info(sUpdateForced);
        sync.isUpdateNeeded = 1;
    } else if (m_dmsFacade) {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_mediumID));
        builder.append(CHBVariant64(m_mediumID));
        CHBVariant64 arguments(builder.list());
        sync.query = m_dmsFacade->selectQuery((CMediaDMSListener *)m_20, CHBString(sqlCheck4Updates), 0, -1, 0, 0, &arguments, -1);
    } else {
        trace.warning(sNoFacade, m_mode);
    }
}
