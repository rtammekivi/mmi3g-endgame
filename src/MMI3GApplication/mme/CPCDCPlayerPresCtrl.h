#ifndef CPCDCPLAYERPRESCTRL_H
#define CPCDCPLAYERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

struct CPCDCMedium {
    char m_0[16];
    long long m_mediumID;
};

class CPCDCDirectedSync {
public:
    void setFolderForPlayMode(int &mode, const long long &folderID, const unsigned long long &entryID, int b, int c,
                              const long long &contentType, const CHBString &query) __asm__("FUN_08793cec");
    void setBrowseFolder(const CPFolderPath &path) __asm__("FUN_08793c3c");
    int getCachedFolder(const CPlayPosition &position, CPFolderPath &path, CHBString &folder, CHBString &file,
                        int &flags) __asm__("FUN_08795910");
    void setActiveMedia(const CLastMode &lastMode) __asm__("FUN_08796388");
    const CPCDCMedium &medium() const { return m_medium; }

private:
    char m_0[84];
    CPCDCMedium m_medium;
    char m_108[0x594 - 48 - 108];
};

class CPCDCPlayerPresCtrl : public C_095fb50c_0, public C_095fb50c_32 {
public:
    virtual void requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int autoPlay)
        __asm__("FUN_0879b854");
    virtual void setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &unused,
                                       const long long &entryID, int flags) __asm__("FUN_0879bda4");
    virtual void setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                             const long long &contentType) __asm__("FUN_0879ba04");
    void onFileChanged(const long long &fid) __asm__("FUN_0879c074");
    void testPlaybackMode() __asm__("FUN_0879bf88");
    void setPlaybackMode(const CPlaybackMode &mode) __asm__("FUN_0879b260");
    int mapPlaybackMode(int repeat, int mixMode, CPlaybackMode &mode) __asm__("FUN_0879b4c0");

private:
    int m_36[3];
    CPCDCDirectedSync m_sync;
    CMediumInfo m_lastMedium;
    CPlayPosition m_position;
    long long m_stamp;
    unsigned long long m_entryID;
    long long m_startPosition;
    int m_state;
    int m_timePos;
    int m_playmode;
    CHBString m_fileName;
    int m_contentFilter;
    int m_browseMode;
    int m_flags;
};

#endif
