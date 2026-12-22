#ifndef CPIPODPLAYERPRESCTRL_H
#define CPIPODPLAYERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

int entryOffset(const unsigned long long &entryID) __asm__("FUN_0878bd78");

struct SMappedFolder {
    long long m_id;
    int m_sequence;
};

class CMappedFolderList {
public:
    SMappedFolder &operator[](int i) __asm__("FUN_0878bf84");
    int count() const { return m_count; }

private:
    int m_count;
};

class CPIPodFolderIDMapper {
public:
    void split(const long long &id, int &kind, int &folder, int &index) __asm__("FUN_0878bfbc");
    static void makeEntryID(unsigned long long &id, int offset, int folder, const char *name) __asm__("FUN_0878bc9c");
    static const unsigned long long &entryID(int offset, int folder, const char *name) __asm__("FUN_0878bd90");

private:
    int m_0;
    CMappedFolderList m_folders;
};

class CPIPodFolderSearchListener;

class CPIPodFolderSearch {
public:
    void reset() __asm__("FUN_087b5ba8");
    void abort() __asm__("FUN_087b6398");
    void start(const long long &mediumID, CPIPodFolderSearchListener *listener, const CPFolderPath &path,
               int previous) __asm__("FUN_087b67e4");
    const long long &mediumID() const __asm__("FUN_087841a4");

private:
    int m_0[(0x608 - 0x4f0) / 4];
};

class CPIPodDetailInfoCtrl {
public:
    void requestSetActiveMedia(const CLastMode &lastMode) __asm__("FUN_0878b76c");
    void requestPlaylistUpdate(int entryCount) __asm__("FUN_0878a6cc");
    const CHBString &deviceName() const __asm__("FUN_08784160");
    int startMode() const __asm__("FUN_08784174");
    CHBString query() const __asm__("FUN_0878a75c");
    void requestTrackInfo(const unsigned long long &id) __asm__("FUN_0878b0c8");
    CPIPodFolderIDMapper &mapper() __asm__("FUN_0878414c");
    CPIPodFolderIDMapper &playbackMapper() __asm__("FUN_08784138");
    int getTitleInfo(const unsigned long long &entryID, CHBString &title, CHBString &folderName) __asm__("FUN_0878a794");

private:
    int m_0[(0x468 - 56) / 4];
};

class CPIPodPlayerPresCtrl : public C_095fb50c_0, public C_095fb50c_32 {
public:
    virtual void requestSetEntry(const unsigned long long &entryID, const int &timePos) __asm__("FUN_08786ac0");
    virtual void requestSkip(const int &mode) __asm__("FUN_08785a04");
    virtual void requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode,
                                       int autoPlay) __asm__("FUN_087844cc");
    void handlePlaybackUpdate(const CMmePlaybackUpdate &update) __asm__("FUN_08786274");

private:
    int playbackState() __asm__("FUN_0878494c");
    void setPlaybackOffset(int offset) __asm__("FUN_08785010");
    void skipFolder(int stop, int previous) __asm__("FUN_087857e8");
    void getPlayedEntry(const CPlayerTrackPosition &position, unsigned long long &entryID) __asm__("FUN_087851c0");
    void playNextFolder() __asm__("FUN_08785e94");
    void setDeviceReady(const long long &entryID, int flags, const CHBString &fileName, const CPFolderPath &path,
                        const long long &entryCount) __asm__("FUN_0878682c");
    void findNextFolder(int previous) __asm__("FUN_08784b88");
    void updatePlaybackMode() __asm__("FUN_08785454");
    void onPositionUpdate(const CMmePlaybackUpdate &update) __asm__("FUN_08785260");
    void onStopped() __asm__("FUN_087861ec");
    void setPlayPosition(const unsigned long long &id) __asm__("FUN_08784848");
    void getFileName(const unsigned long long &entryID, const CHBString &prefix, CHBString &name) __asm__("FUN_0878434c");
    void setPlaybackFolder(const CPFolderPath &path, int playmode) __asm__("FUN_08785dd8");
    int isShuffleRestart() __asm__("FUN_08785130");
    int isMixedMode() __asm__("FUN_087857ac");

    CPIPodFolderSearchListener *searchListener() { return reinterpret_cast<CPIPodFolderSearchListener *>(&m_48); }

    int m_36[3];
    int m_48;
    int m_52;
    CPIPodDetailInfoCtrl m_iPod;
    unsigned long long m_entryID;
    int m_position;
    int m_isSkipping;
    CPFolderPath m_playbackFolder;
    CHBString m_fileName;
    CHBString m_folderName;
    int m_entryCount;
    int m_4ac;
    int m_4b0;
    int m_isShufflePending;
    int m_detailInfoState;
    CPFolderPath m_nextFolder;
    int m_nextEntryCount;
    int m_nextOffset;
    int m_folderSkipState;
    CPIPodFolderSearch m_folderSearch;
    int m_pendingOffset;
    int m_isSkipPending;
    int m_skipBuffer;
};

#endif
