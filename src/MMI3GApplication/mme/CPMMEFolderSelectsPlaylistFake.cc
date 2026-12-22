/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CPMMEFolderSelectsC2ERK9CHBStringS2_=0x087d6740 _ZN20CPlaylistFakeQueriesC1EP30CPMMEFolderSelectsPlaylistFakeP17CMediaQueryFacade=0x087d7e90 memset=0x0804b7cc _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN15CMediaSourceKeyC1Ev=0x091825b2 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN30CPMMEFolderSelectsPlaylistFakeC1EP20CMediaFolderListenerRK9CHBStringS4_=0x087d8a88 _ZTV30CPMMEFolderSelectsPlaylistFake=0x0962abbc _ZN18SPlaylistFakeQueryC1ERKP15CMediaResultSetRK11SQueryValue=0x087d7b64 _ZN18SPlaylistFakeQueryD1Ev=0x087d7b84 _ZN10SFakeQueryC1ERKP15CMediaResultSetRK11SQueryValue=0x087d928c _ZN10SFakeQueryD1Ev=0x087d92ac */
#include "CPMMEFolderSelectsFake.h"

extern const unsigned syncOptionPlaylists __asm__("d_09933954");
extern const CHBString tablePlaylists __asm__("d_09d76aac");
int findTable(const CHBString &table, const CHBString &name) __asm__("FUN_080af8b8");
extern const PlaylistFakeHandler handlerVcSelectIsPlaylist __asm__("d_0962adb4");
extern const CHBTraceInfo tracePlaylistFakeQueryRelease __asm__("d_09cfa7d8");
extern const CHBTraceInfo tracePlaylistFakeQueryReleaseAll __asm__("d_09cfa7cc");
extern const CHBTraceInfo traceVcSelectIsPlaylist __asm__("d_09cfa760");
extern const CHBTraceInfo traceSelectIsPlaylist __asm__("d_09cfa76c");
extern const char sTMMEQueryExecutorCannotReleaseInstanceNotOnThe[] __asm__("s_0962ac88");
extern const char sFilterCriteriaPlaylists[] __asm__("s_0962ac44");
extern const char sFCGetCountPlaylists[] __asm__("s_0962ad9c");

int CPlaylistFakeQueryMap::find(CMediaResultSet *const &query) const
{
    return find(SPlaylistFakeQuery(query, SQueryValue()));
}

void CPlaylistFakeQueries::release(CMediaResultSet *query)
{
    CHBTrace trace(&tracePlaylistFakeQueryRelease);
    int i = m_queries.find(ResultSetPointer(query));
    if (i >= 0 && i < m_queries.size()) {
        m_queries.at(i)->release();
        m_queries.removeAt(i);
    } else {
        trace.warning(sTMMEQueryExecutorCannotReleaseInstanceNotOnThe);
    }
}

void CPlaylistFakeQueries::releaseAll()
{
    CHBTrace trace(&tracePlaylistFakeQueryReleaseAll);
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

CPMMEFolderSelectsPlaylistFake::CPMMEFolderSelectsPlaylistFake(CMediaFolderListener *listener, const CHBString &trackTable,
    const CHBString &folderTable)
    : CPMMEFolderSelects(trackTable, folderTable), m_mediaId(0), m_state(0), m_listener(listener), m_hasFacade(0),
      m_queries(self(), 0), m_playlistQuery(0), m_folders(0)
{
    m_folders.clear();
}

void CPlaylistEntry::setPlaylists()
{
    name = sFilterCriteriaPlaylists;
    displayName = sFilterCriteriaPlaylists;
    id = 0;
    type = 6;
    m_20 = 0;
    flags = 16;
}

void CPMMEFolderSelectsPlaylistFake::notifyFolderCount()
{
    int count = m_folders.size();
    if ((count > 0 || m_state > 0) && m_mediaId != 0) {
        long long folders = count;
        m_listener->onFolderCount(m_mediaId, folders);
    }
}

void CPMMEFolderSelectsPlaylistFake::setPlaylistFolder(int isPlaylist)
{
    CPlaylistEntry entry;
    m_folders.clear();
    entry.setPlaylists();
    if (!isPlaylist)
        entry.flags |= 1;
    m_folders.append(entry);
    notifyFolderCount();
}

void CPMMEFolderSelectsPlaylistFake::vcSelectIsPlaylist(int key, CMediaResultSet *result)
{
    CHBTrace trace(&traceVcSelectIsPlaylist);
    if (result->rowCount() != 0) {
        int isPlaylist = 0;
        CMediaRow row;
        result->row(0, row);
        CHBVariant64 playlists(row.get(0));
        if (playlists.toInt64() != 0 && (m_state & syncOptionPlaylists) != 0)
            isPlaylist = 1;
        setPlaylistFolder(isPlaylist);
    }
}

void CPMMEFolderSelectsPlaylistFake::selectIsPlaylist()
{
    CHBTrace trace(&traceSelectIsPlaylist);
    CHBString sql(sFCGetCountPlaylists);
    CHBVariant64 mediaId(m_source.mediaId);
    if (m_playlistQuery != 0)
        m_queries.release(m_playlistQuery);
    m_playlistQuery = m_queries.select(handlerVcSelectIsPlaylist, 1, -1, sql, 0, -1, 0, 0,
                                       &mediaId, -1);
}

int CPMMEFolderSelectsPlaylistFake::setMediaId(const int &mediaId)
{
    m_mediaId = mediaId;
    if ((m_state & syncOptionPlaylists) != 0) {
        selectIsPlaylist();
        return 1;
    }
    setPlaylistFolder(0);
    return 1;
}

int CPMMEFolderSelectsPlaylistFake::onTableChanged(const CHBString &table)
{
    if (m_hasFacade != 0 && findTable(table, tablePlaylists) != -1)
        setMediaId(m_mediaId);
    return 1;
}

void CPMMEFolderSelectsPlaylistFake::syncState(const unsigned long long &state)
{
    unsigned long long value = state;
    if (value != m_state) {
        m_state = value;
        if (value > 0 && m_mediaId != 0)
            selectIsPlaylist();
    }
}
