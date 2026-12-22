/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CPMMEFolderSelectsC2ERK9CHBStringS2_=0x087d6740 _ZN12CFakeQueriesC1EP22CPMMEFolderSelectsFakeP17CMediaQueryFacade=0x087d9478 memset=0x0804b7cc _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN15CMediaSourceKeyC1Ev=0x091825b2 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN22CPMMEFolderSelectsFakeC1EP20CMediaFolderListeneriRK9CHBStringS4_=0x087da1cc _ZTV22CPMMEFolderSelectsFake=0x0962b1f8 _ZN18SPlaylistFakeQueryC1ERKP15CMediaResultSetRK11SQueryValue=0x087d7b64 _ZN18SPlaylistFakeQueryD1Ev=0x087d7b84 _ZN10SFakeQueryC1ERKP15CMediaResultSetRK11SQueryValue=0x087d928c _ZN10SFakeQueryD1Ev=0x087d92ac */
#include "CPMMEFolderSelectsFake.h"

extern const CHBString tableFtypes __asm__("d_09d76a90");
int findTable(const CHBString &table, const CHBString &name) __asm__("FUN_080af8b8");
int openDMSFacade(const CHBString &name) __asm__("FUN_08f5b488");
int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");
int folderTypeFromFtype(int ftype) __asm__("FUN_0879ce60");
extern const FakeHandler handlerVcGetAllFtypes __asm__("d_0962b3b4");
extern const FakeHandler handlerVcRootFolderForFake __asm__("d_0962b3d0");
extern const CHBTraceInfo traceFakeQueryReleaseAll __asm__("d_09cfa898");
extern const CHBTraceInfo traceVcRootFolderForFake __asm__("d_09cfa82c");
extern const CHBTraceInfo traceSelectGetAllFtypes __asm__("d_09cfa7fc");
extern const CHBTraceInfo traceSelectRootFolderForFake __asm__("d_09cfa820");
extern const CHBTraceInfo traceFakeOnTableChanged __asm__("d_09cfa808");
extern const CHBTraceInfo traceFakeSyncState __asm__("d_09cfa814");
extern const CHBTraceInfo traceVcGetAllFtypes __asm__("d_09cfa838");
extern const char sMSelectRootFolderForFake[] __asm__("s_0962b2a0");
extern const char sEmpty[] __asm__("s_0962b2bc");
extern const char sFolderid[] __asm__("s_0962b2c0");
extern const char sFCGetAllFtypes[] __asm__("s_0962b3a4");
extern const char sFCGetRootFolder[] __asm__("s_0962b3bc");
extern const char sFilterCriteriaMusic[] __asm__("s_0962b3d8");
extern const char sAudio[] __asm__("s_0962b3f0");
extern const char sFilterCriteriaVideos[] __asm__("s_0962b3f8");
extern const char sVideo[] __asm__("s_0962b410");
extern const char sFilterCriteriaPictures[] __asm__("s_0962b418");
extern const char sImage[] __asm__("s_0962b430");
extern const char sNoFtypesPressentOnThisMedia[] __asm__("s_0962b438");
extern const char sMme[] __asm__("s_0962b280");

int CFakeQueryMap::find(CMediaResultSet *const &query) const
{
    return find(SFakeQuery(query, SQueryValue()));
}

void CFakeQueries::releaseAll()
{
    CHBTrace trace(&traceFakeQueryReleaseAll);
    for (int i = 0; i < m_queries.size(); i++) {
        if (m_queries.at(i) != 0)
            m_queries.at(i)->release();
    }
    m_queries.clear();
    if (m_facade != 0) {
        m_facade->removeListener(0, 0);
        m_facade = 0;
    }
}

CPMMEFolderSelectsFake::CPMMEFolderSelectsFake(CMediaFolderListener *listener, int b, const CHBString &trackTable,
    const CHBString &folderTable)
    : CPMMEFolderSelects(trackTable, folderTable), m_mediaId(0), m_state(0), m_listener(listener), m_88(b), m_facade(0),
      m_queries(self(), 0), m_ftypesQuery(0), m_folders(0), m_folderCount(0)
{
    m_folders.clear();
}

void CPMMEFolderSelectsFake::notifyFolderCount()
{
    int count = m_folderCount;
    if (count > 0 || m_state > 0)
        m_listener->onFolderCount(m_mediaId, count);
}

void CPMMEFolderSelectsFake::vcRootFolderForFake(int key, CMediaResultSet *result)
{
    CHBTrace trace(&traceVcRootFolderForFake);
    trace.info(sMSelectRootFolderForFake);
    if (result->rowCount() != 0) {
        CMediaRow row;
        CHBVariant64 value;
        CHBString name(sEmpty);
        result->row(0, row);
        value = row.get(0);
        long long id = value.toInt64();
        trace.info(sFolderid, id);
        value = row.get(1);
        name = value.toString();
        for (int i = 0; i < m_folders.size(); i++)
            m_folders[i].id = id;
    }
    notifyFolderCount();
}

void CPMMEFolderSelectsFake::selectGetAllFtypes()
{
    CHBTrace trace(&traceSelectGetAllFtypes);
    CHBString sql(sFCGetAllFtypes);
    CHBVariant64 mediaId(m_source.mediaId);
    m_ftypesQuery = m_queries.select(handlerVcGetAllFtypes, 1, -1, sql, 0, -1, 0, 0, &mediaId, -1);
}

void CPMMEFolderSelectsFake::selectRootFolderForFake()
{
    CHBTrace trace(&traceSelectRootFolderForFake);
    CHBVariant64 mediaId(m_source.mediaId);
    CHBString sql(sFCGetRootFolder);
    m_rootFolderQuery = m_queries.select(handlerVcRootFolderForFake, 2, -1, sql, 0, -1, 0, 0, &mediaId, -1);
}

int CPMMEFolderSelectsFake::onTableChanged(const CHBString &table)
{
    CHBTrace trace(&traceFakeOnTableChanged);
    if (findTable(table, tableFtypes) != -1 && m_mediaId != 0 && m_state == 0)
        selectGetAllFtypes();
    return 1;
}

void CPMMEFolderSelectsFake::syncState(const unsigned long long &state)
{
    CHBTrace trace(&traceFakeSyncState);
    if (m_state != state) {
        m_state = state;
        selectGetAllFtypes();
    }
}

void CPMMEFolderSelectsFake::vcGetAllFtypes(int key, CMediaResultSet *result)
{
    CHBTrace trace(&traceVcGetAllFtypes);
    int count = result->rowCount();
    if (count > 0) {
        CMediaRow row;
        long long folder = 0;
        if (m_folders.size() > 0)
            folder = m_folders[0].id;
        m_folders.clear();
        for (int i = 0; i < count; i++) {
            CPlaylistEntry entry;
            int noFlags = 0;
            int known = 1;
            result->row(i, row);
            long long ftype = row.get(0).toInt64();
            entry.id = folder;
            entry.type = folderTypeFromFtype(ftypeFromId(int64(ftype)));
            entry.m_20 = noFlags;
            entry.flags = noFlags;
            switch (ftype) {
            case 1:
                entry.name = sFilterCriteriaMusic;
                entry.displayName = sFilterCriteriaMusic;
                entry.flags |= 16;
                trace.info(sAudio);
                break;
            case 2:
            case 3:
                entry.name = sFilterCriteriaVideos;
                entry.displayName = sFilterCriteriaVideos;
                entry.flags |= 16;
                trace.info(sVideo);
                break;
            case 4:
                entry.name = sFilterCriteriaPictures;
                entry.displayName = sFilterCriteriaPictures;
                entry.flags |= 16;
                trace.info(sImage);
                break;
            default:
                known = 0;
                break;
            }
            if (known)
                m_folders.append(entry);
        }
    } else {
        trace.info(sNoFtypesPressentOnThisMedia);
    }
    m_folderCount = m_folders.size();
    selectRootFolderForFake();
}

void CPMMEFolderSelectsFake::setMedia(int mediaId)
{
    if (mediaId != 0) {
        m_facade = openDMSFacade(CHBString(sMme));
        m_queries.setMediaPresent(1);
    } else {
        m_mediaId = 0;
        m_folderCount = 0;
        m_facade = 0;
        m_state = 0;
        m_queries.releaseAll();
        m_queries.setMediaPresent(0);
    }
}
