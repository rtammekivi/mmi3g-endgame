#ifndef CPMEDIAPLAYERPRESCTRLDEFAULTIMPL_H
#define CPMEDIAPLAYERPRESCTRLDEFAULTIMPL_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CGMmeDvdImpl.h"
#include "CMediumInfo.h"
#include "CPMMETracksessionManager.h"
#include "CPMediaSubCtrl.h"

class CDMSFacade;

class CPlayPosition {
public:
    CPlayPosition();
    CPlayPosition(const CPlayPosition &position);
    ~CPlayPosition();
    CPlayPosition &operator=(const CPlayPosition &position) __asm__("FUN_0918253e");

    unsigned long long m_id;
    int m_time;
};

struct CPFolderPathEntry {
    CPFolderPathEntry &operator=(const CPFolderPathEntry &entry) __asm__("FUN_087740e0");
    const int &contentType() const { return m_contentType; }
    const int &length() const { return m_length; }
    const int &flags() const { return m_flags; }

    long long m_id;
    CHBString m_name;
    CHBString m_title;
    int m_contentType;
    int m_length;
    int m_flags;
};

class CPFolderPath {
public:
    CPFolderPath();
    ~CPFolderPath();
    CPFolderPath &operator=(const CPFolderPath &path) __asm__("FUN_08780c34");
    CPFolderPathEntry &operator[](int i) __asm__("FUN_0877793c");
    CPFolderPathEntry &last() __asm__("FUN_087851a8");
    const CPFolderPathEntry &last() const __asm__("FUN_08784ff8");
    int count() const { return m_count; }
    void append(const CPFolderPathEntry &entry) __asm__("FUN_08778968");
    void clear() __asm__("FUN_087781e0");

    int m_count;
    int m_capacity;
    CPFolderPathEntry *m_data;
    CPFolderPathEntry m_default;
};

struct CMmePlaybackUpdate {
    const unsigned &id() const { return m_id; }

    char m_0[28];
    unsigned m_id;
};

struct CPlaybackMode {
    CPlaybackMode() {}
    CPlaybackMode(int a, int repeat, int random, int d) 
    {
        m_0 = a;
        m_repeat = repeat;
        m_12 = d;
        m_random = random;
    }

    int m_0;
    int m_repeat;
    int m_random;
    int m_12;
};

template <> CPlaybackMode &CHBList<CPlaybackMode>::operator[](int i);

class CPMediaCodeList {
public:
    void resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");
    void append(const unsigned &code) __asm__("FUN_0806bec8");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CPMediaPlayerModel {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(const int &v);
    virtual void vf5(int v);
    virtual void vf6();
    virtual void vf7(const int &v);
    virtual void vf8();
    virtual void setFolderPath(const CPFolderPath &path);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void setPlayPosition(const CPlayPosition &position);
    virtual void vf15();
    virtual void vf16(int v);
    virtual void vf17(int v);
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void setAudioStream(int index);
    virtual void vf22();
    virtual void setSubtitle(int index);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void setVideoFormat(int format);
    void notifyChanged(unsigned event) __asm__("FUN_091832a8");
    void setValid(unsigned event) __asm__("FUN_09183c24");
    CPMediaCodeList &subtitleCodes() { return m_subtitleCodes; }
    CPFolderPath &playbackFolder() { return m_folderPath; }
    const CPlayPosition &playPosition() const { return m_170; }
    const int &browseMode() const { return m_6c; }
    const int &contentFilter() const { return m_70; }
    const int &playbackState() const { return m_78; }
    CHBList<CPlaybackMode> &modes() { return m_modes; }
    int videoFormat() const { return m_1ec; }
    const CPFolderPath &folderPath() const { return m_folderPath; }
    const CPFolderPath &browsePath() const { return m_browsePath; }
    const int &folderState() const { return m_20c; }
    const int &browseState() const { return m_210; }
    bool isBrowseFolderValid() const { return m_210 == 2; }
    int playmode() const { return m_playmode; }
    const int &currentPlaymode() const { return m_playmode; }
    unsigned long long mediumID() const { return m_mediumID; }
    const int &m204() const { return m_204; }

    char m_4[0x6c - 4];
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    char m_7c[0x84 - 0x7c];
    unsigned m_mediumID;
    CPFolderPath m_folderPath;
    CPFolderPath m_browsePath;
    char m_d8[0x170 - 0xd8];
    CPlayPosition m_170;
    CHBList<CPlaybackMode> m_modes;
    int m_playmode;
    int m_19c;
    char m_1a0[0x1a8 - 0x1a0];
    int m_audioStreamCount;
    char m_1ac[0x1cc - 0x1ac];
    union {
        int m_subtitleCount;
        CPMediaCodeList m_subtitleCodes;
    };
    char m_1dc[0x1ec - 0x1dc];
    int m_1ec;
    char m_1f0[0x204 - 0x1f0];
    int m_204;
    int m_208;
    int m_20c;
    int m_210;
    char m_214[0x220 - 0x214];
    int m_220;
    int m_224;
    int m_228;
};

struct CPDvdStatus {
    int m_0[3];
    int m_position;
};

struct SDvdSubtitle {
    bool operator==(const SDvdSubtitle &subtitle) const __asm__("FUN_08f73fd4");

    CDvdLanguage m_language;
    int m_extension;
    int m_index;
};

class CDvdSubtitleList {
public:
    CDvdSubtitleList(const CDvdSubtitleList &list);
    ~CDvdSubtitleList();
    const SDvdSubtitle &operator[](int i) const __asm__("FUN_083f3858");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[5];
};

class CPDvdPlayer {
public:
    const int &subtitleState() const { return m_subtitleState; }
    const int &subtitleListState() const { return m_subtitleListState; }
    const SDvdSubtitle &subtitle() const { return m_subtitle; }
    const CDvdSubtitleList &subtitles() const { return m_subtitles; }
    const CPDvdStatus &status() const { return m_status; }
    const int &videoDomain() const { return m_videoDomain; }

    char m_0[104];
    CPDvdStatus m_status;
    char m_78[0xbc - 0x78];
    SDvdSubtitle m_subtitle;
    CDvdSubtitleList m_subtitles;
    char m_e0[0xfc - 0xe0];
    int m_videoDomain;
    int m_100;
    int m_subtitleState;
    char m_108[0x118 - 0x108];
    int m_subtitleListState;
    char m_11c[0x12c - 0x11c];
    int m_12c;
    char m_130[0x138 - 0x130];
    int m_state;

    void setMenuLanguage(const CDvdLanguage &language) __asm__("FUN_08458fcc");
    void sendKey(const int &key) __asm__("FUN_084590ec");
    void setAudioStream(int number) __asm__("FUN_08459004");
    void setSubtitle(int index) __asm__("FUN_08459038");
    void setLanguage(int kind, const CDvdLanguage &language) __asm__("FUN_084590a8");

    struct CDvdRequest *newRequest(int code) __asm__("FUN_08458f7c");
    void post(struct CDvdRequest *request) __asm__("FUN_08093164");
    CHBAddress address() const __asm__("FUN_0809313c");
};

struct CPMediaSeekState {
    int m_0[5];
    int isSeeking;
};

class C_095fb50c_0 {
public:
    C_095fb50c_0();
    virtual ~C_095fb50c_0();
    virtual void vf2_095fb50c_0() __asm__("FUN_0877bad6");
    virtual void setActive(int active) __asm__("FUN_087ad5fc");
    virtual int isActive() __asm__("FUN_087ad648");
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void initialize() = 0;
    virtual void vf8_095fb50c_0() = 0;
    virtual void requestSetBrowseMode(const int &mode) = 0;
    virtual void requestEnableContentFilter(const int &enable) = 0;
    virtual void requestSetEntry(const unsigned long long &entryID, const int &timePos) = 0;
    virtual void requestSkip(const int &mode) = 0;
    virtual void requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int autoPlay) = 0;
    virtual void requestSetPlaybackMode(const int &mode) = 0;
    virtual void requestChangeFolder(const void *folder) = 0;
    virtual void requestList(int a, int b, int c, int d) = 0;
    virtual void vf17_095fb50c_0() = 0;
    virtual void requestSetVideoFormat(const int &format) = 0;
    virtual void requestSetRating(const long long &entryID, const unsigned &rating) = 0;
    virtual void requestDetailInfo(const long long &entryID) = 0;
    virtual void requestStillSkip(const int &direction) = 0;
    virtual void requestFullyQualifiedName(const void *entry) = 0;
    virtual void requestPlay() __asm__("FUN_087ad658");
    virtual void requestResume() __asm__("FUN_087ad6c4");
    virtual void requestPause() __asm__("FUN_087ad730");
    virtual void requestStop() __asm__("FUN_087ad79c");
    virtual int requestSeek(const int &direction, const int &rate) __asm__("FUN_087ad808");
    virtual void vf28_095fb50c_0() = 0;
    virtual void requestSetAudioStream(const int &index) = 0;
    virtual void requestSetSubtitle(const int &index) = 0;
    virtual void requestSetMenuLanguage(const CHBString &language) = 0;
    virtual void vf32_095fb50c_0() __asm__("FUN_087840ec");
    virtual void vf33_095fb50c_0() __asm__("FUN_087840fa");
    virtual void requestSetLanguage(const int &kind) = 0;
    virtual void requestExecuteMenuCmd(const int &cmd) = 0;
    virtual void vf36_095fb50c_0() __asm__("FUN_087ad934");
    virtual void vf37_095fb50c_0() __asm__("FUN_087ad942");
    virtual void setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                      const long long &contentType) = 0;
    virtual void setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &unused,
                                       const long long &entryID, int flags) = 0;
    virtual void setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                             const long long &contentType) = 0;
    virtual void resetPlaybackMode() = 0;
    virtual void fillLastMode(CLastMode &lastMode) = 0;

protected:
    CPMediaSeekState *m_seekState;
    CPMediaPlayerModel *m_model;
    CPMMETracksessionManager *m_tracksessions;
    CPDvdPlayer *m_dvd;
    CPMMEPlayer *m_player;
    int m_active;
    int m_initialized;
};

class C_095fb50c_32 {
public:
    C_095fb50c_32();
    virtual ~C_095fb50c_32();
    virtual void onPlaybackUpdate(const CMmePlaybackUpdate &update) = 0;
};

class CPMediaPlayerPresCtrlDefaultImpl : public C_095fb50c_0, public C_095fb50c_32 {
public:
    CPMediaPlayerPresCtrlDefaultImpl(void *context);
    virtual ~CPMediaPlayerPresCtrlDefaultImpl();
    virtual void activate() __asm__("FUN_087977a8");
    virtual void deactivate() __asm__("FUN_087977e6");
    virtual void initialize() __asm__("FUN_08797814");
    virtual void vf8_095fb50c_0() __asm__("FUN_08797890");
    virtual void requestSetBrowseMode(const int &mode) __asm__("FUN_08797d90");
    virtual void requestEnableContentFilter(const int &enable) __asm__("FUN_08797de4");
    virtual void requestSetEntry(const unsigned long long &entryID, const int &timePos) __asm__("FUN_087978ac");
    virtual void requestSkip(const int &mode) __asm__("FUN_087979d8");
    virtual void requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int autoPlay) __asm__("FUN_08798df8");
    virtual void requestSetPlaybackMode(const int &mode) __asm__("FUN_0879943c");
    virtual void requestChangeFolder(const void *folder) __asm__("FUN_08797e48");
    virtual void requestList(int a, int b, int c, int d) __asm__("FUN_08797edc");
    virtual void vf17_095fb50c_0() __asm__("FUN_08797fa4");
    virtual void requestSetVideoFormat(const int &format) __asm__("FUN_08797fb4");
    virtual void requestSetRating(const long long &entryID, const unsigned &rating) __asm__("FUN_087983a8");
    virtual void requestDetailInfo(const long long &entryID) __asm__("FUN_08798430");
    virtual void requestStillSkip(const int &direction) __asm__("FUN_087984a4");
    virtual void requestFullyQualifiedName(const void *entry) __asm__("FUN_08798594");
    virtual void vf28_095fb50c_0() __asm__("FUN_08798604");
    virtual void requestSetAudioStream(const int &index) __asm__("FUN_0879861c");
    virtual void requestSetSubtitle(const int &index) __asm__("FUN_087986a0");
    virtual void requestSetMenuLanguage(const CHBString &language) __asm__("FUN_087984f8");
    virtual void requestSetLanguage(const int &kind) __asm__("FUN_08798710");
    virtual void requestExecuteMenuCmd(const int &cmd) __asm__("FUN_08797f60");
    virtual void setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                      const long long &contentType) __asm__("FUN_0879931c");
    virtual void setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &unused,
                                       const long long &entryID, int flags) __asm__("FUN_08799584");
    virtual void setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                             const long long &contentType) __asm__("FUN_0879910c");
    virtual void resetPlaybackMode() __asm__("FUN_08798c5c");
    virtual void fillLastMode(CLastMode &lastMode) __asm__("FUN_08798d1c");
    virtual void onPlaybackUpdate(const CMmePlaybackUpdate &update) __asm__("FUN_08799780");

    void setPlaybackMode(const CPlaybackMode &mode) __asm__("FUN_0879874c");
    void setPlayPosition(const CPlayPosition &position) __asm__("FUN_08798924");
    void setFileName(const CHBString &name) __asm__("FUN_08798d70");
    void streamMediumReady();
    int isStream(const CPMediaSubCtrl *ctrl) const;
    CDMSFacade *streamDmsFacade() const;
    int streamDuration() const;
    int mmePlayState() __asm__("FUN_08798808");
    void onPositionUpdate(const CMmePlaybackUpdate &update) __asm__("FUN_087989ac");

private:
    int m_36[3];
    CPMediaSubCtrl m_folderCtrl;
    char m_56[0x6d0 - 56];
    CPMediaSubCtrl m_dblCtrl;
    char m_6d8[0x948 - 0x6d8];
    CPMediaSubCtrl m_defaultCtrl;
    char m_950[0x954 - 0x950];
    CPMediaSubCtrl m_cddaCtrl;
    char m_95c[0x1044 - 0x95c];
    CPMediaSubCtrl *m_activeCtrl;
    CMediumInfo m_lastMedium;
    int m_videoStandard;
    CVideoInfo m_videoInfo;
    CPlayPosition m_position1098;
    long long m_stamp;
    unsigned long long m_entryID;
    long long m_position;
    int m_state;
    int m_timePos;
    int m_playmode;
    CHBString m_10c8;
    int m_contentFilter;
    int m_browseMode;
    int m_10d4;
    int m_10d8;
    int m_playmodePending;
    int m_10e0;
};

#endif
