/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec _ZN14CDmsStringListC1Ev=0x080642b0 _ZN17CDmsParameterListC1Ev=0x08787ffc _ZN14SDmsClientViewC1Ev=0x087d1e18 */
#include "CPMMEBaseDBLCtrl.h"

int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");
void stripExtension(CHBString &name) __asm__("FUN_0879cec8");
extern const CHBTraceInfo traceSelectDetailInfo __asm__("d_09cfa51c");
extern const char sEmpty[] __asm__("s_09627fa4");
extern const char sCPMMEBaseDBLCtrlVcDetailInfoMSelectDetailInfo0[] __asm__("s_09628248");
extern const char sFmt[] __asm__("s_09628280");
extern const char sCPMMEBaseDBLCtrlVcDetailInfoFid[] __asm__("s_09628288");
extern const char sCPMMEBaseDBLCtrlVcDetailInfoNoDetailInfo[] __asm__("s_096282b0");

inline SDetailInfo::SDetailInfo()
{
    entryId = 0;
    name = sEmpty;
    type = 0;
    displayName = sEmpty;
    m_20 = 0;
    m_28 = 0;
    m_36 = sEmpty;
    m_40 = sEmpty;
    m_44 = sEmpty;
    m_48 = sEmpty;
    m_52 = sEmpty;
    m_56 = sEmpty;
    m_60 = sEmpty;
    m_64 = 0;
    m_72 = 0;
    m_80 = 0;
    m_88 = 0;
}

void CPMMEBaseDBLCtrl::vcSelectDetailInfo(CMediaResultSet *result)
{
    CHBTrace trace(&traceSelectDetailInfo);
    SDetailInfo detail;
    if (m_detailInfoQuery == 0) {
        trace.error(sCPMMEBaseDBLCtrlVcDetailInfoMSelectDetailInfo0);
    } else if (m_detailInfoQuery->rowCount() != 0) {
        CMediaRow row;
        m_detailInfoQuery->row(0, row);
        detail.entryId = row.get(0).toUInt64();
        detail.name = row.get(1).toString();
        stripExtension(detail.name);
        detail.displayName = row.get(2).toString();
        detail.m_20 = row.get(3).toUInt64();
        detail.m_36 = row.get(4).toString();
        detail.m_40 = row.get(5).toString();
        detail.m_44 = row.get(6).toString();
        detail.m_48 = row.get(7).toString();
        detail.m_56.format(sFmt, row.get(8).toUInt64());
        detail.m_64 = row.get(9).toUInt64();
        detail.m_72 = row.get(10).toUInt64();
        detail.m_88 = row.get(11).toInt();
        detail.m_80 = row.get(12).toUInt64();
        detail.m_60 = row.get(13).toString();
        detail.type = ftypeFromId(row.get(14).toUInt64());
        trace.info(sCPMMEBaseDBLCtrlVcDetailInfoFid, detail.entryId);
    } else {
        trace.warning(sCPMMEBaseDBLCtrlVcDetailInfoNoDetailInfo);
    }
    m_listener->onDetailInfo(detail);
}
