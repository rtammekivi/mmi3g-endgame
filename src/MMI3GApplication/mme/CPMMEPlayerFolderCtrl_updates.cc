/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN17CPlaybackModeListC1Ev=0x08774138 _ZN17CPlaybackModeListD1Ev=0x08776de8 */
#include "CMediaQuery.h"

struct SPlaybackModeState {
    int m_0[4];
};

struct SFolderTracksession {
    int m_0;
    int scope;
    int mode;
    int m_12[4];
};

struct CFolderTracksessionList {
    int count;
    SFolderTracksession *data;
};

class CPlaybackModeList {
public:
    CPlaybackModeList();
    ~CPlaybackModeList();
    void resize(int count, const SPlaybackModeState &fill) __asm__("FUN_0878b524");
    void append(const SFolderTracksession &session) __asm__("FUN_0878b6c4");

private:
    int m_0[7];
};

class CFolderResponses {
public:
    virtual void responseSlot0();
    virtual void responseSlot1();
    virtual void responseSlot2();
    virtual void responseSlot3();
    virtual void responseSlot4();
    virtual void responseSlot5();
    virtual void updateFolderPath(const CFolderPath &path);
    virtual void updateListSize(unsigned size);
    virtual void responseSlot8();
    virtual void updatePlaybackModes(const CPlaybackModeList &modes);
    virtual void responseSlot10();
    virtual void responseSlot11();
    virtual void responseSlot12();
    virtual void responseSlot13();
    virtual void responseSlot14();
    virtual void responseSlot15();
    virtual void responseSlot16();
    virtual void updateRating(const unsigned long long &entryID, const int &rating);
    virtual void requestMetadata(unsigned event);
    virtual void responseSlot19();
    virtual void responseSlot20();
    virtual void updateFolder(const long long &entryID, const long long &folderID, const int &mode,
                              const CFolderPath &path, const long long &parentID);
};

class CFolderCtrlBase {
    int m_0;
};

class CMediaDMSListener {
    int m_0;
};

class CPMMEPlayerFolderCtrl : public CFolderCtrlBase, public CMediaDMSListener {
public:
    void updatePlaybackModes() __asm__("FUN_087bd01c");
    void setFolderTrackSize() __asm__("FUN_087ba254");
    void requestFolderForTrack(const long long &trackID) __asm__("FUN_087b9c50");
    void setRating(const unsigned long long &entryID, const int &rating) __asm__("FUN_087bdb48");

private:
    const char *folderName() const __asm__("FUN_087b7964");
    void traceEntry(const CPlaylistEntry &entry) __asm__("FUN_087b7c44");

    char m_8[0x310 - 8];
    int m_folderCount;
    int m_314;
    int m_playlistCount;
    char m_31c[0x35c - 0x31c];
    int m_trackCount;
    int m_unknownCount;
    char m_364[0x388 - 0x364];
    int m_syncPending;
    int m_lastSyncPending;
    char m_390[0x3a8 - 0x390];
    int m_fixedFolder;
    long long m_folderID;
    int m_folderMode;
    long long m_mediumID;
    char m_3c0[0x3ec - 0x3c0];
    unsigned m_sizeFlags;
    char m_3f0[0x408 - 0x3f0];
    CMediaDMSFacade *m_dmsFacade;
    CFolderResponses *m_responses;
    char m_410[0x41c - 0x410];
    CFolderPath m_path;
    char m_444[0x474 - 0x444];
    CMediaResultSet *m_folderQuery;
    char m_478[0x5e4 - 0x478];
    CFolderTracksessionList m_tracksessions;
};

void *clearMemory(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
const char *getScopeName(int scope) __asm__("FUN_09077c44");
const char *getModeName(int mode) __asm__("FUN_09077c18");

extern const CHBTraceInfo tracePlaybackModes __asm__("d_09cf9e44");
extern const CHBTraceInfo traceFolderTrackSize __asm__("d_09cfa048");
extern const CHBTraceInfo traceFolderForTrack __asm__("d_09cf9ff4");
extern const CHBTraceInfo traceSetRating __asm__("d_09cf9fb8");
extern const char sScopeMode[] __asm__("s_09611444");
extern const char sFolderTrackSize[] __asm__("s_09610a60");
extern const char sSyncedComplete[] __asm__("s_09610a84");
extern const char sNoFacade[] __asm__("s_096104e4");
extern const char sqlFolderForTrack[] __asm__("s_096108f8");
extern const char sFolderName[] __asm__("s_09610910");
extern const char sSettingRating[] __asm__("s_096114fc");
extern const char sqlUpdateRating[] __asm__("s_0961152c");

void CPMMEPlayerFolderCtrl::updatePlaybackModes()
{
    CHBTrace trace(&tracePlaybackModes);
    CPlaybackModeList modes;
    SPlaybackModeState fill;
    clearMemory(&fill, 0, sizeof(fill));
    modes.resize(0, fill);
    for (int i = 0; i < m_tracksessions.count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sScopeMode, getScopeName(m_tracksessions.data[i].scope),
                        getModeName(m_tracksessions.data[i].mode));
        modes.append(m_tracksessions.data[i]);
    }
    m_responses->updatePlaybackModes(modes);
}

void CPMMEPlayerFolderCtrl::setFolderTrackSize()
{
    CHBTrace trace(&traceFolderTrackSize);
    unsigned size = (m_unknownCount + m_trackCount + m_playlistCount + m_folderCount) | m_sizeFlags;
    trace.info(sFolderTrackSize, size);
    m_responses->updateFolderPath(m_path);
    for (int i = 0; i < m_path.size(); i++)
        traceEntry(m_path[i]);
    if (m_mediumID == 0 || (m_sizeFlags >> 30) & 1)
        m_responses->requestMetadata(0xc0000005);
    else
        trace.info(sSyncedComplete);
    m_responses->updateListSize(size);
    m_lastSyncPending = m_syncPending;
    if (!m_syncPending)
        m_sizeFlags = 0;
}

void CPMMEPlayerFolderCtrl::requestFolderForTrack(const long long &trackID)
{
    CHBTrace trace(&traceFolderForTrack);
    if (!m_folderQuery) {
        if (!m_fixedFolder) {
            if (m_dmsFacade) {
                CHBVariant64 arguments(trackID);
                CHBString sql(sqlFolderForTrack);
                m_folderQuery = m_dmsFacade->selectQuery(this, sql, 0, -1, 0, 0, &arguments, -1);
            } else {
                trace.error(sNoFacade);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(sFolderName, folderName());
            m_responses->updateFolder(trackID, m_folderID, m_folderMode, CFolderPath(0), 0);
        }
    }
}

void CPMMEPlayerFolderCtrl::setRating(const unsigned long long &entryID, const int &rating)
{
    CHBTrace trace(&traceSetRating);
    trace.info(sSettingRating, rating, entryID);
    if (m_dmsFacade) {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(rating));
        builder.append(CHBVariant64(entryID));
        CHBVariant64 arguments(builder.list());
        m_dmsFacade->execute(this, CHBString(sqlUpdateRating), 0, &arguments, 1);
    } else {
        trace.error(sNoFacade);
    }
    m_responses->updateRating(entryID, rating);
}
