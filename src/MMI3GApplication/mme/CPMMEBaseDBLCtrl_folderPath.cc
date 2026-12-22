/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec _ZN14CDmsStringListC1Ev=0x080642b0 _ZN17CDmsParameterListC1Ev=0x08787ffc _ZN14SDmsClientViewC1Ev=0x087d1e18 */
#include "CPMMEBaseDBLCtrl.h"

extern const CHBTraceInfo traceSelectFolderPath __asm__("d_09cfa504");
extern const char sVcGetFolderPathFromEntryIdClientViewPtrIsZero[] __asm__("s_09628504");
extern const char sVcGetFolderPathFromEntryIdToFewColumnsInRow[] __asm__("s_09628538");
extern const char sRoot[] __asm__("s_09628570");
extern const char sVcGetFolderPathFromEntryIdRootViewEntryIdSampleRateRa[] __asm__("s_09628578");
extern const char sVcGetFolderPathFromEntryIdAppendEntryId[] __asm__("s_096285d4");
extern const char sVcGetFolderPathFromEntryIdCallingSetPlaybackFolderPath[] __asm__("s_09628614");
extern const char sVcGetFolderPathFromEntryIdCallingSetFolderForSetTrack[] __asm__("s_09628650");
extern const char sEmpty[] __asm__("s_09627fa4");
extern const char sVcGetFolderPathFromEntryIdCallingSetDeviceIsReadyForPlayback[] __asm__("s_0962868c");

void CPMMEBaseDBLCtrl::vcSelectFolderPath(CMediaResultSet *result)
{
    CHBTrace trace(&traceSelectFolderPath);
    if (result == 0) {
        trace.warning(sVcGetFolderPathFromEntryIdClientViewPtrIsZero);
        return;
    }
    CFolderPath folderPath;
    folderPath.clear();
    CHBString filename;
    int rootView = 0;
    uint64 entryId = 0;
    uint64 sampleRate = 0;
    if (result->rowCount() != 0) {
        CMediaRow row;
        CHBString text;
        result->row(0, row);
        const CMediaRowValues &values = row.values();
        if (values.size() <= 4) {
            trace.warning(sVcGetFolderPathFromEntryIdToFewColumnsInRow, values.size());
            return;
        }
        CPlaylistEntry folder;
        unsigned column = 0;
        rootView = row.get(column++).toInt();
        text = row.get(column++).toString();
        entryId = row.get(column++).toUInt64();
        filename = row.get(column++).toString();
        filename.append(row.get(column++).toString());
        sampleRate = row.get(column++).toUInt64();
        folder.id = 1;
        folder.name = sRoot;
        folder.flags = 0;
        folder.type = 4;
        folderPath.append(folder);
        folder.id = rootView;
        folder.name = text;
        folder.flags = 16;
        folder.type = 4;
        folderPath.append(folder);
        if (trace.isEnabled(64))
            trace.debug(sVcGetFolderPathFromEntryIdRootViewEntryIdSampleRateRa, rootView, text.c_str(),
                        entryId, filename.c_str(), sampleRate, values.size());
        while (column < values.size()) {
            folder.id = row.get(column++).toUInt64();
            folder.name = row.get(column++).toString();
            folder.flags = 16;
            folder.type = 4;
            folderPath.append(folder);
            if (trace.isEnabled(64))
                trace.debug(sVcGetFolderPathFromEntryIdAppendEntryId, folder.id, folder.name.c_str(), column,
                            values.size());
        }
    }
    if (m_folderPathQuery == result) {
        trace.info(sVcGetFolderPathFromEntryIdCallingSetPlaybackFolderPath);
        m_listener->setPlaybackFolderPath(folderPath, filename, sampleRate, entryId, 0);
    } else if (m_skipFolderPathQuery == result) {
        trace.info(sVcGetFolderPathFromEntryIdCallingSetFolderForSetTrack);
        m_listener->setFolderForSetTrack(entryId, rootView, sEmpty, folderPath, 0);
    } else if (m_firstFidPathQuery == result) {
        trace.info(sVcGetFolderPathFromEntryIdCallingSetDeviceIsReadyForPlayback);
        m_listener->setDeviceIsReadyForPlayback(entryId, rootView, sEmpty, folderPath, 0);
    }
}
