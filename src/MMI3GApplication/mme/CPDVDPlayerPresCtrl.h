#ifndef CPDVDPLAYERPRESCTRL_H
#define CPDVDPLAYERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

class CPDVDFolderCache {
public:
    void queryFolder(const CPFolderPath &path, const long long &entryID, int a) __asm__("FUN_087bad34");
    void setActive(const int &active) __asm__("FUN_087c2ccc");
    void setLastMode(const CLastMode &lastMode) __asm__("FUN_087b9818");

private:
    int m_0[(0x73c - 92) / 4];
};

enum EVideoStandard {
    VIDEO_STANDARD_NONE,
    VIDEO_STANDARD_PAL,
    VIDEO_STANDARD_PAL_WIDE,
    VIDEO_STANDARD_NTSC,
    VIDEO_STANDARD_NTSC_WIDE
};

struct SDVDVideoState {
    char m_0[40];
    int standard;
    CVideoInfo info;
};

class CPDVDPlayerPresCtrl : public C_095fb50c_0, public C_095fb50c_32 {
public:
    int playState() __asm__("FUN_0879089c");
    void onPlaybackState() __asm__("FUN_08790d50");
    void onVideoInfo() __asm__("FUN_0879118c");
    void onPlayEvent() __asm__("FUN_08791ac4");
    void onSubtitle() __asm__("FUN_08791c18");
    void onSubtitleList() __asm__("FUN_08791e28");
    void onFileChanged(const long long &fid) __asm__("FUN_087918e8");
    virtual void resetPlaybackMode() __asm__("FUN_087913cc");
    virtual void requestSetVideoFormat(const int &format) __asm__("FUN_0878ffa8");
    virtual void requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int autoPlay)
        __asm__("FUN_08791f50");
    virtual void setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                             const long long &contentType) __asm__("FUN_08791250");

private:
    int m_36[14];
    CPDVDFolderCache m_folderCache;
    SDVDVideoState m_video;
    long long m_entryID;
    int m_784;
    long long m_stamp;
    unsigned long long m_readyEntryID;
    unsigned long long m_startPosition;
    int m_state;
    int m_timePos;
    int m_playmode;
    int m_7ac;
};

#endif
