/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceWaitForFid __asm__("d_09cf9f10");
extern const CHBTraceInfo traceFidByPath __asm__("d_09cf9e68");
extern const char sqlWaitForFid[] __asm__("s_09611a90");
extern const char sqlFidByPath[] __asm__("s_09611a38");
extern const FolderQueryHandler fidHandler __asm__("d_09611a1c");

void CPMMEPlayerFolderCtrl::waitForFid(const long long &fid)
{
    CHBTrace trace(&traceWaitForFid);
    CHBString sql(sqlWaitForFid);
    CHBVariantListBuilder builder(2, 2);
    builder.append(CHBVariant64(fid));
    builder.append(CHBVariant64(m_medium.m_0[2]));
    CHBVariant64 arguments(builder.list());
    m_modeCtrl.cancel(m_modeCtrl.m_waitQuery);
    m_modeCtrl.m_waitQuery = m_modeCtrl.select(fidHandler, 5, -1, sql, 0, -1, 0, 0, &arguments, -1);
}

void CPMMEPlayerFolderCtrl::requestFidByPath(const CHBString &folder, const CHBString &file)
{
    CHBTrace trace(&traceFidByPath);
    CHBVariantListBuilder builder(2, 2);
    builder.append(CHBVariant64(m_medium.m_0[2]));
    builder.append(CHBVariant64(folder, 0));
    builder.append(CHBVariant64(file, 0));
    CHBVariant64 arguments(builder.list());
    CHBString sql(sqlFidByPath);
    m_modeCtrl.cancel(m_modeCtrl.m_fidQuery);
    m_modeCtrl.m_fidQuery = m_modeCtrl.select(fidHandler, 4, -1, sql, 0, -1, 0, 0, &arguments, -1);
}
