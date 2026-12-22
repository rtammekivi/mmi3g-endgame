/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec _ZN14CDmsStringListC1Ev=0x080642b0 _ZN17CDmsParameterListC1Ev=0x08787ffc _ZN14SDmsClientViewC1Ev=0x087d1e18 */
#include "CPMMEBaseDBLCtrl.h"

extern const CHBTraceInfo traceGetFolderPathFromEntryId __asm__("d_09cfa564");
extern const CHBTraceInfo traceVcSelectFirstFid __asm__("d_09cfa4f8");
extern const CHBTraceInfo traceGetPlaybackFolderPath __asm__("d_09cfa588");
extern const CHBTraceInfo traceSetRating __asm__("d_09cfa5c4");
extern const CHBTraceInfo traceRequestFolderPath __asm__("d_09cfa5dc");
extern const CHBTraceInfo traceRequestList __asm__("d_09cfa5d0");
extern const CHBTraceInfo traceRequestDBLCtrl __asm__("d_09cfa558");
extern const CHBTraceInfo traceSkipFolder __asm__("d_09cfa618");
extern const char sEmpty[] __asm__("s_09627d5c");
extern const char sGetFolderPathFromEntryIdCallingWithEntryIdAndRootview[] __asm__("s_09628b60");
extern const char sGetFolderPathFromEntryIdMDMSFacadeInvalidForMode[] __asm__("s_09628bac");
extern const char sVcSelectFirstFidClientViewPtrIsZero[] __asm__("s_09628be8");
extern const char sVcSelectFirstFidFid0IstNotAValid[] __asm__("s_09628c10");
extern const char sVcSelectFirstFidFidRootView[] __asm__("s_09628c4c");
extern const char sGetPlaybackFolderPathForEntryID[] __asm__("s_09628c78");
extern const char sSettingRatingForEntry[] __asm__("s_096290f4");
extern const char sMDMSFacadeWas0[] __asm__("s_09627f5c");
extern const char sFCUpdateTrackRating[] __asm__("s_09629118");
extern const char sFolderpathSizeTheFolderPathBackEntryID[] __asm__("s_096291fc");
extern const char sRequestDBLCtrlReturnsAnErrorCanTHandle[] __asm__("s_09629234");
extern const char sCPMMEBaseDBLCtrlRequestListEntryIDModeContentTypeIndexCount[] __asm__("s_09629264");
extern const char sCPMMEBaseDBLCtrlRequestListDmsClientViewInvalid[] __asm__("s_096292bc");
extern const char sCPMMEBaseDBLCtrlRequestListSelectCommandParam[] __asm__("s_096292f0");
extern const char sCPMMEBaseDBLCtrlRequestListUsingSelectCommandForIndexCount[] __asm__("s_09629330");
extern const char sCPMMEBaseDBLCtrlRequestListMDMSFacadeWas0CanT[] __asm__("s_09629380");
extern const char sCPMMEBaseDBLCtrlRequestListReusingSelectCommandForTableSelectCommand[] __asm__("s_096293cc");
extern const char sDMSFacade0[] __asm__("s_09629130");
extern const char sViewMode[] __asm__("s_09629140");
extern const char sNoValidCtrlStructFoundBailingOut[] __asm__("s_09629150");
extern const char sDataAddFilter[] __asm__("s_09629178");
extern const char sCountCommandParam[] __asm__("s_09629194");
extern const char sUsingCountCommand[] __asm__("s_096291b4");
extern const char sReusingIndividualCountCommandForTable[] __asm__("s_096291cc");
extern const char sSkipFolderForEntryIdDir[] __asm__("s_09629444");
extern const char sPrev[] __asm__("s_0962943c");
extern const char sNext[] __asm__("s_09628e7c");
extern const char sEmpty2[] __asm__("s_09627fa4");
extern const char sSkipFolderSelectCommandParam[] __asm__("s_0962946c");

SDmsClientView::SDmsClientView()
    : viewId(0), m_8(0), rootView(0), m_16(0), parameterCount(0), m_24(sEmpty), m_28(sEmpty), m_32(sEmpty),
      countCommand(sEmpty), selectCommand(sEmpty), skipFolderCommand(sEmpty), m_48(sEmpty),
      folderPathCommand(sEmpty), table(sEmpty), m_60(sEmpty), pathResult(0), countResult(0), selectResult(0),
      previousFolderResult(0), nextFolderResult(0), m_84(0), m_164(0)
{
    m_88.clear();
    parameters.clear();
    folderPath.clear();
}

void CPMMEBaseDBLCtrl::getFolderPathFromEntryId(uint64 entryId, CMediaResultSet *&query, int rootView)
{
    CHBTrace trace(&traceGetFolderPathFromEntryId);
    if (rootView == 1)
        rootView = 3;
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64(entryId));
    builder.append(CHBVariant64(unsigned(rootView)));
    CHBVariant64 arguments(builder.list());
    CHBString sql(m_views.at(rootView).folderPathCommand);
    if (query != 0)
        releaseQuery(query);
    if (m_dms != 0) {
        if (trace.isEnabled(64))
            trace.debug(sGetFolderPathFromEntryIdCallingWithEntryIdAndRootview, sql.c_str(), entryId,
                        rootView);
        query = m_dms->selectQuery(this, sql, 0, -1, 0, 0, &arguments, -1);
    } else {
        trace.info(sGetFolderPathFromEntryIdMDMSFacadeInvalidForMode, m_isRecorder);
    }
}

void CPMMEBaseDBLCtrl::vcSelectFirstFid(CMediaResultSet *result)
{
    CHBTrace trace(&traceVcSelectFirstFid);
    if (result == 0) {
        trace.warning(sVcSelectFirstFidClientViewPtrIsZero);
        return;
    }
    CMediaRow row;
    CHBVariant64 value;
    uint64 folderId = 0;
    int rootView = 0;
    if (result->rowCount() != 0) {
        result->row(0, row);
        folderId = row.get(0).toUInt64();
        rootView = row.get(1).toInt();
    }
    if (folderId == 0) {
        trace.info(sVcSelectFirstFidFid0IstNotAValid);
        return;
    }
    trace.info(sVcSelectFirstFidFidRootView, folderId, rootView);
    getFolderPathFromEntryId(folderId, m_firstFidPathQuery, rootView);
}

void CPMMEBaseDBLCtrl::getPlaybackFolderPath(const uint64 &entryId)
{
    CHBTrace trace(&traceGetPlaybackFolderPath);
    trace.info(sGetPlaybackFolderPathForEntryID, entryId);
    m_playbackPathRequested = 1;
    SDmsClientView &view = m_views.at(m_rootMode);
    if (!view.isValid())
        return;
    getFolderPathFromEntryId(entryId, m_folderPathQuery, view.getRootView());
}

void CPMMEBaseDBLCtrl::setRating(const uint64 &entryId, const int &rating)
{
    CHBTrace trace(&traceSetRating);
    trace.info(sSettingRatingForEntry, rating, entryId);
    if (m_dms == 0) {
        trace.error(sMDMSFacadeWas0);
    } else {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(rating));
        builder.append(CHBVariant64(entryId));
        CHBVariant64 arguments(builder.list());
        m_dms->execute(this, CHBString(sFCUpdateTrackRating), 0, &arguments, 1);
    }
    m_listener->onRating(entryId, rating);
}

void CPMMEBaseDBLCtrl::requestFolderPath(const CFolderPath &folderPath)
{
    CHBTrace trace(&traceRequestFolderPath);
    if (trace.isEnabled(64))
        trace.debug(sFolderpathSizeTheFolderPathBackEntryID, folderPath.size(), folderPath.last().id);
    if (folderPath.size() == 0 || folderPath.last().type == 4 || folderPath.last().type == 6 ||
        folderPath.last().type == 7 || folderPath.last().type == 8 || folderPath.last().type == 9 ||
        folderPath.last().type == 11) {
        if (requestDBLCtrl(folderPath) != 0)
            trace.info(sRequestDBLCtrlReturnsAnErrorCanTHandle);
    }
    m_listener->onFolderPath(folderPath);
}

void CPMMEBaseDBLCtrl::requestList(const uint64 &entryId, const int &contentType, const int &index, const int &count)
{
    CHBTrace trace(&traceRequestList);
    int viewMode = m_viewMode;
    if (viewMode == 0)
        viewMode = 1;
    trace.info(sCPMMEBaseDBLCtrlRequestListEntryIDModeContentTypeIndexCount, entryId, viewMode,
               contentType, index, count);
    SDmsClientView &view = m_views.at(viewMode);
    if (!view.isValid()) {
        trace.warning(sCPMMEBaseDBLCtrlRequestListDmsClientViewInvalid);
        return;
    }
    int rows;
    if (entryId == 0)
        rows = count;
    else
        rows = count * 2;
    CHBVariantListBuilder builder(view.parameterCount + 2, 1);
    builder.append(CHBVariant64(entryId));
    builder.append(CHBVariant64(unsigned(rows > 1 ? rows / 2 - 1 : 0)));
    for (int i = 1; i <= view.parameterCount; i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPMMEBaseDBLCtrlRequestListSelectCommandParam, i,
                        view.parameters[view.parameters.size() - i]);
        builder.append(CHBVariant64(view.parameters[view.parameters.size() - i]));
    }
    CHBVariant64 arguments(builder.list());
    if (view.selectResult == 0) {
        if (m_dms != 0) {
            if (trace.isEnabled(64))
                trace.debug(sCPMMEBaseDBLCtrlRequestListUsingSelectCommandForIndexCount,
                            view.selectCommand.c_str(), index, rows);
            view.selectResult = m_dms->selectQuery(this, view.selectCommand, index, rows, 0, 4, &arguments, -1);
        } else {
            trace.error(sCPMMEBaseDBLCtrlRequestListMDMSFacadeWas0CanT);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPMMEBaseDBLCtrlRequestListReusingSelectCommandForTableSelectCommand,
                        view.table.c_str(), view.selectCommand.c_str(), index, rows);
        view.selectResult->requestRows(arguments, index, rows, -1);
    }
}

int CPMMEBaseDBLCtrl::requestDBLCtrl(const CFolderPath &folderPath)
{
    CHBTrace trace(&traceRequestDBLCtrl);
    if (m_dms == 0) {
        trace.info(sDMSFacade0);
        return -1;
    }
    int viewMode = viewModeOf(folderPath);
    trace.info(sViewMode, viewMode);
    m_viewMode = viewMode;
    SDmsClientView &view = m_views.at(viewMode);
    if (!view.isValid()) {
        trace.info(sNoValidCtrlStructFoundBailingOut);
        return -1;
    }
    view.parameters.clear();
    for (int i = 0; i < folderPath.size(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sDataAddFilter, i, folderPath[i].id);
        view.parameters.append(folderPath[i].id);
    }
    view.folderPath = folderPath;
    CHBVariantListBuilder builder(view.parameterCount, 1);
    if (view.parameterCount > 0) {
        for (int i = 1; i <= view.parameterCount; i++) {
            if (trace.isEnabled(8) && trace.isEnabled(64))
                trace.debug(sCountCommandParam, i, view.parameters[view.parameters.size() - i]);
            builder.append(CHBVariant64(view.parameters[view.parameters.size() - i]));
        }
    }
    CHBVariant64 arguments(builder.list());
    if (view.countResult == 0) {
        if (trace.isEnabled(8) && trace.isEnabled(64))
            trace.debug(sUsingCountCommand, view.countCommand.c_str());
        view.countResult = m_dms->selectQuery(this, view.countCommand, 0, -1, 0, 0, &arguments, -1);
    } else {
        if (trace.isEnabled(8) && trace.isEnabled(64))
            trace.debug(sReusingIndividualCountCommandForTable, view.table.c_str());
        view.countResult->reselect(arguments);
    }
    return 0;
}

void CPMMEBaseDBLCtrl::skipFolder(const CFolderPath &folderPath, const uint64 &entryId, int backwards)
{
    CHBTrace trace(&traceSkipFolder);
    trace.info(sSkipFolderForEntryIdDir, entryId, backwards ? sPrev : sNext);
    if (m_dms == 0) {
        trace.error(sMDMSFacadeWas0);
        return;
    }
    switch (folderPath.size()) {
    case 0:
    case 1:
        skipRootFolder(-1, backwards);
        break;
    case 2:
        skipRootFolder(folderPath[1].id, backwards);
        break;
    default:
        int rootView = folderPath[1].id;
        SDmsClientView &view = m_views.at(rootView);
        if (!view.isValid() || view.skipFolderCommand == CHBString(sEmpty2)) {
            skipRootFolder(rootView, backwards);
        } else {
            SDmsClientView &pathView = m_views.at(viewModeOf(folderPath));
            if (pathView.isValid()) {
                CHBVariantListBuilder builder(pathView.parameterCount + 2, 1);
                builder.append(CHBVariant64(entryId));
                builder.append(CHBVariant64(unsigned(rootView)));
                for (int i = 1; i <= pathView.parameterCount; i++) {
                    if (trace.isEnabled(64))
                        trace.debug(sSkipFolderSelectCommandParam, i,
                                    pathView.parameters[pathView.parameters.size() - i]);
                    builder.append(CHBVariant64(pathView.parameters[pathView.parameters.size() - i]));
                }
                CHBVariant64 arguments(builder.list());
                int start = backwards ? -1 : 1;
                CMediaResultSet *result = backwards ? view.previousFolderResult : view.nextFolderResult;
                if (result == 0) {
                    result = m_dms->selectQuery(this, view.skipFolderCommand, start, 1, 0, 4, &arguments, -1);
                    if (backwards)
                        view.previousFolderResult = result;
                    else
                        view.nextFolderResult = result;
                } else {
                    result->requestRows(arguments, start, 1, -1);
                }
            }
        }
        break;
    }
}
