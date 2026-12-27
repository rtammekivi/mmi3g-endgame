#ifndef CPIPODAUTOPLAY_H
#define CPIPODAUTOPLAY_H

#pragma interface

#include "CHBTrace.h"
#include "CIPodExplorer.h"
#include "CPMediaSubCtrl.h"

struct SAutoplayLevel {
    SAutoplayLevel();
    SAutoplayLevel(const SAutoplayLevel &level);
    SAutoplayLevel &operator=(const SAutoplayLevel &level) __asm__("FUN_0878c53c");
    const int &index() const { return m_index; }

    int m_offset;
    int m_childCount;
    int m_nextChild;
    int m_index;
    CPlaylistEntry m_entry;
};

class CAutoplayLevels {
public:
    CAutoplayLevels();
    SAutoplayLevel &operator[](int i) __asm__("FUN_0878c9b8");
    SAutoplayLevel &last() __asm__("FUN_0878c9f0");
    void clear() __asm__("FUN_0878d2dc");
    void removeLast() __asm__("FUN_0878c520");
    void append(const SAutoplayLevel &level) __asm__("FUN_0878dfe4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[13];
};

class CIPodAutoplayIDMapper {
public:
    const long long &rootID() const __asm__("FUN_08787e04");
    int sequenceNumber(const long long &id) __asm__("FUN_08788ef8");
    static void makeEntryID(long long &id, int offset, int folder, const char *name) __asm__("FUN_0878bc9c");
    static int entryOffset(const long long &id) __asm__("FUN_0878bd78");
    static void entryFileName(const long long &id, CHBString &name) __asm__("FUN_0878bdc0");
};

struct SAutoplayData {
    void setStatus(int status) __asm__("FUN_0878f2c8");
    void setLastMode(const CLastMode &lastMode) __asm__("FUN_0878b3ac");

    int m_0;
    int m_status;
    CLastMode m_lastMode;
    int m_session;
    CIPodAutoplayIDMapper m_mapper;
};

class CPIPodAutoplayObserver {
public:
    virtual void onAutoplayCompleted(int result, const CPlaylistEntry &entry, const CHBString &path,
                                     const CPlaylist &folders, int entryCount);
};

class CPIPodAutoplayStrategy;

typedef void (CPIPodAutoplayStrategy::*AutoplayHandler)();

class CAutoplayListener {
public:
    CAutoplayListener(CPIPodAutoplayStrategy *strategy, unsigned event, AutoplayHandler handler);

private:
    int m_0[8];
};

class CPIPodAutoplayStrategy {
public:
    CPIPodAutoplayStrategy(SAutoplayData *data, CIPodExplorer *explorer);
    virtual ~CPIPodAutoplayStrategy();
    int startAutoplay(CPIPodAutoplayObserver *observer, int isConsistencyChecked) __asm__("FUN_0878db00");
    void onStartOptimisticLastMode() __asm__("FUN_0878cdb4");
    void onGetPlaybackEntryTitleInfo() __asm__("FUN_0878ebe8");
    void onLastModeTitleInfo() __asm__("FUN_0878d510");
    void onLastModeStrategyStarted() __asm__("FUN_0878d950");
    void onLastModeFolderEntered() __asm__("FUN_0878d7a4");
    void onFolderInfo() __asm__("FUN_0878e000");
    void onFolderEntriesReceived() __asm__("FUN_0878e408");
    void onChildFolderEntered() __asm__("FUN_0878e7d8");
    void onMusicRootEntered() __asm__("FUN_0878e978");
    void onParentFolderEntered() __asm__("FUN_0878ca08");
    void onFirstTrackStrategyStarted() __asm__("FUN_0878eaf0");

private:
    void reset() __asm__("FUN_0878d318");
    void startLastMode() __asm__("FUN_0878c3f8");
    int isAborted() __asm__("FUN_0878c498");
    void abort() __asm__("FUN_0878c620");
    void enterFirstFolder() __asm__("FUN_0878d494");
    void startFirstTrack() __asm__("FUN_0878d704");
    void requestChildFolder() __asm__("FUN_0878e674");
    void noFilesFoundInFolder() __asm__("FUN_0878e218");
    void completedAutoplay(const CHBString &title) __asm__("FUN_0878cb54");
    void getPath(CHBString &path) __asm__("FUN_0878c954");

    CAutoplayListener m_folderEntriesListener;
    CAutoplayListener m_entriesListener;
    CAutoplayListener m_childListener;
    CAutoplayListener m_parentListener;
    CAutoplayListener m_firstTrackListener;
    CAutoplayListener m_lastModeSessionListener;
    CAutoplayListener m_lastModeFolderListener;
    CAutoplayListener m_lastModeListener;
    CAutoplayListener m_musicRootListener;
    CAutoplayListener m_lastModeTitleListener;
    CAutoplayListener m_optimisticListener;
    CAutoplayListener m_sessionListener;
    CIPodExplorer *m_explorer;
    CPIPodAutoplayObserver *m_observer;
    SAutoplayData *m_data;
    int m_state;
    CAutoplayLevels m_levels;
    int m_session;
};

CHBString readableName(const CHBString &name) __asm__("FUN_0878c570");
void getFolderPathName(const CPlaylist &path, CHBString &name) __asm__("FUN_087882e4");

#endif
