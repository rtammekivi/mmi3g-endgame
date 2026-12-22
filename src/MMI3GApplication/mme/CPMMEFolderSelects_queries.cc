/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEFolderSelects.h"

extern const CHBTraceInfo tracePlaylistDataCountFolders __asm__("d_09cfa6f4");
extern const CHBTraceInfo tracePlaylistDataCountTracks __asm__("d_09cfa700");
extern const CHBTraceInfo tracePlaylistListCountTracks __asm__("d_09cfa754");
extern const CHBTraceInfo tracePlaylistListCountFolders __asm__("d_09cfa748");
extern const CHBTraceInfo tracePlaylistListFoldersInFolder __asm__("d_09cfa73c");
extern const CHBTraceInfo traceContentFoldersInFolder __asm__("d_09cfa8d4");
extern const CHBTraceInfo traceNormalFoldersInFolder __asm__("d_09cfa928");
extern const CHBTraceInfo traceNormalCountTracks __asm__("d_09cfa940");
extern const CHBTraceInfo traceContentCountFolders __asm__("d_09cfa8e0");
extern const CHBTraceInfo traceContentCountTracks __asm__("d_09cfa8ec");
extern const CHBTraceInfo traceNormalCountFolders __asm__("d_09cfa934");
extern const char sEmpty[] __asm__("s_0962a2b4");
extern const char sNoFoldersInFolder[] __asm__("s_0962a2b8");
extern const char sSelectCountPlidFromPlaylistsWhereMsid[] __asm__("s_0962a2d0");
extern const char sMDMSFacadeWas0[] __asm__("s_0962a300");
extern const char sFolderpathSizeOrMediaIDWas0[] __asm__("s_0962a314");
extern const char sFCGetCountTracksInPlaylist[] __asm__("s_0962a380");
extern const char sFolderpathSizeWas0[] __asm__("s_0962a39c");
extern const char sSelectCountPlidFromPlaylistsWhereMsid2[] __asm__("s_0962a7a8");
extern const char sFolderpathSizeWas1[] __asm__("s_0962a7d8");
extern const char sEmpty2[] __asm__("s_0962a7f0");
extern const char sFCGetCountPlaylists[] __asm__("s_0962a7f4");
extern const char sMDMSFacadeWas1[] __asm__("s_0962a80c");
extern const char sFolderpathSizeOrMediaIDWas1[] __asm__("s_0962a820");
extern const char sUsingFCGetPlaylistsInFolderWindow[] __asm__("s_0962a844");
extern const char sFCGetPlaylistsInFolderWindowReplace[] __asm__("s_0962a86c");
extern const char sUsingFCGetFoldersInFolderWindowReplace[] __asm__("s_0962ba08");
extern const char sFCGetFoldersInFolderWindowReplace[] __asm__("s_0962ba34");
extern const char sMDMSFacadeWas2[] __asm__("s_0962ba5c");
extern const char sUsingFCGetFoldersInFolderWindowReplace2[] __asm__("s_0962be34");
extern const char sFCGetFoldersInFolderWindowReplace2[] __asm__("s_0962be60");
extern const char sMDMSFacadeWas3[] __asm__("s_0962be88");
extern const char sEmpty3[] __asm__("s_0962be9c");
extern const char sFCGetCountTracksInFolder[] __asm__("s_0962bea0");
extern const char sFolderpathSizeWas2[] __asm__("s_0962bebc");
extern const char sEmpty4[] __asm__("s_0962bb94");
extern const char sFCGetCountFoldersInFolder[] __asm__("s_0962bb98");
extern const char sFolderpathSizeOrMediaIDWas2[] __asm__("s_0962bbb4");
extern const char sFCGetCountTracksInFolderContentFilter[] __asm__("s_0962bbd8");
extern const char sFolderpathSizeWas3[] __asm__("s_0962bb7c");
extern const char sFCGetCountFoldersInFolder2[] __asm__("s_0962bfa0");
extern const char sFolderpathSizeOrMediaIDWas3[] __asm__("s_0962bfbc");

CMediaResultSet *CPMMEFolderSelectsPlaylistData::selectCountFolders()
{
    CMediaResultSet *query = 0;
    CHBTrace trace(&tracePlaylistDataCountFolders);
    CHBString sql(sEmpty);
    CHBVariantListBuilder arguments(2, 2);
    if (m_folderPath.size() > 0 && m_source.mediaId != 0) {
        trace.info(sNoFoldersInFolder);
        sql = sSelectCountPlidFromPlaylistsWhereMsid;
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, 0, -1);
        else
            trace.error(sMDMSFacadeWas0);
    } else {
        trace.error(sFolderpathSizeOrMediaIDWas0);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsPlaylistData::selectCountTracks()
{
    CMediaResultSet *query = 0;
    CHBTrace trace(&tracePlaylistDataCountTracks);
    if (m_folderPath.size() > 0) {
        if (m_folderPath.last().id != 0) {
            CHBVariant64 folder(m_folderPath.last().id);
            CHBString sql(sEmpty);
            trace.info(sFCGetCountTracksInPlaylist);
            sql = sFCGetCountTracksInPlaylist;
            if (m_dms != 0)
                query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, &folder, -1);
        }
    } else {
        trace.error(sFolderpathSizeWas0);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsPlaylistList::selectCountTracks()
{
    CMediaResultSet *query = 0;
    CHBTrace trace(&tracePlaylistListCountTracks);
    if (m_folderPath.size() > 0) {
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, CHBString(sSelectCountPlidFromPlaylistsWhereMsid2), 0, -1,
                                       0, 0, 0, -1);
    } else {
        trace.error(sFolderpathSizeWas1);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsPlaylistList::selectCountFolders()
{
    CHBTrace trace(&tracePlaylistListCountFolders);
    CHBString sql(sEmpty2);
    CHBVariantListBuilder arguments(2, 2);
    CMediaResultSet *query = 0;
    if (m_folderPath.size() > 0 && m_source.mediaId != 0) {
        trace.info(sFCGetCountPlaylists);
        CHBVariant64 media(m_source.mediaId);
        sql = sFCGetCountPlaylists;
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, &media, -1);
        else
            trace.error(sMDMSFacadeWas1);
    } else {
        trace.error(sFolderpathSizeOrMediaIDWas1);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsPlaylistList::selectFoldersInFolder(const int &start, const int &count)
{
    CHBTrace trace(&tracePlaylistListFoldersInFolder);
    trace.info(sUsingFCGetPlaylistsInFolderWindow);
    CHBString sql(sFCGetPlaylistsInFolderWindowReplace);
    CMediaResultSet *query = 0;
    if (m_dms != 0) {
        CHBVariant64 window(m_folderTable, 0);
        query = m_dms->selectQuery(m_listener, sql, start, count, 0, 0, &window, -1);
    } else {
        trace.error(sMDMSFacadeWas1);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsContent::selectFoldersInFolder(const int &start, const int &count)
{
    CHBTrace trace(&traceContentFoldersInFolder);
    trace.info(sUsingFCGetFoldersInFolderWindowReplace);
    CHBVariant64 window(m_folderTable, 0);
    CHBString sql(sFCGetFoldersInFolderWindowReplace);
    CMediaResultSet *query = 0;
    if (m_dms != 0)
        query = m_dms->selectQuery(m_listener, sql, start, count, 0, 0, &window, -1);
    else
        trace.error(sMDMSFacadeWas2);
    return query;
}

CMediaResultSet *CPMMEFolderSelectsNormal::selectFoldersInFolder(const int &start, const int &count)
{
    CHBTrace trace(&traceNormalFoldersInFolder);
    trace.info(sUsingFCGetFoldersInFolderWindowReplace2);
    CHBVariant64 window(m_folderTable, 0);
    CHBString sql(sFCGetFoldersInFolderWindowReplace2);
    CMediaResultSet *query = 0;
    if (m_dms != 0)
        query = m_dms->selectQuery(m_listener, sql, start, count, 0, 0, &window, -1);
    else
        trace.error(sMDMSFacadeWas3);
    return query;
}

CMediaResultSet *CPMMEFolderSelectsNormal::selectCountTracks()
{
    CMediaResultSet *query = 0;
    CHBTrace trace(&traceNormalCountTracks);
    if (m_folderPath.size() > 0) {
        CHBVariant64 folder(m_folderPath.last().id);
        CHBString sql(sEmpty3);
        trace.info(sFCGetCountTracksInFolder);
        sql = sFCGetCountTracksInFolder;
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, &folder, -1);
    } else {
        trace.error(sFolderpathSizeWas2);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsContent::selectCountFolders()
{
    CHBTrace trace(&traceContentCountFolders);
    CMediaResultSet *query = 0;
    CHBString sql(sEmpty4);
    CHBVariant64 arguments;
    CHBVariantListBuilder builder(2, 2);
    if (m_folderPath.size() > 0 && m_source.mediaId != 0) {
        trace.info(sFCGetCountFoldersInFolder);
        builder.append(CHBVariant64(m_folderPath.last().id));
        builder.append(CHBVariant64(m_source.mediaId));
        arguments = CHBVariant64(builder.list());
        sql = sFCGetCountFoldersInFolder;
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, &arguments, -1);
        else
            trace.error(sMDMSFacadeWas2);
    } else {
        trace.error(sFolderpathSizeOrMediaIDWas2);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsContent::selectCountTracks()
{
    CMediaResultSet *query = 0;
    CHBTrace trace(&traceContentCountTracks);
    if (m_folderPath.size() > 0) {
        CHBVariantListBuilder builder(2, 2);
        builder.append(CHBVariant64(m_folderPath.last().id));
        builder.append(CHBVariant64(m_contentType));
        CHBVariant64 arguments(builder.list());
        CHBString sql(sEmpty4);
        trace.info(sFCGetCountTracksInFolderContentFilter);
        sql = sFCGetCountTracksInFolderContentFilter;
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, &arguments, -1);
    } else {
        trace.error(sFolderpathSizeWas3);
    }
    return query;
}

CMediaResultSet *CPMMEFolderSelectsNormal::selectCountFolders()
{
    CHBTrace trace(&traceNormalCountFolders);
    CMediaResultSet *query = 0;
    CHBString sql(sEmpty3);
    CHBVariant64 arguments;
    CHBVariantListBuilder builder(2, 2);
    if (m_folderPath.size() > 0 && m_source.mediaId != 0) {
        trace.info(sFCGetCountFoldersInFolder2);
        builder.append(CHBVariant64(m_folderPath.last().id));
        builder.append(CHBVariant64(m_source.mediaId));
        arguments = CHBVariant64(builder.list());
        sql = sFCGetCountFoldersInFolder2;
        if (m_dms != 0)
            query = m_dms->selectQuery(m_listener, sql, 0, -1, 0, 0, &arguments, -1);
        else
            trace.error(sMDMSFacadeWas3);
    } else {
        trace.error(sFolderpathSizeOrMediaIDWas3);
    }
    return query;
}
