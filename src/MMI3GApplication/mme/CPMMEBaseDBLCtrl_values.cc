/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec _ZN14CDmsStringListC1Ev=0x080642b0 _ZN17CDmsParameterListC1Ev=0x08787ffc _ZN14SDmsClientViewC1Ev=0x087d1e18 */
#include "CPMMEBaseDBLCtrl.h"

void traceNotice(CHBTrace *trace, const char *format, ...) __asm__("FUN_08079ae4");
extern const CHBTraceInfo traceValuesChanged __asm__("d_09cfa60c");
extern const char sIHBDmsClientViewNULL[] __asm__("s_09628ca0");
extern const char sCPMMEBaseDBLCtrlValuesChangedForMSelectFullPathLib[] __asm__("s_09628cbc");
extern const char sCPMMEBaseDBLCtrlValuesChangedForMSelectDetailInfo[] __asm__("s_09628cf4");
extern const char sCPMMEBaseDBLCtrlValuesChangedForCandidatesAreFolderPathSkipFP[] __asm__("s_09628d2c");
extern const char sCPMMEBaseDBLCtrlValuesChangedForMSelectFirstFid[] __asm__("s_09628d88");
extern const char sCPMMEBaseDBLCtrlValuesChangedDmsClientViewInvalid[] __asm__("s_09628dbc");
extern const char sCPMMEBaseDBLCtrlValuesChangedForCountRequestSize[] __asm__("s_09628df4");
extern const char sCPMMEBaseDBLCtrlValuesChangedForSelectRequestEntries[] __asm__("s_09628e30");
extern const char sCPMMEBaseDBLCtrlValuesChangedForSkipFolderRequestEntriesFor[] __asm__("s_09628e84");
extern const char sPrevious[] __asm__("s_09628e70");
extern const char sNext[] __asm__("s_09628e7c");
extern const char sCPMMEBaseDBLCtrlValuesChangedForSkipFolderReturnedWithInsufficient[] __asm__("s_09628ed0");
extern const char sCPMMEBaseDBLCtrlValuesChangedForSkipFolderReturnedNewIdCurrentId[] __asm__("s_09628f44");
extern const char sCPMMEBaseDBLCtrlValuesChangedNewEntryInvalidSkipTo[] __asm__("s_09628f98");
extern const char sCPMMEBaseDBLCtrlValuesChangedNewAndCurrentIdenticalSkip[] __asm__("s_09629000");
extern const char sCPMMEBaseDBLCtrlValuesChangedNewEntryWouldBe[] __asm__("s_09629070");
extern const char sCPMMEBaseDBLCtrlValuesChangedUncaughtTheSelectResult0xSize[] __asm__("s_096290ac");

void CPMMEBaseDBLCtrl::valuesChanged(CMediaResultSet *result)
{
    CHBTrace trace(&traceValuesChanged);
    if (result == 0) {
        trace.warning(sIHBDmsClientViewNULL);
        return;
    }
    if (m_fullPathLibQuery == result) {
        trace.info(sCPMMEBaseDBLCtrlValuesChangedForMSelectFullPathLib);
        vcSelectFullPathLib();
        return;
    }
    if (m_detailInfoQuery == result) {
        trace.info(sCPMMEBaseDBLCtrlValuesChangedForMSelectDetailInfo);
        vcSelectDetailInfo(m_detailInfoQuery);
        return;
    }
    if (m_folderPathQuery == result || m_skipFolderPathQuery == result || m_firstFidPathQuery == result) {
        trace.info(sCPMMEBaseDBLCtrlValuesChangedForCandidatesAreFolderPathSkipFP, result,
                   m_folderPathQuery, m_skipFolderPathQuery, m_firstFidPathQuery);
        vcSelectFolderPath(result);
        return;
    }
    if (m_firstFidQuery == result) {
        trace.info(sCPMMEBaseDBLCtrlValuesChangedForMSelectFirstFid);
        vcSelectFirstFid(result);
        releaseQuery(m_firstFidQuery);
        return;
    }
    SDmsClientView &view = m_views.find(result);
    if (!view.isValid()) {
        trace.warning(sCPMMEBaseDBLCtrlValuesChangedDmsClientViewInvalid);
        return;
    }
    if (result == view.countResult) {
        CMediaRow row;
        result->row(0, row);
        m_listener->onEntryCount(row.get(0).toUInt());
        if (trace.isEnabled(64))
            trace.debug(sCPMMEBaseDBLCtrlValuesChangedForCountRequestSize, row.get(0).toUInt());
        return;
    }
    if (result == view.selectResult) {
        if (trace.isEnabled(64))
            trace.debug(sCPMMEBaseDBLCtrlValuesChangedForSelectRequestEntries, result->rowCount());
        vcSelectList(result, view);
        return;
    }
    if (result == view.previousFolderResult || result == view.nextFolderResult) {
        if (trace.isEnabled(64))
            trace.debug(sCPMMEBaseDBLCtrlValuesChangedForSkipFolderRequestEntriesFor, result->rowCount(),
                        result == view.previousFolderResult ? sPrevious : sNext);
        CHBVariant64 value;
        if (result->rowCount() == 0) {
            trace.warning(sCPMMEBaseDBLCtrlValuesChangedForSkipFolderReturnedWithInsufficient);
            skipRootFolder(view.rootView, result == view.previousFolderResult);
            return;
        }
        CMediaRow row;
        result->row(0, row);
        long long newId = row.get(0).toUInt64();
        long long currentId = row.get(1).toUInt64();
        int rootView = row.get(2).toInt();
        trace.warning(sCPMMEBaseDBLCtrlValuesChangedForSkipFolderReturnedNewIdCurrentId, newId, currentId);
        if (newId <= 0) {
            trace.warning(sCPMMEBaseDBLCtrlValuesChangedNewEntryInvalidSkipTo);
            skipRootFolder(rootView, result == view.previousFolderResult);
            return;
        }
        if (newId == currentId) {
            trace.warning(sCPMMEBaseDBLCtrlValuesChangedNewAndCurrentIdenticalSkip);
            skipRootFolder(rootView, result == view.previousFolderResult);
            return;
        }
        trace.info(sCPMMEBaseDBLCtrlValuesChangedNewEntryWouldBe, newId);
        getFolderPathFromEntryId(newId, m_skipFolderPathQuery, rootView);
        return;
    }
    if (trace.isEnabled(32))
        traceNotice(&trace, sCPMMEBaseDBLCtrlValuesChangedUncaughtTheSelectResult0xSize, result, result->rowCount());
}
