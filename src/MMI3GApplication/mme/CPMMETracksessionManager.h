#ifndef CPMMETRACKSESSIONMANAGER_H
#define CPMMETRACKSESSIONMANAGER_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CMediumInfo.h"
#include "CMetadataValueList.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);

const char *sessionStateName(int state) __asm__("FUN_0879e3fc");

class CTracksessionPlayerListener {
public:
    CTracksessionPlayerListener();
    virtual ~CTracksessionPlayerListener();
    virtual void onModelChanged();
    virtual void vf3();
    virtual void vf4();

private:
    int m_4[3];
};

class CTracksessionDriveListener {
public:
    CTracksessionDriveListener();
    virtual ~CTracksessionDriveListener();
    virtual void onModelChanged();

private:
    int m_4[3];
};

class CTracksessionTimerListener {
public:
    CTracksessionTimerListener();
    virtual ~CTracksessionTimerListener();
    virtual void onTimer();

private:
    int m_4[3];
};

class CTracksessionTimer {
public:
    CTracksessionTimer(CTracksessionTimerListener *listener);
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CPMediumStore {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual const CMediumInfo &getMedium(const long long &id);
};

class CPMediaManagerBase {
public:
    virtual ~CPMediaManagerBase();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void setPlaybackState(const int &state);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void notify(int event);
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void tracksessionChanged(const CMediumInfo &medium, const unsigned long long &id);
    const int &state() const { return m_state; }

    char m_4[116];
    int m_state;
    char m_124[0x260 - 124];
};

class CPMediaManager : public CPMediaManagerBase, public CPMediumStore {
public:
    int hasMedium(const unsigned long long &id) __asm__("FUN_0877e278");
};

class CPMMETracksessionManager;

class CPlayerStatus {
public:
    CPlayerStatus(const CPlayerStatus &status);
    ~CPlayerStatus();

    int m_state;
    int m_4;
};

struct CPlayerTrackPosition {
    long long m_fid;
    int m_time;
    int m_12;
    int m_index;
    int m_count;
};

struct CVideoLayout {
    CVideoLayout();

    int m_srcLeft;
    int m_srcTop;
    int m_srcRight;
    int m_srcBottom;
    int m_dstLeft;
    int m_dstTop;
    int m_dstRight;
    int m_dstBottom;
    int m_width;
    int m_height;
};

struct CVideoWindow {
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_layer;
};

struct CPlayerParams {
    int m_0;
    int m_direction;
    int m_interval;
    int m_count;
    long long m_track;
    int m_position;
    int m_28;
    int m_trackNumber;
    long long m_medium;
    CHBString m_name;
    int m_random;
    int m_repeat;
    char m_56[8];
    CHBString m_query;
    int m_seamless;
    unsigned long long m_tracksessionId;
    char m_80[4];
    long long m_windowId;
    CVideoWindow m_window;
    int m_videoMode;
    CVideoLayout m_layout;
    char m_156[4];
    unsigned long long m_file;
    int m_length;
    unsigned m_meta;

    void setTrack(const long long &track) { m_track = track; }
    void setPosition(const int &position) { m_position = position; }
    void set28(const int &value) { m_28 = value; }
    void setMedium(const long long &medium) { m_medium = medium; }
    void setName(const CHBString &name) { m_name = name; }
    void setQuery(const CHBString &query) { m_query = query; }
    void setSeamless(const int &seamless) { m_seamless = seamless; }
    void setTracksessionId(const unsigned long long &id) { m_tracksessionId = id; }
    void setDirection(const int &direction) { m_direction = direction; }
    void setInterval(const int &interval) { m_interval = interval; }
    void setCount(const int &count) { m_count = count; }
    void setRandom(const int &mode) { m_random = mode; }
    void setRepeat(const int &mode) { m_repeat = mode; }
    void setTrackNumber(const int &number) { m_trackNumber = number; }
    void setWindowId(const long long &id) { m_windowId = id; }
    void setWindow(const CVideoWindow &window) { memcpy(&m_window, &window, sizeof(CVideoWindow)); }
    void setFile(const unsigned long long &file) { m_file = file; }
    void setLength(const int &length) { m_length = length; }
    void setMeta(const unsigned &meta) { m_meta = meta; }
    void setVideoMode(const int &mode) { m_videoMode = mode; }
    void setLayout(const CVideoLayout &layout) { memcpy(&m_layout, &layout, sizeof(CVideoLayout)); }
};

class CHBAddress {
public:
    ~CHBAddress();

private:
    char m_0[16];
};

struct CPlayerRequest {
    CPlayerRequest(const CHBAddress &sender, int code);

    char m_0[52];
    int m_tracksession;
    CPlayerParams m_params;
};

struct CVideoInfo {
    CVideoInfo &operator=(const CVideoInfo &info) __asm__("FUN_08f75f20");

    CHBString m_name;
    unsigned m_width;
    unsigned m_height;
    int m_system;
    int m_format;
};

struct CAudioInfo {
    CHBString m_name;
    int m_sampleRate;
    int m_8;
    int m_codec;
    int m_channels;
    unsigned m_bitrate;
};

struct SPlayerEntry {
    int m_number;
    CMetadataValueList m_values;
};

class CPlayerEntryList {
public:
    const SPlayerEntry &operator[](int i) const __asm__("FUN_083fea10");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[11];
};

class CPMMEPlayer {
public:
    const CPlayerEntryList &entries() const { return m_entries; }
    const int &listResult() const { return m_listResult; }
    void resume(const long long &medium, CHBString *name, int *track, int position) __asm__("FUN_0846227c");
    void setFilePos(const unsigned long long &mediumID, const CHBString &path, const int &time, int useTime) __asm__("FUN_0846227c");
    void setTrackPos(int track, const int &time, int useTime) __asm__("FUN_08462234");
    void changeTrack(long long *track, int *position, int seamless) __asm__("FUN_084621e4");
    void stop() __asm__("FUN_084620fc");
    void pause() __asm__("FUN_084620d4");
    void updatePlaymode() __asm__("FUN_08462690");
    void play() __asm__("FUN_084620ac");
    void selectMedium(const long long &medium) __asm__("FUN_084624c8");
    void unselectMedium(const unsigned long long &id) __asm__("FUN_0846248c");
    void setPlaymode(const int *mode) __asm__("FUN_08462078");
    void restoreTracksession(const unsigned long long &id) __asm__("FUN_08462450");
    int startTracksession(CPMMETracksessionManager *owner, const CHBString &query, int seamless) __asm__("FUN_084623b4");
    void fastPlay(const int &direction, int interval) __asm__("FUN_08462124");
    void slowPlay(const int &direction, int interval) __asm__("FUN_08462164");
    void skip(const int &direction, int count) __asm__("FUN_084621a4");
    void setRandom(const int &mode) __asm__("FUN_084622e4");
    void setRepeat(const int &mode) __asm__("FUN_0846231c");
    void setVideoFormat(const int &mode, const CVideoLayout &layout) __asm__("FUN_08462598");
    void setTrackPosition(int track, const int &position, int seamless) __asm__("FUN_08462234");
    void setWindow(long long id, const CVideoWindow &window) __asm__("FUN_0846253c");
    void selectFile(const unsigned long long &id) __asm__("FUN_08462654");
    int range(const void *owner, int start, int length) __asm__("FUN_084626b8");
    int listPath(const void *owner, const long long &medium, const CHBString &path, const unsigned &meta) __asm__("FUN_08462718");
    int listTrack(const void *owner, int start, const unsigned &meta) __asm__("FUN_0846279c");
    int list(const void *owner, int start, int length, const unsigned &meta) __asm__("FUN_08462800");
    const long long &currentTrack() const { return m_currentTrack; }
    const int &random() const { return m_98; }
    const int &mixMode() const { return m_94; }
    const int &repeatMode() const { return m_98; }
    const long long &errorFid() const { return m_errorFid; }

    CPlayerRequest *newRequest(int code) __asm__("FUN_08462024");
    void post(CPlayerRequest *request) __asm__("FUN_08093164");
    CHBAddress address() const __asm__("FUN_0809313c");
    void attach(unsigned event, int id, const void *owner) __asm__("FUN_08094130");

    char m_0[16];
    int m_tracksession;
    char m_14[104 - 20];
    CPlayerStatus m_status;
    int m_70;
    CPlayerTrackPosition m_trackPosition;
    char m_8c[0x94 - 0x8c];
    int m_94;
    int m_98;
    char m_9c[0xc0 - 0x9c];
    long long m_currentTrack;
    CVideoInfo m_videoInfo;
    CAudioInfo m_audioInfo;
    char m_f4[0x118 - 0xf4];
    int m_118;
    int m_11c;
    int m_120;
    int m_124;
    char m_128[0x138 - 0x128];
    int m_state;
    int m_13c;
    int m_videoState;
    char m_144[0x14c - 0x144];
    int m_audioState;
    char m_150[0x168 - 0x150];
    int m_168;
    char m_16c[0x184 - 0x16c];
    int m_errorType;
    int m_errorReason;
    long long m_errorFid;
    int m_playEvent;
    long long m_playEventFid;
    long long m_fatalTracksession;
    char m_1a8[0x1d8 - 0x1a8];
    CPlayerEntryList m_entries;
    int m_listResult;
};

struct CTracksessionMapping {
    CTracksessionMapping();

    unsigned m_msid;
    unsigned long long m_id;
    CHBString m_query;
};

struct SQueuedMedium {
    SQueuedMedium();

    unsigned m_medium;
    CHBString m_query;
    long long m_lastModeId;
};

class CPMediaDriveModel {
public:
    int state() const { return m_state; }
    const int &mediumState() const { return m_mediumState; }
    const int &event() const { return m_event; }
    const unsigned long long &eventMedium() const { return m_eventMedium; }

private:
    char m_0[0xb4];
    int m_state;
    char m_b8[0xcc - 0xb8];
    int m_mediumState;
    char m_d0[0xe8 - 0xd0];
    int m_event;
    unsigned long long m_eventMedium;
};

struct SDriveModelEvent {
    char m_0[28];
    unsigned m_id;
};

class CPMMETracksessionManager : public CTracksessionPlayerListener,
                                 public CTracksessionDriveListener,
                                 public CTracksessionTimerListener {
public:
    CPMMETracksessionManager(CPMediaManager *manager, const CHBString &playerName, CPMediaDriveModel *drive);
    void invalidateMedium(unsigned medium) __asm__("FUN_087aeaf0");
    void onDriveEvent(const SDriveModelEvent &event) __asm__("FUN_087aebf4");
    void mapTracksession(unsigned medium, const unsigned long long &id, const CHBString &name) __asm__("FUN_087b0a34");
    void changeActiveMedia(const int &medium, const unsigned long long &id, const CHBString &name) __asm__("FUN_087b0bb4");
    void setDeviceIsReadyForPlayback(const long long &track, int position, const CHBString &query,
                                     const CHBString &name) __asm__("FUN_087afe6c");
    bool isIPod() __asm__("FUN_087ae64c");
    bool isCDC() __asm__("FUN_087ae662");
    bool isDVD() __asm__("FUN_087ae678");
    int playState() __asm__("FUN_087af2c0");
    void changePlaybackState(int state) __asm__("FUN_087aea38");
    void triggerMediumEstablished(const CHBString &query) __asm__("FUN_087afb1c");
    void createTracksession(const CHBString &query, int seamless) __asm__("FUN_087aef38");
    void setPlaymode() __asm__("FUN_087aedf0");
    void resumeTracksession(const CHBString &query) __asm__("FUN_087aed28");
    void restoreTracksession(const CHBString &query, unsigned long long id) __asm__("FUN_087aeeb4");
    const CHBString &lastModeQuery(const unsigned long long &id) __asm__("FUN_087afabc");
    void play() __asm__("FUN_087af4c0");
    void pruneMappings() __asm__("FUN_087b0564");
    void onTimeout(const struct CTimeoutEvent *event) __asm__("FUN_087afd48");
    void resume() __asm__("FUN_087af330");
    void pause() __asm__("FUN_087aecc8");
    void stop() __asm__("FUN_087aed78");
    int isTracksessionSet() __asm__("FUN_087ae70c");
    void playmodeChanged() __asm__("FUN_087ae934");
    void tracksessionEstablished(const unsigned long long &id, int invalid) __asm__("FUN_087b0cdc");
    void setFolderForPlayMode(const void *mode, const int &index, const unsigned long long &entryID,
                              const CHBString &query) __asm__("FUN_087aefe8");
    unsigned activeMedium() const { return m_mediumId; }

private:
    CPMMETracksessionManager *self() __asm__("FUN_087ae63c");
    void clearEstablishedMedium()
    {
        m_establishedMedium = 0;
        m_medium.m_deviceType = 0;
        m_medium.m_fullId = 0;
    }

    CPMediaManager *m_manager;
    CPMMEPlayer *m_player;
    CPMediaDriveModel *m_drive;
    int m_ready;
    int m_64;
    CHBList<CTracksessionMapping> m_mappings;
    int m_topState;
    int m_sessionState;
    int m_104;
    unsigned m_mediumId;
    unsigned m_establishedMedium;
    CMediumInfo m_medium;
    CHBString m_creatingQuery;
    CHBString m_query;
    CHBString m_queuedQuery;
    int m_queuedSeamless;
    unsigned long long m_lastModeId;
    long long m_track;
    int m_position;
    CHBString m_name;
    int m_pendingTopState;
    SQueuedMedium m_pending;
    CTracksessionTimer m_timer;
    int m_trackChanging;
};

#endif
