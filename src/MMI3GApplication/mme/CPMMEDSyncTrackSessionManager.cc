/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20SPlaybackModeSessionC1Ev=0x087cf630 _ZN24CPlaybackModeSessionListC1Ev=0x087cf648 _ZN24CPlaybackModeSessionListD1Ev=0x087cf6a0 */
#include "CMMEDSyncAutoplay.h"

struct SPlaybackModeSession {
    SPlaybackModeSession();
    SPlaybackModeSession &operator=(const SPlaybackModeSession &session) __asm__("FUN_087cf668");

    int mode;
    int scope;
    int repeat;
    int m_12;
    CHBString sql;
};

class CPlaybackModeSessionList {
public:
    CPlaybackModeSessionList();
    ~CPlaybackModeSessionList();
    const SPlaybackModeSession &operator[](int i) const __asm__("FUN_087cf6fc");
    void append(const SPlaybackModeSession &session) __asm__("FUN_087cfaac");
    void clear() __asm__("FUN_087cf900");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

struct SPlaybackModeState {
    int m_0[4];
};

class CPlaybackModeList {
public:
    void resize(int count, const SPlaybackModeState &fill) __asm__("FUN_0878b524");
    void append(const SPlaybackModeSession &session) __asm__("FUN_0878b6c4");
};

enum EPlaybackScope {
    SCOPE_TRACK = 1,
    SCOPE_FOLDER,
    SCOPE_SUBFOLDERS,
    SCOPE_PLAYLIST
};

class CPMMEDSyncTrackSessionManager {
public:
    void getSessions(CPlaybackModeSessionList &sessions) __asm__("FUN_087cfac8");
    void getSQLTrackSession(CHBString &sql, const int &mode, const unsigned long long &entryID,
                            const unsigned long long &folderID, const CHBString &filter, int a,
                            const long long &mediumID) __asm__("FUN_087cfbd4");
    void getPlaybackModes(CPlaybackModeList &modes) __asm__("FUN_087cfda8");

private:
    const CPMMEDirectedSyncData *m_data;
};

void replaceArgument(const CHBString &argument, const CHBString &value, CHBString &sql) __asm__("FUN_0879cd70");
void *clearMemory(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");

extern const CHBTraceInfo traceSQLTrackSession __asm__("d_09cfa420");
extern const char sqlFolderTracks[] __asm__("s_09627070");
extern const char sqlPlaylistTracks[] __asm__("s_09627104");
extern const char sqlTrack[] __asm__("s_0962714c");
extern const char sGetTracksession[] __asm__("s_09627174");
extern const char sModeOutOfBounds[] __asm__("s_096271b8");
extern const char sEmpty[] __asm__("s_0962721c");
extern const char sSignedId[] __asm__("s_09627220");
extern const char sMediumArgument[] __asm__("s_09627228");
extern const char sUnsignedId[] __asm__("s_0962722c");
extern const char sFileArgument[] __asm__("s_09627234");
extern const char sFilterArgument[] __asm__("s_09627238");
extern const char sFolderArgument[] __asm__("s_0962723c");
extern const char sTracksessionQuery[] __asm__("s_09627240");

void CPMMEDSyncTrackSessionManager::getSessions(CPlaybackModeSessionList &sessions)
{
    int mode = 0;
    sessions.clear();
    SPlaybackModeSession session;
    session.m_12 = 1;
    session.repeat = 1;
    for (signed char i = 0; i < 2; i++) {
        session.mode = mode++;
        session.scope = SCOPE_FOLDER;
        session.sql = sqlFolderTracks;
        sessions.append(session);
        if (m_data->getDeviceType() != 1) {
            session.mode = mode++;
            session.scope = SCOPE_SUBFOLDERS;
            session.sql = sqlFolderTracks;
            sessions.append(session);
        }
        if (m_data->getDeviceType() == 2 && m_data->getMediaType() == 7) {
            session.mode = mode++;
            session.scope = SCOPE_PLAYLIST;
            session.sql = sqlPlaylistTracks;
            sessions.append(session);
        }
        if (m_data->getDeviceType() == 2 && session.repeat == 1) {
            session.mode = mode++;
            session.scope = SCOPE_TRACK;
            session.sql = sqlTrack;
            sessions.append(session);
        }
        session.repeat = 2;
    }
}

void CPMMEDSyncTrackSessionManager::getSQLTrackSession(CHBString &sql, const int &mode, const unsigned long long &entryID,
                                                       const unsigned long long &folderID, const CHBString &filter, int a,
                                                       const long long &mediumID)
{
    CHBTrace trace(&traceSQLTrackSession);
    CPlaybackModeSessionList sessions;
    getSessions(sessions);
    SPlaybackModeSession session;
    if (mode < sessions.size() && mode >= 0) {
        trace.info(sGetTracksession, mode);
        session = sessions[mode];
    } else {
        trace.error(sModeOutOfBounds, mode, sessions.size());
        session = sessions[0];
    }
    sql = session.sql;
    CHBString value(sEmpty);
    value.format(sSignedId, mediumID);
    replaceArgument(CHBString(sMediumArgument), value, sql);
    value.format(sUnsignedId, folderID);
    replaceArgument(CHBString(sFileArgument), value, sql);
    replaceArgument(CHBString(sFilterArgument), filter, sql);
    value.format(sUnsignedId, entryID);
    replaceArgument(CHBString(sFolderArgument), value, sql);
    if (trace.isEnabled(64))
        trace.debug(sTracksessionQuery, sql.c_str());
}

void CPMMEDSyncTrackSessionManager::getPlaybackModes(CPlaybackModeList &modes)
{
    CPlaybackModeSessionList sessions;
    getSessions(sessions);
    SPlaybackModeState fill;
    clearMemory(&fill, 0, sizeof(fill));
    modes.resize(0, fill);
    for (int i = 0; i < sessions.size(); i++)
        modes.append(sessions[i]);
}
