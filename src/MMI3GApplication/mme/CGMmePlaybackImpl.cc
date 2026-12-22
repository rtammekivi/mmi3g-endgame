/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CGMmeZoneNotifyEventC1Eij=0x083ffbc0 _ZN20CGMmeZoneNotifyEventC1EiRKy=0x083ffba0 _ZN20CGMmeZoneNotifyEventD1Ev=0x083ffdf0 d_09503188=0x09503188 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CAudioInfoC1Ev=0x083f652c _ZN10CVideoInfoC1Ev=0x083f6544 d_09a31390=0x09a31390 memcpy=0x08049910 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZNK7CHBListIyEixEi=0x083fe92c _ZN7CHBListIyEixEi=0x08407628 _ZN7CHBListIyE6resizeEiRKy=0x084075ac _ZN7CHBListIyE7reserveEi=0x083faa1c _ZN7CHBListIyE6appendERKy=0x083fb8d8 _ZN10CHBVariantD1Ev=0x08305d40 _ZN7CHBListIyE7squeezeEv=0x08407544 _Z10hbListCopyIyEvPT_PKS0_i=0x080aff20 _ZN18CGMmeZoneNotifyMsgnwEj=0x0807e738 _ZN18CGMmeZoneNotifyMsgC1ERK20CGMmeZoneNotifyEvent=0x083fab8c _ZN23CGMmePlaybackSkipFSMMsgnwEj=0x0807e738 _ZN23CGMmePlaybackSkipFSMMsgC1ERKi=0x08401384 _ZN23CGMmePlaybackMainFSMMsgnwEj=0x0807e738 _ZN23CGMmePlaybackMainFSMMsgC1ERKi=0x0840441c _ZN13CAutoPlayInfoC1Ev=0x0845fcb0 _ZN13CAutoPlayInfoD1Ev=0x0845fcfc _ZN16CPlaybackStubMsgnwEj=0x0807e738 _ZN16CPlaybackStubMsgC1ERKiij=0x084637b0 _ZN20CGMmeZoneNotifyEventC1ERK13CMmePlayState=0x083ffbe0 _ZN13CPlayPositionC1Ev=0x0845fbe8 _ZN13CPlayPositionD1Ev=0x0845fc40 _ZN12CSkipPreviewC1Ev=0x0845fd56 _ZN12CSkipPreviewD1Ev=0x0845fd96 _ZN20CGMmeZoneNotifyEventC1ERK8CMmeTime=0x083ffc28 _ZN20CGMmeZoneNotifyEventC1ERKS_=0x083ffdc8 _ZN11CFileIdListC1Ev=0x083f97a4 _ZN11CFileIdListD1Ev=0x080afab8 _ZN13CMetadataListC1Ev=0x083faaa8 _ZN13CMetadataListD1Ev=0x083faac8 _ZN14CMetadataEntryC1Ev=0x083faa90 _ZN18CMetadataValueListD1Ev=0x083f079c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"
#include "CDMSFacade.h"
#include "CGMmePlaybackMainFSM.h"

extern const CHBTraceInfo traceProcessMetadataAvailable __asm__("d_09cdae94");
extern const CHBTraceInfo traceProcessTracksessionChange __asm__("d_09cdae70");
extern const char msgAutoPause[] __asm__("s_095036cc");
extern const char msgResetSkipCounterTs[] __asm__("s_095031d4");
extern const unsigned long long s_noFileId __asm__("d_09503188");
extern const CHBTraceInfo traceProcessErrorEvent __asm__("d_09cdaed0");
extern const char msgErrorState[] __asm__("s_09503278");
extern const char msgPlayMode[] __asm__("s_09503364");
extern const char msgSkipNotPlayable[] __asm__("s_09503410");
extern const char msgFileChangeData[] __asm__("s_09503440");
extern const char msgStoreSkipView[] __asm__("s_0950347c");
extern const char msgSkipViewSize[] __asm__("s_095034a4");
extern const char msgSkipToFid[] __asm__("s_095034dc");
extern const char msgConsecutive[] __asm__("s_09503504");
extern const char msgSkipAborted[] __asm__("s_0950353c");
extern const char msgSkipAbort1[] __asm__("s_0950356c");
extern const char msgSkipAbort2[] __asm__("s_09503590");
extern const char msgSetSkipCounter[] __asm__("s_095035b4");
extern const char msgStoredSkipViewFile[] __asm__("s_095035e0");
extern const char msgResetSkipCounter[] __asm__("s_09503634");
extern const int s_defaultSkipViewSize __asm__("d_09503140");
extern int g_traceAdvancedSkip __asm__("d_09a37774");
extern const CHBTraceInfo traceProcessFileChange __asm__("d_09cdaea0");
extern const char msgSavedFid[] __asm__("s_09503198");
extern const char nameSkipOutOfRange[] __asm__("s_09503204");
extern const char nameStoreViewFailed[] __asm__("s_09503224");
extern const char nameNoValidFid[] __asm__("s_09503248");
extern const char nameUnknownAbort[] __asm__("s_09503264");

extern const CHBTraceInfo traceUpdateTrackSession __asm__("d_09cdb398");
extern const CHBTraceInfo traceNotifyError __asm__("d_09cdb374");
extern const CHBTraceInfo traceNotifyEvent __asm__("d_09cdb368");
extern const char msgTrackSessionId[] __asm__("s_09504880");
extern const char msgNotifyError[] __asm__("s_09504a60");
extern const char msgNotifyEvent[] __asm__("s_09504af0");

extern "C" void *memcpy(void *dst, const void *src, unsigned n);

int mmeGetRepeat(int handle, unsigned *repeat) __asm__("FUN_08f9a4f0");
int mmeGetRandom(int handle, unsigned *random) __asm__("FUN_08f9a6d0");
int mmeTrksessionviewGetInfo(int handle, int a, int b, void *status) __asm__("FUN_08f9a998");
int mmeStop(int handle) __asm__("FUN_08f9b328");
int mmeNext(int handle) __asm__("FUN_08f9b158");
int mmePrev(int handle) __asm__("FUN_08f9b078");
int mmeSetRandom(int handle, int mode) __asm__("FUN_08f9a7c0");
int mmeSetRepeat(int handle, int mode) __asm__("FUN_08f9a5e0");
int mmeSetScan(int handle, int time) __asm__("FUN_08f9a3fc");
int mmeGetTrackSessionFiles(int handle, long long *fids, int offset, int count, int *delivered) __asm__("FUN_08f9b710");
CDMSFacade *getDmsFacade(const CHBString &name) __asm__("FUN_08f5b488");

int mmePlay(int handle, unsigned long long fid) __asm__("FUN_08f9b610");
int mmePlayAt(int handle, unsigned pos) __asm__("FUN_08f9b51c");
int mmePlayFile(int handle, unsigned long long msid, const CHBString &path) __asm__("FUN_08f9b408");
int mmeSeekToTime(int handle, int time) __asm__("FUN_08f9af80");
int mmePlaySetSpeed(int handle, int speed) __asm__("FUN_08f9b238");
int mmeSetAutoPause(int handle, int enable) __asm__("FUN_08f9a308");
int mmePlayGetStatus(int handle, void *status) __asm__("FUN_08f9acc0");
int mmeTrksessionResumeState(int handle) __asm__("FUN_08f9b9e4");
int mmePlayResumeMsid(int handle, unsigned long long msid) __asm__("FUN_08f9693c");
int mmeTrksessionviewMetadataGet(int handle, int pos, int offset, int count, const CHBString &columns, void *&metadata) __asm__("FUN_08f99158");
int mmeMsMetadataGet(int handle, unsigned long long msid, const CHBString &path, const CHBString &columns, void *&metadata) __asm__("FUN_08f99284");
int mmeTrksessionSaveState(int handle) __asm__("FUN_08f9bac4");
int mmeTrksessionviewUpdate(int handle) __asm__("FUN_08f9b904");
int mmeTrksessionviewWriteDb(int handle) __asm__("FUN_08f9b824");
int mmeButton(int handle, int button) __asm__("FUN_08f9ae90");
int mmeGetCcid(int handle, unsigned long long *id) __asm__("FUN_08f9becc");
int mmePlaySetTransition(int handle, int a, int b) __asm__("FUN_08f96124");
int mmeNewTrackSession(int handle, const CHBString &statement, int mode, unsigned long long *id) __asm__("FUN_08f9bda4");

struct CPlayOutputAttr {
    int m_attr[4];
    unsigned long long m_10;
};

struct COutputAttributes {
    int m_attr[4];
    unsigned m_10;
};

struct CVideoSettings {
    int m_values[10];
};

struct CVideoProperties {
    int m_mask;
    int m_values[10];
    int m_reserved;
    int m_aspect;
};

int mmePlaySetOutputAttr(int handle, unsigned long long id, CPlayOutputAttr *attr) __asm__("FUN_08f96624");
int mmePlayGetOutputAttr(int handle, unsigned long long id, CPlayOutputAttr *attr) __asm__("FUN_08f9651c");
int mmeVideoSetProperties(int handle, CVideoProperties *properties) __asm__("FUN_08f98f88");

extern const CHBTraceInfo traceTriggerStop __asm__("d_09cdae7c");
extern const CHBTraceInfo traceListFinished __asm__("d_09cdae88");
extern const CHBTraceInfo traceDoSetPlayPos __asm__("d_09cdaeac");
extern const CHBTraceInfo traceTrackSessionViewUpdate __asm__("d_09cdaec4");
extern const char msgStopStoredFile[] __asm__("s_0950365c");
extern const char msgStopResetSkipCounter[] __asm__("s_095036ac");
extern const char msgSavedFidOnSetPlayPos[] __asm__("s_095036fc");
extern const char msgPlayFromStart[] __asm__("s_09503734");
extern const char msgFinishedStoredFile[] __asm__("s_09503760");
extern const char msgFinishedResetSkipCounter[] __asm__("s_095037b4");
extern const char msgViewBefore[] __asm__("s_095037dc");
extern const char msgViewAfter[] __asm__("s_09503850");
extern const CHBTraceInfo tracePlayControl __asm__("d_09cdaedc");
extern const CHBTraceInfo traceSkipOnExecute __asm__("d_09cdaeb8");
extern const char msgPauseDelayed[] __asm__("s_095038d8");
extern const char msgPauseNotPossible[] __asm__("s_09503910");
extern const char msgPauseFromFid[] __asm__("s_09503950");
extern const char msgPauseFromIndex[] __asm__("s_09503990");
extern const char msgPauseFromPath[] __asm__("s_095039e0");
extern const char msgPauseFromDefault[] __asm__("s_09503a30");
extern const char msgPausePlayDefault[] __asm__("s_09503a60");
extern const char msgPauseAfterPlay[] __asm__("s_09503a9c");
extern const char msgPlayDelayed[] __asm__("s_09503ac8");
extern const char msgPlayFromStop[] __asm__("s_09503b00");
extern const char msgPlayFromSession[] __asm__("s_09503b24");
extern const char msgPlaySessionFallback[] __asm__("s_09503b58");
extern const char msgPlayFromDevice[] __asm__("s_09503b9c");
extern const char msgPlayFromBookmark[] __asm__("s_09503bd0");
extern const char msgPlayBookmarkFallback[] __asm__("s_09503bfc");
extern const char msgPlayFromFid[] __asm__("s_09503c38");
extern const char msgPlayFromIndex[] __asm__("s_09503c70");
extern const char msgPlayFromPath[] __asm__("s_09503cb8");
extern const char msgPlayFromDefault[] __asm__("s_09503d00");
extern const char msgPlayDefault[] __asm__("s_09503d28");
extern const char msgPlayAfterPause[] __asm__("s_09503d60");
extern const char msgSkipOnExecute[] __asm__("s_09503d8c");
extern const unsigned s_noNextViewMask __asm__("d_09932ec4");

struct CMmePlayState {
    int m_state;
    int m_speed;
};

struct CMmeTime {
    int m_time;
    int m_duration;
};

class CFileIdList {
public:
    CFileIdList();
    ~CFileIdList();
    void reserve(int n) __asm__("FUN_083faa1c");
    void append(const unsigned long long &fid) __asm__("FUN_083fb8d8");

private:
    CHBList<unsigned long long> m_files;
};

class CMetadataValueList {
public:
    ~CMetadataValueList();

private:
    int m_0[8];
};

struct CMetadataEntry {
    CMetadataEntry();
    int m_track;
    CMetadataValueList m_values;
};

class CMetadataList {
public:
    CMetadataList();
    ~CMetadataList();
    void append(const CMetadataEntry &entry) __asm__("FUN_083fbc20");

private:
    int m_0[12];
};

CHBString metaColList(unsigned mask) __asm__("FUN_08f94188");
void fillMetaList(CMetadataValueList *list, void *&metadata, unsigned mask) __asm__("FUN_08f944b0");
void freeMetadata(void *&metadata) __asm__("FUN_08f95d80");

class CPlayPosition {
public:
    CPlayPosition();
    ~CPlayPosition();
    unsigned long long m_fileId;
    int m_time;
    int m_duration;
    int m_pos;
    int m_length;
    int m_18[2];
};

inline int isStoppedState(const int &state) { return state == 7 || state == 1; }

inline int isSet(const int &flag) { return flag; }

inline int isClear(const int &flag) { return !flag; }

inline int isEmptyString(const CHBString &s)
{
    return *(char *const *)&s == hbEmptyString;
}

class CSkipPreview {
public:
    CSkipPreview();
    ~CSkipPreview();
    unsigned long long m_fileId;
    int m_index;
    int m_state;
};

struct CAudioFormatEventData {
    char m_name[32];
    int m_20;
    unsigned m_bitrate;
    int m_channels;
    int m_2c;
    int m_codec;
};

struct CVideoFormatEventData {
    int m_valid;
    char m_name[32];
    int m_24;
    int m_28;
    unsigned short m_width;
    unsigned short m_height;
    int m_30;
    int m_34;
    int m_38;
};

struct CTimeEventData {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
};

struct CTimeInfo {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

class CAudioInfo {
public:
    CAudioInfo();
    CHBString m_name;
    int m_4;
    int m_8;
    int m_codec;
    int m_channels;
    unsigned m_bitrate;
};

class CVideoInfo {
public:
    CVideoInfo();
    CHBString m_name;
    int m_4;
    int m_8;
    int m_c;
    int m_aspect;
};

class CGMmeZoneNotifyEvent {
public:
    CGMmeZoneNotifyEvent(int type, unsigned int value);
    CGMmeZoneNotifyEvent(int type, const unsigned long long &data);
    CGMmeZoneNotifyEvent(const CMmePlayState &state);
    CGMmeZoneNotifyEvent(const CMmeTime &time);
    CGMmeZoneNotifyEvent(const CGMmeZoneNotifyEvent &ev);
    ~CGMmeZoneNotifyEvent();

    struct CErrorData {
        int m_reason;
        unsigned long long m_fid;
    };

    const void *m_vptr;
    int m_type;
    union {
        unsigned long long m_data;
        CFileId m_fileId;
        CErrorData m_error;
        CFileChangeEventData m_fileChange;
        char m_raw[104];
    };
};

class CGMmeZoneNotifyMsg {
public:
    CGMmeZoneNotifyMsg(const CGMmeZoneNotifyEvent &ev);
    void *operator new(unsigned size) throw();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void post();

    static CGMmeZoneNotifyMsg *create(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083fabb0");
    CGMmeZoneNotifyEvent &event() { return m_ev; }

    int *m_target;
    char m_pad8[20 - 8];
    CGMmeZoneNotifyEvent m_ev;
};

struct CGMmeZoneConfig {
    int m_pad0[2];
    int m_8;
    int m_pad0c;
    int m_transition;
    int m_scanTime;
    int m_restartTime;
    int m_pad1c;
    int m_skipToStart;
    int m_wrapAround;
    int getUseTrackSessionArray() const { return m_useTrackSessionArray; }
    int m_maxNumOfConsecutiveNonplayableFiles;
    int m_enhancedSkipEnabled;
    int m_useTrackSessionArray;
    int getMaxNumOfConsecutiveNonplayableFiles() const { return m_maxNumOfConsecutiveNonplayableFiles; }
    int getEnhancedSkipEnabled() const { return m_enhancedSkipEnabled; }
};

class CGMmeDmsNotifier {
public:
    void tableChanged(const CHBString &table) __asm__("FUN_08f95918");
};

struct CGMmeDevCtrlRef {
    char m_pad0[20];
    int m_queue;
    char m_pad18[0x48 - 0x18];
    CGMmeZoneConfig *m_config;
    char m_pad4c[0xa8 - 0x4c];
    CGMmeDmsNotifier m_dms;
    const CGMmeZoneConfig &getConfig() const { return *m_config; }
};

extern const CHBString tableBookmarks __asm__("d_09d76aa0");
extern const unsigned long long s_noRequestFileId __asm__("d_09503190");
extern const CHBString s_noRequestPath __asm__("d_09a6b4c0");
extern const CHBString tableTrackSessions __asm__("d_09d76ab4");
extern const unsigned long long noTrackSession __asm__("d_09503180");
int mmeResumeBookmark(int handle, unsigned long long id) __asm__("FUN_08f99fe0");
int mmeSetTrackSession(int handle, unsigned long long id) __asm__("FUN_08f9bca4");
int mmeCreateBookmark(int handle, int type, unsigned long long *id) __asm__("FUN_08f9a1f8");
int mmeDeleteTrackSession(int handle, unsigned long long id) __asm__("FUN_08f9bba4");
int mmeAttachOutput(int handle, unsigned long long id) __asm__("FUN_08f96834");
int mmeDetachOutput(int handle, unsigned long long id) __asm__("FUN_08f9672c");
int mmeDeleteBookmark(int handle, unsigned long long id, unsigned long long x) __asm__("FUN_08f9a0e0");

struct CPlayStatus {
    char m_pad0[16];
    int m_info[4];
    char m_pad20[56 - 32];
};

struct CTrkSessionInfo {
    unsigned long long m_id;
    int m_8[12];
};

struct CPlayStatusInfo {
    char m_pad0[16];
    int m_info[4];
};

class CGMmePlaybackSkipFSMActions {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void onSetPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time);
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void onNotPlayable(const unsigned long long &fid);
};

class CGMmePlaybackSkipFSMMsg {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void post();

    CGMmePlaybackSkipFSMMsg(const int &event);
    void *operator new(unsigned size) throw();
    static CGMmePlaybackSkipFSMMsg *create(const int &event) __asm__("FUN_084013a8");

    void *m_target;
    char m_pad8[24 - 8];
};

class CGMmePlaybackSkipFSM {
public:
    enum State {
        GMmePlaybackSkip_0 = 0,
        Idle_4 = 1,
        WaitIdle_7 = 2,
        Requested_8 = 3,
        RequestExecute_153 = 4,
        RequestDelayed_154 = 5,
        RequestNotPlayable_159 = 6,
        WaitRequested_9 = 7,
        Queue_10 = 8,
        Undefined = 9
    };

    void abort() __asm__("FUN_08401c5c");
    void notPlayable(const unsigned long long &fid) __asm__("FUN_08401dd0");
    void filePos(const unsigned long long &fid) __asm__("FUN_08402008");
    void trackSessionViewChange() __asm__("FUN_084022d8");
    void forceskip(const int &dir) __asm__("FUN_0840279c");
    void skip(const int &dir) __asm__("FUN_08402a24");
    void trigger() __asm__("FUN_08401b18");
    void processEvent(const CGMmePlaybackEvent &event) __asm__("FUN_08401914");
    void onEvent0() __asm__("FUN_084017dc");
    void onEvent1() __asm__("FUN_084016b0");
    void onEvent2() __asm__("FUN_08401584");
    void setPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time) __asm__("FUN_08402498");
    void postEvent(int event) __asm__("FUN_084013e0");

    void reset(const unsigned long long &noFileId)
    {
        m_68 = noFileId;
        m_70 = noFileId;
        m_88 = -1;
        m_fid = noFileId;
        m_94 = 0;
        m_98 = 1;
        m_9c = 0;
        m_a0 = 1;
        m_skipCounter = 0;
    }
    void setSkipCounter(int c) { m_skipCounter = c; }
    void setRequestFile(const unsigned long long &fid, const unsigned long long &noFileId, const CHBString &noPath)
    {
        m_70 = fid;
        m_78 = -1;
        m_7c = noFileId;
        m_84 = noPath;
        m_9c = 0;
    }
    void resetPosition(const unsigned long long &noFileId)
    {
        m_70 = noFileId;
        m_88 = -1;
    }
    void setFileId(const unsigned long long &fid) { m_70 = fid; }
    void setFid(const unsigned long long &fid) { m_fid = fid; }
    void setIndex(const int &idx) { m_78 = idx; }
    void setMsid(const unsigned long long &msid) { m_7c = msid; }
    void setPath(const CHBString &path) { m_84 = path; }
    void setTime(const int &time) { m_88 = time; }
    void setOffset(const int &offset) { m_94 = offset; }
    void set98(const int &v) { m_98 = v; }
    void setError(const int &error) { m_9c = error; }
    const unsigned long long &getFileId() const { return m_70; }
    const int &getIndex() const { return m_78; }
    const unsigned long long &getMsid() const { return m_7c; }
    const CHBString &getPath() const { return m_84; }
    const int &getTime() const { return m_88; }
    const unsigned long long &getFid() const { return m_fid; }
    const int &getOffset() const { return m_94; }
    const int &get98() const { return m_98; }
    const int &getError() const { return m_9c; }
    const int &getA0() const { return m_a0; }
    void setA0(const int &v) { m_a0 = v; }
    const int &getSkipCounter() const { return m_skipCounter; }

private:
    bool isInState(int state) __asm__("FUN_08401024");
    void exitState(int state) __asm__("FUN_08401060");
    void enterState(int state) __asm__("FUN_08401418");
    void transition(int parent, int from, int to) __asm__("FUN_084014f0");

    char m_pad0[0x10];
    char m_queue[0x10];
    CGMmePlaybackSkipFSMActions *m_actions;
    int m_activeSubstate[10];
    int m_state;
    int m_inAction;
    CHBTimer m_timer;
    int m_timeOut;

public:
    unsigned long long m_68;
    unsigned long long m_70;
    int m_78;
    unsigned long long m_7c;
    CHBString m_84;
    int m_88;
    unsigned long long m_fid;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    int m_skipCounter;
};

extern const char msgDeviceState[] __asm__("s_09504778");
extern const char msgPlayOrder[] __asm__("s_095047cc");
extern const char msgRepeatMode[] __asm__("s_095047e8");
extern const char msgScanMode[] __asm__("s_09504804");
extern const char msgVideoInfo[] __asm__("s_095048a0");
extern const char msgAudioInfo[] __asm__("s_095048e0");
extern const char msgOutputAttributes[] __asm__("s_0950492c");
extern const char msgVideoInfoInvalid[] __asm__("s_09504a00");
extern const char msgTrackSessionViewEvent[] __asm__("s_09504b2c");
const char *playStateName(int state) __asm__("FUN_08f75518");
const char *playOrderName(int mode) __asm__("FUN_08f755b4");
const char *playModeName(int mode) __asm__("FUN_08f754cc");
extern const char msgZonePlayMode[] __asm__("s_0950473c");
const char *repeatModeName(int mode) __asm__("FUN_08f75614");
const char *scanModeName(int mode) __asm__("FUN_08f75668");
const char *trackSessionViewEventName(int kind) __asm__("FUN_08f756f8");
const char *videoSystemName(int system) __asm__("FUN_08f75b60");
const char *videoScreenName(int screen) __asm__("FUN_08f75ba0");
const char *bitrateModeName(int mode) __asm__("FUN_08f75bf8");
const char *audioChannelModeName(int mode) __asm__("FUN_08f75c38");
const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");
const char *playEventName(int event) __asm__("FUN_08f75694");
extern "C" int absValue(int value) __asm__("FUN_0804cdac");

class CAutoPlayInfo {
public:
    CAutoPlayInfo();
    ~CAutoPlayInfo();

    unsigned long long m_current;
    unsigned long long m_next;
    int m_10;
    int m_14;
};

struct CPlaybackStubClient {
    int m_0[2];
    int m_address;
};

struct CPlaybackStubClientList {
    CPlaybackStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CPlaybackStubMsg {
    CPlaybackStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[0x174];
};

class CGMmePlaybackIf {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void onSetPlayMode(const int &mode);
    virtual void vf5();
    virtual void onSetPlayState(const int &state);
    virtual void vf7();
    virtual void onSetRandomMode(const int &mode);
    virtual void onSetRepeatMode(const int &mode);
    virtual void onSetScanMode(const int &mode);
    virtual void onSetAutoPlayInfo(const CAutoPlayInfo &info);
    virtual void vf12();
    virtual void onUpdateTrackSession(const unsigned long long &id);
    virtual void onSetVideoInfo(const CVideoInfo &info);
    virtual void onSetAudioInfo(const CAudioInfo &info);
    virtual void vf16();
    virtual void onSetTimeInfo(const CTimeInfo &info);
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
    virtual void onNotifyError(const int &type, const int &reason, const unsigned long long &data);
    virtual void onNotifyEvent(const int &event, const unsigned long long &fileId, const unsigned long long &playedFileId);
    virtual void vf56();
    virtual void vf57();
    virtual void onNotifyListEvent(const int &kind, const unsigned long long &data);

    void setPlayState(const int &state) __asm__("FUN_083fd2c0");
    void setPlayState(const int &state, int speed) __asm__("FUN_083fd22c");
    void updateTrackSession(const unsigned long long &id) __asm__("FUN_083fd5c0");
    void notifyError(const int &type, const int &reason, const unsigned long long &data) __asm__("FUN_083fda60");
    void notifyEvent(const int &event, const unsigned long long &fileId, const unsigned long long &playedFileId) __asm__("FUN_083fdc70");

    void setRandomMode(const int &mode) __asm__("FUN_083fd3a0");
    void setRepeatMode(const int &mode) __asm__("FUN_083fd40c");
    void setScanMode(const int &mode) __asm__("FUN_083fd478");

    void setTimeInfo(const CTimeInfo &info) __asm__("FUN_083fd74c");
    void setAudioInfo(const CAudioInfo &info) __asm__("FUN_083fd6b8");
    void setVideoInfo(const CVideoInfo &info) __asm__("FUN_083fd628");
    void resetVideoInfo() __asm__("FUN_083fd94c");
    void resetTimeInfo() __asm__("FUN_083fd894");
    void resetAudioInfo() __asm__("FUN_083fd9a8");
    void notifyListEvent(const int &kind, const unsigned long long &data) __asm__("FUN_083fdd04");

    void setAutoPlayInfo(const CAutoPlayInfo &info) __asm__("FUN_083fd4e4");
    void sendUpdate(unsigned id) __asm__("FUN_08460808");
    void setPlayMode(const int &mode) __asm__("FUN_083fd1c0");
    void setPlayPosition(const CPlayPosition &pos) __asm__("FUN_083fd32c");
    void setSkipPreview(const CSkipPreview &preview) __asm__("FUN_083fd7b4");
    void setZoneId(const unsigned long long &id) __asm__("FUN_083fd558");
    void resetPlayState() __asm__("FUN_083fd838");
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int request) __asm__("FUN_0806f7f0");
    void responseTrackSessionData(const CFileIdList &files) __asm__("FUN_083fe964");
    void responseMetadataList(const CMetadataList &list, const int &result) __asm__("FUN_083fea80");
    void resetTrackSession() __asm__("FUN_083fd8f0");
    void resetSkipPreview() __asm__("FUN_083fda04");
    void trackSessionCreated(const unsigned long long &id) __asm__("FUN_08460cac");
    void bookmarkCreated(const unsigned long long &id) __asm__("FUN_08460c10");
    struct CMediaInfoState {
        int m_0[3];
        int m_video;
        int m_audio;
    };
    const CMediaInfoState &mediaInfoState() const { return *(const CMediaInfoState *)&m_13c; }

    int getState() const { return m_state; }
    const int &get70() const { return m_70; }

    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CPlaybackStubMsg *msg) __asm__("FUN_0806f2a0");

    char m_pad4[16 - 4];
    CPlaybackStubClientList m_clients;
    char m_pad14[0x70 - 16 - sizeof(CPlaybackStubClientList)];
    int m_70;
    char m_pad74[0x120 - 0x74];
    int m_120;
    int m_124;
    int m_128;
    int m_state;
    int m_130;
    int m_134;
    int m_138;
    int m_13c;
    int m_140;
    int m_144;
    int m_148;
    int m_14c;
    int m_150;
    int m_154;
    char m_pad158[0x160 - 0x158];
    CHBString m_name;
};


struct CTrkSessionView {
    int m_random;
    int m_repeat;
    int m_scan;
};

class CHBVariant {
public:
    ~CHBVariant();
    int toUInt() const __asm__("FUN_083290aa");
    unsigned long long toUInt64() const __asm__("FUN_0832914c");

private:
    char m_v[8];
};

class CDmsResultSet {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned count();
    virtual void vf9();
    virtual void vf10();
    virtual CHBVariant get(unsigned row, int col);
};

extern const int s_invalidPos __asm__("d_09503144");
extern const CHBTraceInfo traceGetStoredSkipViewFile __asm__("d_09cdb428");
extern const CHBTraceInfo traceGetTracksessionPos __asm__("d_09cdb41c");
extern const char msgPrevArraySize[] __asm__("s_09506728");
extern const char msgPrevArrayEntry[] __asm__("s_09506778");
extern const char msgFidHasPos[] __asm__("s_095067bc");
extern const CHBTraceInfo traceStoreSkipView __asm__("d_09cdb440");
extern const char msgPlayPosValid[] __asm__("s_09506824");
extern const char msgPlayPosInvalid[] __asm__("s_09506850");
extern const char msgFileIdAtPos[] __asm__("s_0950687c");
extern const char msgAllFilesSaved[] __asm__("s_095068b4");
extern const char msgPrevArrayCount[] __asm__("s_095068e4");
extern const char msgViewSizeZero[] __asm__("s_09506908");
extern const char msgTrackSessionValid[] __asm__("s_09506948");
extern const char msgSavedFiles[] __asm__("s_09506990");
extern const char msgPrevArrayDump[] __asm__("s_095069b4");
extern const CHBTraceInfo traceUpdTrkSessionView __asm__("d_09cdb458");
extern const CHBString dmsServiceName __asm__("d_09d76acc");
extern const CHBString tblTrkSessionView __asm__("d_09d76a9c");
extern const char msgTrksessionSize[] __asm__("s_095069e4");
extern const char querySequential[] __asm__("s_09506a20");
extern const char queryRandom[] __asm__("s_09506a70");
extern const char msgExecute[] __asm__("s_09506abc");

class CGMmePlaybackImpl;

class CGMmePlaybackDms {
public:
    int isSkipViewValid() const __asm__("FUN_08407520");
    int getCompleteSkipViewSize() const __asm__("FUN_08407532");
    unsigned long long getAbsoluteStoredSkipViewFile(int idx) const __asm__("FUN_08407844");
    int getNumPredecessors() const __asm__("FUN_08407470");
    int getNumSuccessors() const __asm__("FUN_084074ac");
    int getTracksessionSize() const __asm__("FUN_084074e8");
    int getRelativeTracksessionPos(const unsigned long long &fid) const __asm__("FUN_08407a24");
    int getPos() const { return mPos; }
    int getAbsoluteTracksessionPos(const unsigned long long &fid) const __asm__("FUN_084078f4");
    int storeSkipView(const int &pos, const int &count, const unsigned long long &fid) __asm__("FUN_08407cc4");
    unsigned long long getAbsoluteTracksessionFileId(int pos) const __asm__("FUN_08407b00");
    unsigned long long getRelativeTracksessionFileId(int offset) const __asm__("FUN_08407c20");
    void updTrkSessionView(const unsigned long long &id, const CTrkSessionView *view) __asm__("FUN_08408040");
    void updateTrackSessionViewPos() __asm__("FUN_08407660");
    void checkError(int err)
    {
        if (err == 2) {
            CGMmeZoneNotifyMsg *msg = CGMmeZoneNotifyMsg::create(CGMmeZoneNotifyEvent(1001, 0ULL));
            msg->m_target = &mDevCtrl->m_queue;
            msg->post();
        }
    }
    void fileChange(const CFileChangeEventData &data) __asm__("FUN_08407788");

    int m_0;
    CDMSFacade *mDmsFacade;
    CGMmePlaybackImpl *mOwner;
    CGMmeDevCtrlRef *mDevCtrl;
    int mHandle;
    CHBList<unsigned long long> mTrackSessionArray;
    CHBList<unsigned long long> mPrevTrackSessionArray;
    CDmsResultSet *mResult;
    int mTrackSessionValid;
    unsigned long long mCurrentFid;
    int mPos;
    int mPredecessors;
    int mSuccessors;
    int mSkipViewValid;
};

struct CFileChangeData {
    unsigned long long m_fid;
    unsigned m_8;
    int m_storedSkipViewIdx;
};

struct CMmeApiState {
    int m_pad0[4];
    int m_connected;
};

struct CGMmeZoneComponent {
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
    virtual void restartPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time);
    CGMmeDevCtrlRef *mDevCtrl;
    int mHandle;
    int isConnected() const { return ((const CMmeApiState *)mHandle)->m_connected; }
};

class CGMmePlaybackImpl : public CGMmeZoneComponent {
public:
    void notifyEvent(CGMmeZoneNotifyMsg *msg) __asm__("FUN_083fa7c8");
    void trackSessionViewUpdated() __asm__("FUN_083fa5c8");

private:
    void processFileChange(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6840");
    void onEvent4(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083fa61c");
    void onEvent21(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f69cc");
    void onEvent20(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083fa608");
    void onEvent10(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f69f8");
    void onEvent9(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6af8");
    void onEvent11(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6b5c");
    void processTracksessionChange(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6c48");
    void processMetadataAvailable(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f7a00");
    void processErrorEvent(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f7194");
    void onEvent50(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6ba0");
    void onEvent1004(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6e94");
    void onEvent1005(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f6f70");
    void onEvent8(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f7080");
    void onEvent42(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083f70d0");
    void checkError(int err) __asm__("FUN_083ff8e8");
    void handleError(int err) __asm__("FUN_083f6bfc");
    void skipOnPlay(const int &direction, const int &force) __asm__("FUN_083f793c");
    void doSetAutoPause(int pause) __asm__("FUN_083f79d8");
    const char *advSkipAbortName(int reason) __asm__("FUN_083f7154");
    void updateNextFileId() __asm__("FUN_083f8718");
    void updateAutoPlayInfo() __asm__("FUN_083fa27c");
    void setRandomMode(const int &mode) __asm__("FUN_083f9ba8");
    void setRepeatMode(const int &mode) __asm__("FUN_083f9e0c");
    void setScanMode(const int &mode) __asm__("FUN_083f9fac");
    void requestRandomMode(const int &mode) __asm__("FUN_083f9b30");
    void requestRepeatMode(const int &mode) __asm__("FUN_083f9c68");
    void requestScanMode(const int &mode) __asm__("FUN_083f9f70");

public:
    void triggerStop() __asm__("FUN_083f77a4");
    void skipPaused(const int &direction, const int &force) __asm__("FUN_083f7a98");
    void storePlayPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time) __asm__("FUN_083f7b6c");
    int doSetPlayPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time, int pause, int force) __asm__("FUN_083f7c6c");
    void setPosPaused(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time) __asm__("FUN_083f8000");
    void setPosPlaying(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time) __asm__("FUN_083f80a0");
    void updatePlayPosition() __asm__("FUN_083f83cc");
    void notifyFileEnd() __asm__("FUN_083f8488");
    void onPlayStarted() __asm__("FUN_083f8510");
    void onListFinished(const int &reason) __asm__("FUN_083f85c0");
    void skipRequested(const int &direction) __asm__("FUN_083f877c");
    void posRequested(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time) __asm__("FUN_083f8a6c");
    void skipExecute() __asm__("FUN_083f8bb4");
    void skipOnExecute() __asm__("FUN_083fb564");
    void triggerPause() __asm__("FUN_083faed8");
    void triggerPlay() __asm__("FUN_083fb188");
    void trackSessionData(const int &track, const int &length) __asm__("FUN_083fb8f4");
    void metadataList(const int &track, const int &length, const int &metadata) __asm__("FUN_083fbc3c");
    void metadata(const unsigned long long &msid, const CHBString &path, const int &metadata) __asm__("FUN_083fbe08");
    void skipFinished() __asm__("FUN_083f8c80");
    void updateSkipOffset() __asm__("FUN_083f8cf4");
    void trackSessionViewChanged() __asm__("FUN_083f8d3c");
    void saveTrackSessionState() __asm__("FUN_083f8e48");
    void updateTrackSessionView() __asm__("FUN_083f9598");
    void writeTrackSessionView() __asm__("FUN_083f9740");
    void pressButton(const int &button) __asm__("FUN_083f97c4");
    void setOutputAttributes(const unsigned long long &id, const COutputAttributes &attr) __asm__("FUN_083f99cc");
    void setVideoProperties(const int &format, const CVideoSettings &settings) __asm__("FUN_083f9a50");
    void createTrackSession(const CHBString &statement, int activate) __asm__("FUN_083f9cc8");
    void setPlayMode(const int &mode) __asm__("FUN_083f9ecc");
    void connected() __asm__("FUN_083fa134");
    void requestAutoPause(int pause) __asm__("FUN_083fa2e8");
    void onPauseReached() __asm__("FUN_083fa32c");
    void onFastSlowStarted() __asm__("FUN_083fa358");
    void onPlayResumed() __asm__("FUN_083fa418");
    void disconnected() __asm__("FUN_083fa484");
    void notifyPlayState(int state) __asm__("FUN_083fabe8");
    void checkPlayState() __asm__("FUN_083facd0");
    void continueFastSlow() __asm__("FUN_083fad3c");
    void continueNormalSpeed() __asm__("FUN_083fadb8");
    void triggerFastSlow(const int &direction, const int &speed) __asm__("FUN_083fae14");
    void init() __asm__("FUN_083fa000");
    void restoreTrackSession(const unsigned long long &id) __asm__("FUN_083f907c");
    int restore(const unsigned long long &id) __asm__("FUN_083f8ef4");
    void attachOutput(const unsigned long long &id) __asm__("FUN_083f98fc");
    void detachOutput(const unsigned long long &id) __asm__("FUN_083f9964");
    void deleteBookmark(const unsigned long long &id) __asm__("FUN_083f9508");
    void deleteTrackSession(const unsigned long long &id) __asm__("FUN_083f9234");
    void resumeBookmark(const unsigned long long &id) __asm__("FUN_083f944c");
    void resume(const unsigned long long &msid) __asm__("FUN_083f932c");
    void createBookmark(int type) __asm__("FUN_083f93b8");
    void errorNotPossible() __asm__("FUN_083f76d0");
    void errorNotConnected() __asm__("FUN_083f7718");
    void errorWrongState() __asm__("FUN_083f775c");
    void setRequestedModes(const int &f8, const int &fc) __asm__("FUN_083f811c");
    void showStopped() __asm__("FUN_083f8164");
    void showPlaying() __asm__("FUN_083f81a4");
    void showPlayingReset() __asm__("FUN_083f81e4");
    void showPaused() __asm__("FUN_083f8234");
    void markStopUnexpected() __asm__("FUN_083f8384");
    void mark160() __asm__("FUN_083f83a8");
    void showFastSlow() __asm__("FUN_083f82f4");
    void showStoppedReset() __asm__("FUN_083f8268");
    void requestFile(const unsigned long long &fid) __asm__("FUN_083f8a0c");
    void setTrackSession(const unsigned long long &id) __asm__("FUN_083f9100");

private:
    char m_pad0c[0x1c - 0x0c];
    CGMmePlaybackMainFSM mMainFSM;
    CGMmePlaybackSkipFSM mSkipFSM;
    char m_pad_22c[0x22c - 0x184 - sizeof(CGMmePlaybackSkipFSM)];
    CGMmePlaybackIf mPlaybackIf;
    CGMmePlaybackDms mDms;
    unsigned long long mTrackSessionId;
    int m_3f4;
    int m_3f8;
    int m_3fc;
    int m_400;
    int m_404;
    int mNeedToInvalidatePos;
    int mSkipActive;
    int m_410;
    unsigned long long m_414;
    int mConsecutiveNonplayableFiles;
    int m_420;
    CTrkSessionView m_trkSessionView;
    unsigned long long m_430;
    int mStopAdvancedSkip;
    unsigned long long mLastErrorFid;
    CFileChangeData mFileChangeData;
};

void CGMmePlaybackImpl::processTracksessionChange(const CGMmeZoneNotifyEvent &ev)
{
    CHBTrace trace(&traceProcessTracksessionChange);
    if (ev.m_data != mTrackSessionId) {
        mTrackSessionId = ev.m_data;
        unsigned repeat;
        int err = mmeGetRepeat(mHandle, &repeat);
        if (err == 0) {
            CGMmeZoneNotifyEvent e(9, repeat);
            onEvent9(e);
        } else {
            checkError(err);
        }
        unsigned random;
        err = mmeGetRandom(mHandle, &random);
        if (err == 0) {
            CGMmeZoneNotifyEvent e(10, random);
            onEvent10(e);
        } else {
            checkError(err);
        }
        if (mMainFSM.m_playMode == 0) {
            mSkipFSM.m_a0 = 0;
            mDms.updTrkSessionView(mTrackSessionId, &m_trkSessionView);
        }
    }
    mPlaybackIf.updateTrackSession(mTrackSessionId);
    m_400 = 0;
    CPlayStatus status;
    int err = mmeTrksessionviewGetInfo(mHandle, 0, 0, &status);
    if (err == 0) {
        mMainFSM.setStatus(status.m_info);
        if (mPlaybackIf.getState() == 2 && mMainFSM.getDevicePlayState() != 7)
            mMainFSM.devTimePos();
        if (mMainFSM.getDevicePlaylistLen() == 0 && mMainFSM.getPlayMode() == 0) {
            mSkipFSM.abort();
            trace.info(msgResetSkipCounterTs);
            mConsecutiveNonplayableFiles = 0;
            mFileChangeData.m_storedSkipViewIdx = 0;
            mSkipFSM.setSkipCounter(0);
            mPlaybackIf.notifyError(1, 11, 0ULL);
            mPlaybackIf.notifyEvent(4, s_noFileId, mTrackSessionId);
            if (int e = mmeStop(mHandle))
                handleError(e);
            mMainFSM.setRequestedPlayState(7);
        }
    } else {
        checkError(err);
    }
}

void CGMmePlaybackImpl::processErrorEvent(const CGMmeZoneNotifyEvent &ev)
{
    CHBTrace trace(&traceProcessErrorEvent);
    int needToInvalidatePos = 0;
    int errorType = 4;
    const unsigned long long &fid = ev.m_error.m_fid;
    switch (ev.m_error.m_reason) {
    case 1:
        errorType = 0;
        break;
    case 4:
        errorType = 20;
        break;
    case 5:
        errorType = 27;
        break;
    case 6:
        errorType = 22;
        break;
    case 7:
        errorType = 16;
        break;
    case 8:
        errorType = 12;
        needToInvalidatePos = 1;
        mLastErrorFid = fid;
        break;
    case 9:
        errorType = 28;
        break;
    case 2:
        errorType = 13;
        needToInvalidatePos = 1;
        mLastErrorFid = fid;
        break;
    case 3:
        errorType = 11;
        break;
    case 10:
        errorType = 23;
        needToInvalidatePos = 1;
        mLastErrorFid = fid;
        break;
    case 11:
        errorType = 18;
        needToInvalidatePos = 1;
        break;
    case 12:
        errorType = 29;
        break;
    case 13:
        errorType = 30;
        break;
    case 14:
        errorType = 21;
        needToInvalidatePos = 1;
        mLastErrorFid = fid;
        break;
    case 15:
        errorType = 31;
        break;
    case 16:
        errorType = 32;
        break;
    case 17:
        errorType = 9;
        break;
    case 18:
        errorType = 33;
        break;
    case 19:
        errorType = 34;
        break;
    case 20:
        errorType = 35;
        break;
    }
    if (mMainFSM.getDeviceFileId() == fid && needToInvalidatePos)
        mNeedToInvalidatePos = 1;
    if (errorType != 4) {
        trace.info(msgErrorState, mDevCtrl->getConfig().getEnhancedSkipEnabled(), needToInvalidatePos,
                   mMainFSM.getDevicePlayState(), mMainFSM.getLastStopReceivedWasUnexpected(),
                   (int)mMainFSM.getDeviceFileId(), mMainFSM.getRequestedPlayState());
        if (mDevCtrl->getConfig().getEnhancedSkipEnabled() && needToInvalidatePos
            && mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles()
            && (mMainFSM.getLastStopReceivedWasUnexpected() || mMainFSM.getRequestedPlayState() != 7)) {
            if (g_traceAdvancedSkip)
                trace.info(msgPlayMode, mMainFSM.getPlayMode(), mConsecutiveNonplayableFiles,
                           mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles(), mMainFSM.getDevicePlaylistLen());
            if (mMainFSM.getPlayMode() == 0
                && (mConsecutiveNonplayableFiles < mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles()
                    || mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles() < 0)
                && mMainFSM.getDevicePlaylistLen() > 0 && (mStopAdvancedSkip & 1) == 0) {
                trace.info(msgSkipNotPlayable, (int)mLastErrorFid);
                trace.info(msgFileChangeData, (int)mFileChangeData.m_fid, (int)mLastErrorFid);
                if (mConsecutiveNonplayableFiles == 0 && mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles() > 0
                    && mFileChangeData.m_fid != fid) {
                    trace.info(msgStoreSkipView);
                    mFileChangeData.m_storedSkipViewIdx = mDms.storeSkipView(mDms.getAbsoluteTracksessionPos(fid),
                        mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles(), mLastErrorFid);
                } else if (mConsecutiveNonplayableFiles == 0
                           && mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles() < 0
                           && mFileChangeData.m_fid != fid) {
                    trace.info(msgStoreSkipView);
                    mFileChangeData.m_storedSkipViewIdx = mDms.storeSkipView(mDms.getAbsoluteTracksessionPos(fid),
                        s_defaultSkipViewSize, mLastErrorFid);
                }
                mFileChangeData.m_fid = 0;
                mFileChangeData.m_8 = 0;
                mNeedToInvalidatePos = 1;
                mConsecutiveNonplayableFiles++;
                if (mSkipFSM.getSkipCounter() == 0)
                    mSkipFSM.setSkipCounter(1);
                int abortReason = 0;
                int abort = 0;
                while (!abort) {
                    if (!mDms.isSkipViewValid()) {
                        abortReason = 1;
                        abort = 1;
                        break;
                    }
                    trace.info(msgSkipViewSize, mDms.getCompleteSkipViewSize());
                    if (mConsecutiveNonplayableFiles > mDms.getCompleteSkipViewSize()) {
                        abortReason = 2;
                        abort = 1;
                        break;
                    }
                    if (mDms.getAbsoluteStoredSkipViewFile(mConsecutiveNonplayableFiles) == 0) {
                        abortReason = 3;
                        abort = 1;
                    }
                    break;
                }
                if (!abort) {
                    trace.info(msgSkipToFid, (int)mDms.getAbsoluteStoredSkipViewFile(mConsecutiveNonplayableFiles));
                    mSkipFSM.notPlayable(mDms.getAbsoluteStoredSkipViewFile(mConsecutiveNonplayableFiles));
                    mSkipActive = 1;
                    trace.info(msgConsecutive, mConsecutiveNonplayableFiles);
                } else {
                    trace.info(msgSkipAborted, advSkipAbortName(abortReason));
                    mSkipFSM.abort();
                    mSkipActive = 0;
                }
            } else {
                trace.info(msgSkipAbort1);
                mSkipActive = 0;
                mSkipFSM.abort();
            }
        } else {
            trace.info(msgSkipAbort2);
            mSkipFSM.abort();
            mSkipActive = 0;
        }
        mPlaybackIf.notifyError(1, errorType, fid);
        if (mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles() < 0 && mConsecutiveNonplayableFiles > 4) {
            trace.info(msgSetSkipCounter);
            mConsecutiveNonplayableFiles = 0;
            mFileChangeData.m_storedSkipViewIdx = 0;
            mSkipFSM.m_skipCounter = 0;
        }
        trace.info(msgStoredSkipViewFile, mFileChangeData.m_storedSkipViewIdx,
                   (int)mDms.getAbsoluteStoredSkipViewFile(mFileChangeData.m_storedSkipViewIdx - 1), (int)mLastErrorFid);
        if (mDms.getAbsoluteStoredSkipViewFile(mFileChangeData.m_storedSkipViewIdx - 1) == mLastErrorFid) {
            trace.info(msgResetSkipCounter);
            mConsecutiveNonplayableFiles = 0;
            mFileChangeData.m_storedSkipViewIdx = 0;
            mSkipFSM.m_skipCounter = 0;
        }
    }
}

void CGMmePlaybackImpl::processMetadataAvailable(const CGMmeZoneNotifyEvent &ev)
{
    CHBTrace trace(&traceProcessMetadataAvailable);
    trace.info(msgAutoPause, mMainFSM.getAutoPause());
    doSetAutoPause(mMainFSM.getAutoPause() ^ 1);
    mPlaybackIf.notifyEvent(5, mMainFSM.getDeviceFileId(), mMainFSM.getPlayedFileId());
}

void CGMmePlaybackImpl::notifyEvent(CGMmeZoneNotifyMsg *msg)
{
    CGMmeZoneNotifyEvent &ev = msg->event();
    switch (ev.m_type) {
    case 1:
        mMainFSM.setNewFileId(ev.m_fileId);
        mMainFSM.devTimePos();
        mConsecutiveNonplayableFiles = 0;
        mFileChangeData.m_storedSkipViewIdx = 0;
        mSkipFSM.m_skipCounter = 0;
        break;
    case 2:
        processFileChange(ev);
        break;
    case 4:
        onEvent4(ev);
        break;
    case 21:
        onEvent21(ev);
        break;
    case 20:
        onEvent20(ev);
        break;
    case 10:
        onEvent10(ev);
        break;
    case 9:
        onEvent9(ev);
        break;
    case 11:
        onEvent11(ev);
        break;
    case 5:
        m_414 = ev.m_data;
        if (mMainFSM.getDeviceFileId() != 0)
            mMainFSM.devFileEnd();
        mMainFSM.devListEnd(0);
        break;
    case 45:
        m_414 = ev.m_data;
        if (!mSkipActive) {
            mMainFSM.devListEnd(1);
            mSkipActive = 0;
        }
        break;
    case 37:
        processTracksessionChange(ev);
        break;
    case 41:
        processMetadataAvailable(ev);
        break;
    case 22:
        processErrorEvent(ev);
        break;
    case 50:
        onEvent50(ev);
        break;
    case 1004:
        onEvent1004(ev);
        break;
    case 1005:
        onEvent1005(ev);
        break;
    case 8:
        onEvent8(ev);
        break;
    case 42:
    case 43:
    case 44:
        onEvent42(ev);
        break;
    case 1003:
        mStopAdvancedSkip = (int)ev.m_data;
        break;
    }
}

void CGMmePlaybackImpl::onEvent21(const CGMmeZoneNotifyEvent &ev)
{
    if (m_3fc == 0)
        mMainFSM.devPlayAutoPaused();
    m_3fc = 0;
}

void CGMmePlaybackImpl::onEvent10(const CGMmeZoneNotifyEvent &ev)
{
    int value = (int)ev.m_data;
    int mode = 0;
    switch (value) {
    case 1:
        if (mMainFSM.m_playMode == 0)
            mode = 1;
        else
            mode = 103;
        break;
    case 3:
        mode = 100;
        break;
    case 4:
        mode = 101;
        break;
    case 2:
        mode = 102;
        break;
    default:
        mode = 0;
        break;
    }
    mPlaybackIf.setRandomMode(mode);
    m_trkSessionView.m_random = mode;
    CPlayStatus status;
    int err = mmeTrksessionviewGetInfo(mHandle, 0, 0, &status);
    if (err == 0) {
        mMainFSM.setStatus(status.m_info);
        if (mPlaybackIf.getState() == 2 && mMainFSM.getDevicePlayState() != 7)
            mMainFSM.devTimePos();
    } else {
        checkError(err);
    }
    if (mMainFSM.m_playMode == 0) {
        mSkipFSM.m_a0 = 0;
        mDms.updTrkSessionView(mTrackSessionId, &m_trkSessionView);
    }
}

void CGMmePlaybackImpl::onEvent9(const CGMmeZoneNotifyEvent &ev)
{
    int value = (int)ev.m_data;
    int mode = 0;
    switch (value) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 1;
        break;
    case 3:
        mode = 100;
        break;
    case 4:
        mode = 101;
        break;
    default:
        mode = 0;
        break;
    }
    mPlaybackIf.setRepeatMode(mode);
    m_trkSessionView.m_repeat = mode;
}

void CGMmePlaybackImpl::onEvent11(const CGMmeZoneNotifyEvent &ev)
{
    int mode = ev.m_data > 0;
    mPlaybackIf.setScanMode(mode);
    m_trkSessionView.m_scan = mode;
}

void CGMmePlaybackImpl::onEvent50(const CGMmeZoneNotifyEvent &ev)
{
    int errorType = 4;
    switch ((int)ev.m_data) {
    case 1:
        errorType = 39;
        break;
    case 2:
        errorType = 40;
        break;
    }
    if (errorType != 4)
        mPlaybackIf.notifyError(1, errorType, 0ULL);
}

void CGMmePlaybackImpl::handleError(int err)
{
    checkError(err);
    mPlaybackIf.notifyError(1, 0, 0ULL);
}

void CGMmePlaybackImpl::skipOnPlay(const int &direction, const int &force)
{
    if (mDevCtrl->getConfig().getEnhancedSkipEnabled() && mMainFSM.getPlayMode() == 0) {
        if (force)
            mSkipFSM.forceskip(direction);
        else
            mSkipFSM.skip(direction);
        return;
    }
    int err;
    if (direction == 0)
        err = mmeNext(mHandle);
    else
        err = mmePrev(mHandle);
    if (err == 0)
        m_3f4 = 1;
    else
        handleError(err);
}

void CGMmePlaybackImpl::processFileChange(const CGMmeZoneNotifyEvent &ev)
{
    CHBTrace trace(&traceProcessFileChange);
    if (m_3f4 == 0)
        mMainFSM.devFileEnd();
    m_3f4 = 0;
    const CFileChangeEventData &data = ev.m_fileChange;
    mMainFSM.setFileChange(data);
    if (mMainFSM.getPlayMode() == 0 && mConsecutiveNonplayableFiles == 0
        && mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles()
        && mDevCtrl->getConfig().getEnhancedSkipEnabled() && mFileChangeData.m_fid > 0
        && (mStopAdvancedSkip & 1) == 0 && mMainFSM.getDevicePlaylistLen() > 0) {
        mFileChangeData.m_fid = data.m_fid;
        mFileChangeData.m_8 = mDms.getAbsoluteTracksessionPos(mFileChangeData.m_fid);
        trace.info(msgSavedFid, (int)mFileChangeData.m_fid, mFileChangeData.m_8);
        mFileChangeData.m_storedSkipViewIdx = mDms.storeSkipView(mFileChangeData.m_8,
            mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles(), mFileChangeData.m_fid);
    }
    mMainFSM.devFilePos(data.m_fid);
    mDms.fileChange(data);
    mSkipFSM.filePos(data.m_fid);
    m_430 = data.m_24;
    mStopAdvancedSkip = data.m_stopAdvancedSkip;
    mSkipActive = 0;
}

void CGMmePlaybackImpl::onEvent1004(const CGMmeZoneNotifyEvent &ev)
{
    CAudioFormatEventData data;
    memcpy(&data, ev.m_raw, sizeof data);
    CAudioInfo info;
    info.m_name = CHBString(data.m_name);
    info.m_4 = data.m_20;
    info.m_bitrate = data.m_bitrate >> 10;
    switch (data.m_channels) {
    case 1:
        info.m_channels = 1;
        break;
    case 2:
        info.m_channels = 2;
        break;
    default:
        info.m_channels = 0;
        break;
    }
    info.m_8 = data.m_2c;
    switch (data.m_codec) {
    case 8:
        info.m_codec = 1;
        break;
    case 9:
        info.m_codec = 2;
        break;
    case 10:
        info.m_codec = 3;
        break;
    case 11:
        info.m_codec = 4;
        break;
    default:
        info.m_codec = 0;
        break;
    }
    mPlaybackIf.setAudioInfo(info);
}

void CGMmePlaybackImpl::onEvent1005(const CGMmeZoneNotifyEvent &ev)
{
    CVideoFormatEventData data;
    memcpy(&data, ev.m_raw, sizeof data);
    if (data.m_valid) {
        CVideoInfo info;
        info.m_name = CHBString(data.m_name);
        info.m_4 = data.m_24;
        info.m_8 = data.m_28;
        switch (data.m_30) {
        case 1:
            info.m_c = 1;
            break;
        case 0:
            info.m_c = 2;
            break;
        default:
            info.m_c = 0;
            break;
        }
        switch (data.m_34) {
        case 1:
            info.m_aspect = 3;
            break;
        case 2:
            info.m_aspect = 4;
            break;
        default:
            if (data.m_width * 9 == data.m_height * 16)
                info.m_aspect = 2;
            else if (data.m_width * 3 == data.m_height * 4)
                info.m_aspect = 1;
            else
                info.m_aspect = 0;
            break;
        }
        mPlaybackIf.setVideoInfo(info);
    } else {
        mPlaybackIf.resetVideoInfo();
    }
}

void CGMmePlaybackImpl::onEvent8(const CGMmeZoneNotifyEvent &ev)
{
    CTimeEventData data;
    memcpy(&data, ev.m_raw, sizeof data);
    CTimeInfo info;
    info.m_0 = data.m_8;
    info.m_4 = data.m_c;
    info.m_8 = data.m_10;
    info.m_c = data.m_14;
    info.m_10 = data.m_18;
    mPlaybackIf.setTimeInfo(info);
}

void CGMmePlaybackImpl::onEvent42(const CGMmeZoneNotifyEvent &ev)
{
    unsigned long long data = ev.m_data;
    switch (ev.m_type) {
    case 42:
        mPlaybackIf.notifyListEvent(0, data);
        break;
    case 43:
        mPlaybackIf.notifyListEvent(1, data);
        break;
    case 44:
        mPlaybackIf.notifyListEvent(2, data);
        break;
    }
}

const char *CGMmePlaybackImpl::advSkipAbortName(int reason)
{
    const char *name;
    switch (reason) {
    case 2:
        name = nameSkipOutOfRange;
        break;
    case 1:
        name = nameStoreViewFailed;
        break;
    case 3:
        name = nameNoValidFid;
        break;
    default:
        name = nameUnknownAbort;
        break;
    }
    return name;
}

void CGMmePlaybackImpl::onEvent4(const CGMmeZoneNotifyEvent &ev)
{
    int state = (int)ev.m_data;
    if ((state == 2 || state == 3) && m_3f8) {
        m_3f8 = 0;
        return;
    }
    bool notify = true;
    if (m_420)
        if (state == 2
        && (mMainFSM.getDevicePlayState() == 4 || mMainFSM.getDevicePlayState() == 5
            || mMainFSM.getDevicePlayState() == 8 || mMainFSM.getDevicePlayState() == 9))
        notify = false;
    m_420 = 0;
    switch (state) {
    case 2:
        mPlaybackIf.setPlayState(0);
        break;
    case 3:
        mPlaybackIf.setPlayState(1);
        break;
    case 7:
        mPlaybackIf.setPlayState(2);
        break;
    case 4:
        mPlaybackIf.setPlayState(3);
        break;
    case 5:
        mPlaybackIf.setPlayState(4);
        break;
    case 8:
        mPlaybackIf.setPlayState(5);
        break;
    case 9:
        mPlaybackIf.setPlayState(6);
        break;
    }
    int oldFast = mMainFSM.getFast();
    mMainFSM.setDevicePlayState(state);
    mMainFSM.setDeviceSpeed(absValue(ev.m_fileId.m_hi));
    if (state == 7)
        m_3f8 = 0;
    if (notify)
        mMainFSM.devPlayState(state);
    if (mMainFSM.getFast() != oldFast) {
        updateNextFileId();
        updateAutoPlayInfo();
    }
}

void CGMmePlaybackIf::updateTrackSession(const unsigned long long &id)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgTrackSessionId, m_name.c_str(), id);
    onUpdateTrackSession(id);
}

void CGMmePlaybackIf::notifyError(const int &type, const int &reason, const unsigned long long &data)
{
    CHBTrace trace(&traceNotifyError);
    trace.warning(msgNotifyError, m_name.c_str(), errorTypeName(type), errorReasonName(reason), data);
    onNotifyError(type, reason, data);
}

void CGMmePlaybackIf::notifyEvent(const int &event, const unsigned long long &fileId, const unsigned long long &playedFileId)
{
    CHBTrace trace(&traceNotifyEvent);
    trace.info(msgNotifyEvent, m_name.c_str(), playEventName(event), fileId, playedFileId);
    onNotifyEvent(event, fileId, playedFileId);
}

void CGMmePlaybackImpl::checkError(int err)
{
    if (err == 2) {
        CGMmeZoneNotifyMsg *msg = CGMmeZoneNotifyMsg::create(CGMmeZoneNotifyEvent(1001, 0ULL));
        msg->m_target = &mDevCtrl->m_queue;
        msg->post();
    }
}

unsigned long long CGMmePlaybackDms::getAbsoluteStoredSkipViewFile(int idx) const
{
    CHBTrace trace(&traceGetStoredSkipViewFile);
    unsigned long long fid = 0;
    trace.info(msgPrevArraySize, mPrevTrackSessionArray.count(), idx);
    if (idx < 0)
        return 0;
    if (idx < mPrevTrackSessionArray.count() && mPrevTrackSessionArray.count() > 0 && mSkipViewValid) {
        trace.info(msgPrevArrayEntry, idx, (int)mPrevTrackSessionArray[idx]);
        fid = mPrevTrackSessionArray[idx];
    }
    return fid;
}

int CGMmePlaybackDms::getAbsoluteTracksessionPos(const unsigned long long &fid) const
{
    CHBTrace trace(&traceGetTracksessionPos);
    unsigned long long id = fid;
    int pos = s_invalidPos;
    if (id == 0)
        return pos;
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        for (int i = 0; i < mTrackSessionArray.count(); i++) {
            if (fid == mTrackSessionArray[i]) {
                pos = i;
                break;
            }
        }
    } else if (mResult && mResult->count()) {
        int lo = (int)fid;
        for (unsigned i = 0; i < mResult->count(); i++) {
            if (lo == mResult->get(i, 0).toUInt()) {
                pos = i;
                break;
            }
        }
    }
    if (pos <= 0)
        pos = s_invalidPos;
    trace.info(msgFidHasPos, (int)fid, pos);
    return pos;
}

int CGMmePlaybackDms::getNumPredecessors() const
{
    int count = 0;
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        if (mTrackSessionArray.count() > 0)
            count = mPredecessors;
    } else if (mTrackSessionValid && mResult) {
        count = mPredecessors;
    }
    return count;
}

int CGMmePlaybackDms::getNumSuccessors() const
{
    int count = 0;
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        if (mTrackSessionArray.count() > 0)
            count = mSuccessors;
    } else if (mTrackSessionValid && mResult) {
        count = mSuccessors;
    }
    return count;
}

int CGMmePlaybackDms::getRelativeTracksessionPos(const unsigned long long &fid) const
{
    int pos = s_invalidPos;
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        for (int i = 0; i < mTrackSessionArray.count(); i++) {
            if (fid == mTrackSessionArray[i]) {
                pos = i - mPos;
                break;
            }
        }
    } else if (mTrackSessionValid && mResult) {
        int lo = (int)fid;
        for (unsigned i = 0; i < mResult->count(); i++) {
            if (lo == mResult->get(i, 0).toUInt()) {
                pos = i - mPos;
                break;
            }
        }
    }
    return pos;
}

int CGMmePlaybackDms::storeSkipView(const int &pos, const int &count, const unsigned long long &fid)
{
    CHBTrace trace(&traceStoreSkipView);
    mSkipViewValid = 0;
    int saved = 0;
    int result = 0;
    unsigned long long cur = 0;
    if (count <= 0)
        return 0;
    int start;
    if (s_invalidPos != pos && pos > 0) {
        trace.info(msgPlayPosValid, pos);
        start = pos;
    } else {
        start = getAbsoluteTracksessionPos(fid);
        if (s_invalidPos == start || pos > 0)
            start = 0;
        trace.info(msgPlayPosInvalid, start);
    }
    mPrevTrackSessionArray.resize(0, 0ULL);
    trace.info(msgFileIdAtPos, (int)getAbsoluteTracksessionFileId(start));
    if (fid != getAbsoluteTracksessionFileId(start)) {
        mPrevTrackSessionArray.reserve(count);
        mPrevTrackSessionArray.append(fid);
        saved = 1;
    } else {
        mPrevTrackSessionArray.reserve(count);
        trace.info(msgPrevArrayCount, mPrevTrackSessionArray.count());
    }
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        for (int i = start; i < start + count - saved; i++) {
            if (i < mTrackSessionArray.count()) {
                cur = getAbsoluteTracksessionFileId(i);
                if (cur != 0) {
                    mPrevTrackSessionArray.append(cur);
                } else {
                    mPrevTrackSessionArray.resize(0, 0ULL);
                    break;
                }
            } else {
                if (i % mTrackSessionArray.count() >= start) {
                    trace.info(msgAllFilesSaved);
                    break;
                }
                cur = getAbsoluteTracksessionFileId(i % mTrackSessionArray.count());
                if (cur != 0) {
                    mPrevTrackSessionArray.append(cur);
                } else {
                    mPrevTrackSessionArray.resize(0, 0ULL);
                    break;
                }
            }
        }
    } else if (mResult) {
        int viewSize = mResult->count();
        if (viewSize) {
            for (int i = start; i < start + count - saved; i++) {
                if (i < viewSize) {
                    cur = mResult->get(i, 0).toUInt64();
                    if (cur != 0)
                        mPrevTrackSessionArray.append(cur);
                    else
                        break;
                } else {
                    if (i % viewSize >= start) {
                        trace.info(msgAllFilesSaved);
                        break;
                    }
                    cur = mResult->get((unsigned)i % viewSize, 0).toUInt64();
                    if (cur != 0)
                        mPrevTrackSessionArray.append(cur);
                    else
                        break;
                }
            }
        } else {
            trace.warning(msgViewSizeZero);
        }
    } else {
        trace.warning(msgTrackSessionValid, mTrackSessionValid);
    }
    mPrevTrackSessionArray.squeeze();
    if (mPrevTrackSessionArray.count() > 1) {
        mSkipViewValid = 1;
        result = mPrevTrackSessionArray.count();
        trace.info(msgSavedFiles, result);
    }
    if (g_traceAdvancedSkip) {
        for (int i = 0; i < mPrevTrackSessionArray.count(); i++)
            trace.info(msgPrevArrayDump, i, (int)mPrevTrackSessionArray[i]);
    }
    return result;
}

void CGMmePlaybackDms::updTrkSessionView(const unsigned long long &id, const CTrkSessionView *view)
{
    CHBTrace trace(&traceUpdTrkSessionView);
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        CPlayStatus status;
        int err = mmeTrksessionviewGetInfo(mHandle, 0, 0, &status);
        if (err == 0) {
            mTrackSessionArray.reserve(status.m_info[1]);
            mTrackSessionArray.resize(0, 0ULL);
            int delivered = 0;
            long long *fids = new long long[status.m_info[1]];
            err = mmeGetTrackSessionFiles(mHandle, fids, 0, status.m_info[1], &delivered);
            if (err == 0) {
                trace.info(msgTrksessionSize, status.m_info[1], delivered);
                for (int i = 0; i < delivered; i++)
                    mTrackSessionArray.append(fids[i]);
            } else {
                checkError(err);
            }
            if (fids)
                delete[] fids;
            mTrackSessionArray.squeeze();
        } else {
            checkError(err);
        }
        updateTrackSessionViewPos();
        mOwner->trackSessionViewUpdated();
    } else {
        if (mDmsFacade == 0)
            mDmsFacade = getDmsFacade(dmsServiceName);
        CHBString query;
        CDmsStringList deps;
        if (view->m_random == 0)
            query.format(querySequential, id);
        else
            query.format(queryRandom, id);
        deps.append(tblTrkSessionView);
        trace.info(msgExecute, query.c_str());
        if (mDmsFacade) {
            if (mResult)
                mResult->vf4();
            mResult = (CDmsResultSet *)mDmsFacade->selectQuery(this, query, 0, -1, deps, 0, 0, -1);
        }
        mTrackSessionValid = 0;
    }
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceSkipTrigger __asm__("d_09cdb3e4");
extern const char *const skipStateNames[] __asm__("d_09505ba8");
extern const char skipFileName[] __asm__("s_09505808");
extern const char skipClassName[] __asm__("s_095058f4");
extern const char skipMsgTrigger[] __asm__("s_09505a4c");
extern const char skipMsgIllegalCall[] __asm__("s_095058c0");
extern const char skipMsgTransition[] __asm__("s_0950585c");
extern const char skipMsgNotProcessed[] __asm__("s_0950590c");
extern const char nameAbort[] __asm__("s_09505a78");
extern const char nameNotPlayable[] __asm__("s_09505a84");
extern const char nameFilePos[] __asm__("s_09505a98");
extern const char nameWaitIdle_7[] __asm__("s_09505788");
extern const char nameGMmePlaybackSkip_0[] __asm__("s_0950576c");
extern const char nameIdle_4[] __asm__("s_09505780");
extern const char nameRequested_8[] __asm__("s_09505794");
extern const char nameRequestExecute_153[] __asm__("s_095057a0");
extern const char nameRequestNotPlayable_159[] __asm__("s_095057c8");
extern const char nameWaitRequested_9[] __asm__("s_095057e0");
extern const char nameQueue_10[] __asm__("s_095057f0");

extern const CHBTraceInfo traceSkipState __asm__("d_09cdb3f0");
extern const int skipStateParents[] __asm__("d_09505bd0");
extern const char skipMsgExiting[] __asm__("s_09505824");
extern const char skipMsgEntering[] __asm__("s_09505848");
extern const char skipMsgUndefinedState[] __asm__("s_09505838");

bool CGMmePlaybackSkipFSM::isInState(int state)
{
    bool found = state == GMmePlaybackSkip_0;
    int s = m_state;
    while (!found && s != Undefined) {
        if (state == s)
            found = true;
        s = skipStateParents[s];
    }
    return found;
}

void CGMmePlaybackSkipFSM::exitState(const int state)
{
    CHBTrace trace(&traceSkipState);
    if (m_activeSubstate[state] != Undefined)
        exitState(m_activeSubstate[state]);
    trace.info(skipMsgExiting, skipStateNames[state]);
    switch (state) {
    case GMmePlaybackSkip_0:
        m_activeSubstate[state] = Idle_4;
        break;
    case Requested_8:
        m_activeSubstate[state] = RequestExecute_153;
        break;
    case Undefined:
        hbErrorMsg(1441, skipFileName, skipMsgUndefinedState);
        break;
    }
}

void CGMmePlaybackSkipFSM::enterState(const int state)
{
    CHBTrace trace(&traceSkipState);
    trace.info(skipMsgEntering, skipStateNames[state]);
    switch (state) {
    case Idle_4:
        m_actions->vf6();
        break;
    case WaitIdle_7:
        break;
    case Requested_8:
        break;
    case RequestExecute_153:
        m_actions->vf4();
        break;
    case RequestDelayed_154:
        break;
    case RequestNotPlayable_159:
        postEvent(2);
        break;
    case WaitRequested_9:
        break;
    case Queue_10:
        break;
    case Undefined:
        hbErrorMsg(1371, skipFileName, skipMsgUndefinedState);
        break;
    }
    if (m_activeSubstate[state] == Undefined)
        m_state = state;
    else
        enterState(m_activeSubstate[state]);
}

void CGMmePlaybackSkipFSM::transition(int parent, int from, int to)
{
    CHBTrace trace(&traceSkipTrigger);
    trace.info(skipMsgTransition, skipStateNames[from], skipStateNames[to], skipStateNames[parent]);
    exitState(from);
    enterState(to);
    m_activeSubstate[parent] = to;
}

void CGMmePlaybackSkipFSM::abort()
{
    CHBTrace trace(&traceSkipTrigger);
    trace.info(skipMsgTrigger, nameAbort);
    if (m_state == Undefined) {
        hbAssertFailed(585, skipFileName);
    } else if (m_inAction) {
        CHBFormatString msg(skipMsgIllegalCall, skipClassName, nameAbort);
        hbErrorMsg(588, skipFileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(WaitIdle_7)) {
                transition(GMmePlaybackSkip_0, WaitIdle_7, Idle_4);
            } else if (isInState(Queue_10)) {
                transition(GMmePlaybackSkip_0, Queue_10, Idle_4);
            } else if (isInState(WaitRequested_9)) {
                transition(GMmePlaybackSkip_0, WaitRequested_9, Idle_4);
            } else if (isInState(Requested_8)) {
                transition(GMmePlaybackSkip_0, Requested_8, Idle_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(skipMsgNotProcessed, skipStateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackSkipFSM::notPlayable(const unsigned long long &fid)
{
    CHBTrace trace(&traceSkipTrigger);
    trace.info(skipMsgTrigger, nameNotPlayable);
    if (m_state == Undefined) {
        hbAssertFailed(949, skipFileName);
    } else if (m_inAction) {
        CHBFormatString msg(skipMsgIllegalCall, skipClassName, nameNotPlayable);
        hbErrorMsg(952, skipFileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(RequestExecute_153)) {
                trace.info(skipMsgTransition, nameRequestExecute_153, nameRequestNotPlayable_159, nameRequested_8);
                exitState(RequestExecute_153);
                m_actions->onNotPlayable(fid);
                enterState(RequestNotPlayable_159);
                m_activeSubstate[Requested_8] = RequestNotPlayable_159;
            } else if (isInState(Queue_10)) {
                trace.info(skipMsgTransition, nameQueue_10, nameRequested_8, nameGMmePlaybackSkip_0);
                exitState(Queue_10);
                m_actions->onNotPlayable(fid);
                enterState(Requested_8);
                m_activeSubstate[GMmePlaybackSkip_0] = Requested_8;
            } else if (isInState(Idle_4)) {
                trace.info(skipMsgTransition, nameIdle_4, nameRequested_8, nameGMmePlaybackSkip_0);
                exitState(Idle_4);
                m_actions->onNotPlayable(fid);
                enterState(Requested_8);
                m_activeSubstate[GMmePlaybackSkip_0] = Requested_8;
            } else if (isInState(WaitRequested_9)) {
                trace.info(skipMsgTransition, nameWaitRequested_9, nameRequested_8, nameGMmePlaybackSkip_0);
                exitState(WaitRequested_9);
                m_actions->onNotPlayable(fid);
                enterState(Requested_8);
                m_activeSubstate[GMmePlaybackSkip_0] = Requested_8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(skipMsgNotProcessed, skipStateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo traceTrigger __asm__("d_09cdb400");
extern const char *const stateNames[] __asm__("d_095064f0");
extern const char fileName[] __asm__("s_09505fc4");
extern const char className[] __asm__("s_09506080");
extern const char msgTrigger[] __asm__("s_0950610c");
extern const char msgIllegalCall[] __asm__("s_0950604c");
extern const char msgTransition[] __asm__("s_09506098");
extern const char msgNotProcessed[] __asm__("s_095060c0");
extern const char nameDevFileEnd[] __asm__("s_09506124");
extern const char nameDevTimePos[] __asm__("s_09506134");
extern const char nameDevListEnd[] __asm__("s_09506300");
extern const char namePause_1[] __asm__("s_09505dc0");
extern const char namePauseRequested_35[] __asm__("s_09505dd8");
extern const char namePauseConfirmed_51[] __asm__("s_09505dec");
extern const char namePauseRequestObsolete_164[] __asm__("s_09505e18");
extern const char namePlay_2[] __asm__("s_09505e4c");
extern const char namePlayRequested_50[] __asm__("s_09505e54");
extern const char namePlayConfirmed_51[] __asm__("s_09505e68");
extern const char namePlayOnHold_105[] __asm__("s_09505e8c");
extern const char namePlayExpectStop_132[] __asm__("s_09505e9c");
extern const char namePlayUnexpectedStop_139[] __asm__("s_09505eb0");
extern const char namePlayRequestObsolete_142[] __asm__("s_09505ec8");
extern const char nameFastSlow_3[] __asm__("s_09505ef8");
extern const char nameFastSlowRequested_37[] __asm__("s_09505f04");
extern const char nameFastSlowConfirmed_38[] __asm__("s_09505f1c");
extern const char nameFastSlowExpectStop_136[] __asm__("s_09505f5c");
extern const char nameFastSlowUnexpectedPlay_238[] __asm__("s_09505f90");
extern const char msgTimerExpired[] __asm__("s_09506004");
extern const char nameStopPendingCheck[] __asm__("s_095060dc");
extern const char nameOnTimerStopPendingCheck[] __asm__("s_095060f0");
extern const char nameContinuePlay[] __asm__("s_09506144");
extern const char nameGMmePlaybackMain_0[] __asm__("s_09505d28");
extern const char nameRoot_0[] __asm__("s_09505d3c");
extern const char nameNormalOperation_1[] __asm__("s_09505d6c");
extern const char nameFastSlowOnHold_117[] __asm__("s_09505f48");

void CGMmePlaybackMainFSM::devFileEnd()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameDevFileEnd);
    if (m_state == Undefined) {
        hbAssertFailed(2363, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameDevFileEnd);
        hbErrorMsg(2366, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(FastSlowRequested_37)) {
                trace.info(msgTransition, nameFastSlowRequested_37, nameFastSlowRequested_37, nameFastSlow_3);
                m_actions->onDevFileEnd();
            } else if (isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowConfirmed_38, nameFastSlow_3);
                m_actions->onDevFileEnd();
            } else if (isInState(FastSlowUnexpectedPlay_238)) {
                trace.info(msgTransition, nameFastSlowUnexpectedPlay_238, nameFastSlowUnexpectedPlay_238, nameFastSlow_3);
                m_actions->onDevFileEnd();
            } else if (isInState(PlayConfirmed_51)) {
                trace.info(msgTransition, namePlayConfirmed_51, namePlayConfirmed_51, namePlay_2);
                m_actions->onDevFileEnd();
            } else if (isInState(PlayRequested_50)) {
                trace.info(msgTransition, namePlayRequested_50, namePlayRequested_50, namePlay_2);
                m_actions->onDevFileEnd();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::devTimePos()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameDevTimePos);
    if (m_state == Undefined) {
        hbAssertFailed(2236, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameDevTimePos);
        hbErrorMsg(2239, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowConfirmed_38, nameFastSlow_3);
                m_actions->onDevTimePos();
            } else if (isInState(FastSlowRequested_37)) {
                trace.info(msgTransition, nameFastSlowRequested_37, nameFastSlowRequested_37, nameFastSlow_3);
                m_actions->onDevTimePos();
            } else if (isInState(PlayConfirmed_51)) {
                trace.info(msgTransition, namePlayConfirmed_51, namePlayConfirmed_51, namePlay_2);
                m_actions->onDevTimePos();
            } else if (isInState(PlayRequested_50)) {
                trace.info(msgTransition, namePlayRequested_50, namePlayRequested_50, namePlay_2);
                m_actions->onDevTimePos();
            } else if (isInState(PauseRequested_35)) {
                trace.info(msgTransition, namePauseRequested_35, namePauseRequested_35, namePause_1);
                m_actions->onDevTimePos();
            } else if (isInState(PauseConfirmed_51)) {
                trace.info(msgTransition, namePauseConfirmed_51, namePauseConfirmed_51, namePause_1);
                m_actions->onDevTimePos();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::devListEnd(const int &errorCode)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameDevListEnd);
    if (m_state == Undefined) {
        hbAssertFailed(2475, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameDevListEnd);
        hbErrorMsg(2478, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(FastSlowRequested_37)) {
                trace.info(msgTransition, nameFastSlowRequested_37, nameFastSlowExpectStop_136, nameFastSlow_3);
                exitState(FastSlowRequested_37);
                m_actions->onDevListEnd(errorCode);
                enterState(FastSlowExpectStop_136);
                m_activeSubstate[FastSlow_3] = FastSlowExpectStop_136;
            } else if (isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowExpectStop_136, nameFastSlow_3);
                exitState(FastSlowConfirmed_38);
                m_actions->onDevListEnd(errorCode);
                enterState(FastSlowExpectStop_136);
                m_activeSubstate[FastSlow_3] = FastSlowExpectStop_136;
            } else if (isInState(FastSlowUnexpectedPlay_238)) {
                trace.info(msgTransition, nameFastSlowUnexpectedPlay_238, nameFastSlowExpectStop_136, nameFastSlow_3);
                exitState(FastSlowUnexpectedPlay_238);
                m_actions->onDevListEnd(errorCode);
                m_timer.stop();
                enterState(FastSlowExpectStop_136);
                m_activeSubstate[FastSlow_3] = FastSlowExpectStop_136;
            } else if (isInState(PlayConfirmed_51)) {
                trace.info(msgTransition, namePlayConfirmed_51, namePlayExpectStop_132, namePlay_2);
                exitState(PlayConfirmed_51);
                m_actions->onDevListEnd(errorCode);
                enterState(PlayExpectStop_132);
                m_activeSubstate[Play_2] = PlayExpectStop_132;
            } else if (isInState(PlayRequested_50)) {
                trace.info(msgTransition, namePlayRequested_50, namePlayRequestObsolete_142, namePlay_2);
                exitState(PlayRequested_50);
                m_actions->onDevListEnd(errorCode);
                enterState(PlayRequestObsolete_142);
                m_activeSubstate[Play_2] = PlayRequestObsolete_142;
            } else if (isInState(PlayUnexpectedStop_139)) {
                trace.info(msgTransition, namePlayUnexpectedStop_139, namePlayRequestObsolete_142, namePlay_2);
                exitState(PlayUnexpectedStop_139);
                m_actions->onDevListEnd(errorCode);
                enterState(PlayRequestObsolete_142);
                m_activeSubstate[Play_2] = PlayRequestObsolete_142;
            } else if (isInState(PlayOnHold_105)) {
                trace.info(msgTransition, namePlayOnHold_105, namePlayOnHold_105, namePlay_2);
                m_actions->onDevListEnd(errorCode);
            } else if (isInState(PauseRequested_35)) {
                trace.info(msgTransition, namePauseRequested_35, namePauseRequestObsolete_164, namePause_1);
                exitState(PauseRequested_35);
                m_actions->onDevListEnd(errorCode);
                enterState(PauseRequestObsolete_164);
                m_activeSubstate[Pause_1] = PauseRequestObsolete_164;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::continuePlay()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameContinuePlay);
    if (m_state == Undefined) {
        hbAssertFailed(1436, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameContinuePlay);
        hbErrorMsg(1439, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(FastSlowOnHold_117)) {
                trace.info(msgTransition, nameFastSlowOnHold_117, nameFastSlowOnHold_117, nameFastSlow_3);
                m_actions->vf12();
            } else if (isInState(PlayOnHold_105)) {
                trace.info(msgTransition, namePlayOnHold_105, namePlayOnHold_105, namePlay_2);
                m_actions->vf11();
            } else if (isInState(Root_0)) {
                trace.info(msgTransition, nameRoot_0, nameRoot_0, nameGMmePlaybackMain_0);
                m_actions->vf4();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo traceState __asm__("d_09cdb40c");
extern const int stateParents[] __asm__("d_0950657c");
extern const char msgExiting[] __asm__("s_09505fe0");
extern const char msgEntering[] __asm__("s_095061ac");
extern const char msgUndefinedState[] __asm__("s_09505ff4");

bool CGMmePlaybackMainFSM::isInState(int state)
{
    bool found = state == 0;
    int s = m_state;
    while (!found && s != Undefined) {
        if (state == s)
            found = true;
        s = stateParents[s];
    }
    return found;
}

void CGMmePlaybackMainFSM::exitState(const int state)
{
    CHBTrace trace(&traceState);
    if (m_activeSubstate[state] != Undefined)
        exitState(m_activeSubstate[state]);
    trace.info(msgExiting, stateNames[state]);
    switch (state) {
    case GMmePlaybackMain_0:
        m_activeSubstate[state] = Root_0;
        break;
    case Root_0:
        m_activeSubstate[state] = NotConnected_0;
        break;
    case NotConnected_0:
        m_activeSubstate[state] = NotConnectedDefault_22;
        break;
    case NormalOperation_1:
        m_activeSubstate[state] = Stop_0;
        break;
    case Stop_0:
        m_activeSubstate[state] = StopEnter_65;
        break;
    case Pause_1:
        m_activeSubstate[state] = PauseEnter_1;
        break;
    case PauseRequested_35:
        m_timerCC.stop();
        break;
    case PauseRequestDelayed_153:
        m_timerB8.stop();
        break;
    case Play_2:
        m_activeSubstate[state] = PlayEnter_53;
        break;
    case PlayRequestDelayed_145:
        m_actions->vf36(0);
        m_timerB8.stop();
        break;
    case FastSlow_3:
        m_activeSubstate[state] = FastSlowEnter_39;
        break;
    case FastSlowUnexpectedPlay_238:
        m_timer.stop();
        break;
    case Undefined:
        hbErrorMsg(3729, fileName, msgUndefinedState);
        break;
    }
}

void CGMmePlaybackMainFSM::enterState(const int state)
{
    CHBTrace trace(&traceState);
    trace.info(msgEntering, stateNames[state]);
    switch (state) {
    case NotConnected_0:
        m_timerB8.stop();
        break;
    case StopEnter_65:
        postEvent(0);
        break;
    case StopRequested_69:
        m_actions->vf23();
        m_timerB8.start(m_intervalB8, -1);
        break;
    case StopConfirmed_71:
        m_actions->vf24();
        m_timerB8.stop();
        break;
    case PauseEnter_1:
        postEvent(0);
        break;
    case PauseRequested_35:
        m_actions->vf21();
        m_timerCC.start(m_intervalCC, 1);
        break;
    case PauseConfirmed_51:
        m_actions->vf22();
        m_timerB8.stop();
        break;
    case PauseRequestDelayed_153:
        m_timerB8.start(m_intervalB8, -1);
        break;
    case PauseRequestObsolete_164:
        m_actions->onTimerStopPendingCheck();
        m_timerB8.start(m_intervalB8, -1);
        break;
    case PauseUnexpectedStop_223:
        m_actions->vf28();
        break;
    case PlayRequested_50:
        m_actions->vf19();
        m_timerB8.stop();
        break;
    case PlayConfirmed_51:
        m_actions->vf20();
        m_timerB8.stop();
        break;
    case PlayEnter_53:
        postEvent(0);
        break;
    case PlayOnHold_105:
        m_actions->vf27();
        break;
    case PlayExpectStop_132:
        m_timerB8.start(m_intervalB8, -1);
        break;
    case PlayUnexpectedStop_139:
        m_actions->vf28();
        break;
    case PlayRequestObsolete_142:
        m_actions->onTimerStopPendingCheck();
        m_timerB8.start(m_intervalB8, -1);
        break;
    case PlayRequestDelayed_145:
        m_actions->vf36(1);
        m_timerB8.start(m_intervalB8, -1);
        break;
    case FastSlowRequested_37:
        m_actions->vf25();
        break;
    case FastSlowConfirmed_38:
        m_actions->vf26();
        break;
    case FastSlowEnter_39:
        postEvent(0);
        break;
    case FastSlowOnHold_117:
        m_actions->vf27();
        break;
    case FastSlowExpectStop_136:
        m_timerB8.start(m_intervalB8, -1);
        break;
    case FastSlowUnexpectedStop_157:
        m_actions->vf28();
        break;
    case FastSlowUnexpectedPlay_238:
        m_timer.start(m_interval, 1);
        break;
    case Undefined:
        hbErrorMsg(3559, fileName, msgUndefinedState);
        break;
    }
    if (m_activeSubstate[state] == Undefined)
        m_state = state;
    else
        enterState(m_activeSubstate[state]);
}

void CGMmePlaybackMainFSM::transition(int parent, int from, int to)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTransition, stateNames[from], stateNames[to], stateNames[parent]);
    exitState(from);
    enterState(to);
    m_activeSubstate[parent] = to;
}

extern const char nameDevPlayAutoPaused[] __asm__("s_09506220");

void CGMmePlaybackMainFSM::devPlayAutoPaused()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameDevPlayAutoPaused);
    if (m_state == Undefined) {
        hbAssertFailed(2668, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameDevPlayAutoPaused);
        hbErrorMsg(2671, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(FastSlowRequested_37)) {
                transition(FastSlow_3, FastSlowRequested_37, FastSlowOnHold_117);
            } else if (isInState(FastSlowConfirmed_38)) {
                transition(FastSlow_3, FastSlowConfirmed_38, FastSlowOnHold_117);
            } else if (isInState(PlayRequested_50)) {
                transition(Play_2, PlayRequested_50, PlayOnHold_105);
            } else if (isInState(PlayConfirmed_51)) {
                transition(Play_2, PlayConfirmed_51, PlayOnHold_105);
            } else if (isInState(PlayUnexpectedStop_139)) {
                transition(Play_2, PlayUnexpectedStop_139, PlayOnHold_105);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::onTimerStopPendingCheck()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTimerExpired, nameStopPendingCheck);
    if (m_state == Undefined) {
        hbAssertFailed(2812, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameOnTimerStopPendingCheck);
        hbErrorMsg(2815, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(NormalOperation_1)) {
                trace.info(msgTransition, nameNormalOperation_1, nameNormalOperation_1, nameRoot_0);
                m_actions->onTimerStopPendingCheck();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackIf::setPlayState(const int &state)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgDeviceState, m_name.c_str(), playStateName(state));
    onSetPlayState(state);
}

void CGMmePlaybackIf::setPlayMode(const int &mode)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgZonePlayMode, m_name.c_str(), playModeName(mode));
    onSetPlayMode(mode);
}

void CGMmePlaybackIf::setRandomMode(const int &mode)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgPlayOrder, m_name.c_str(), playOrderName(mode));
    onSetRandomMode(mode);
}

void CGMmePlaybackIf::setRepeatMode(const int &mode)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgRepeatMode, m_name.c_str(), repeatModeName(mode));
    onSetRepeatMode(mode);
}

void CGMmePlaybackIf::setScanMode(const int &mode)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgScanMode, m_name.c_str(), scanModeName(mode));
    onSetScanMode(mode);
}

void CGMmePlaybackIf::setVideoInfo(const CVideoInfo &info)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgVideoInfo, m_name.c_str(), info.m_name.c_str(), info.m_4, info.m_8, videoSystemName(info.m_c),
               videoScreenName(info.m_aspect));
    onSetVideoInfo(info);
}

void CGMmePlaybackIf::setAudioInfo(const CAudioInfo &info)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgAudioInfo, m_name.c_str(), info.m_name.c_str(), info.m_4, info.m_8, audioChannelModeName(info.m_codec),
               info.m_bitrate, bitrateModeName(info.m_channels));
    onSetAudioInfo(info);
}

void CGMmePlaybackIf::setTimeInfo(const CTimeInfo &info)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgOutputAttributes, m_name.c_str(), info.m_0, info.m_10);
    onSetTimeInfo(info);
}

void CGMmePlaybackIf::resetVideoInfo()
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgVideoInfoInvalid, m_name.c_str());
    sendUpdate(0xc000000a);
}

void CGMmePlaybackIf::notifyListEvent(const int &kind, const unsigned long long &data)
{
    CHBTrace trace(&traceNotifyEvent);
    trace.info(msgTrackSessionViewEvent, m_name.c_str(), trackSessionViewEventName(kind), data);
    onNotifyListEvent(kind, data);
}

void CGMmePlaybackImpl::updateNextFileId()
{
    int offset = 1;
    if (mMainFSM.get134() == 0) {
        if (mMainFSM.getFast() == 1)
            offset = -1;
    } else {
        if (mPlaybackIf.get70() == 4 || mPlaybackIf.get70() == 6)
            offset = -1;
    }
    mMainFSM.setNextFileId(mDms.getRelativeTracksessionFileId(offset));
}

void CGMmePlaybackImpl::updateAutoPlayInfo()
{
    CAutoPlayInfo info;
    info.m_current = mMainFSM.getDeviceFileId();
    info.m_next = mMainFSM.getNextFileId();
    info.m_10 = mMainFSM.getAutoPause();
    info.m_14 = mMainFSM.get134();
    mPlaybackIf.setAutoPlayInfo(info);
}

void CGMmePlaybackImpl::trackSessionViewUpdated()
{
    mSkipFSM.setA0(1);
    mSkipFSM.trackSessionViewChange();
    updateNextFileId();
    updateAutoPlayInfo();
}

CGMmeZoneNotifyMsg *CGMmeZoneNotifyMsg::create(const CGMmeZoneNotifyEvent &ev)
{
    return new CGMmeZoneNotifyMsg(ev);
}

void CGMmePlaybackSkipFSM::filePos(const unsigned long long &fid)
{
    CHBTrace trace(&traceSkipTrigger);
    trace.info(skipMsgTrigger, nameFilePos);
    if (m_state == Undefined) {
        hbAssertFailed(812, skipFileName);
    } else if (m_inAction) {
        CHBFormatString msg(skipMsgIllegalCall, skipClassName, nameFilePos);
        hbErrorMsg(815, skipFileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if ((fid == m_fid || m_fid == 0) && isInState(Requested_8)) {
                transition(GMmePlaybackSkip_0, Requested_8, Idle_4);
            } else if (fid == m_fid && isInState(WaitRequested_9)) {
                trace.info(skipMsgTransition, nameWaitRequested_9, nameWaitIdle_7, nameGMmePlaybackSkip_0);
                exitState(WaitRequested_9);
                m_actions->vf7();
                enterState(WaitIdle_7);
                m_activeSubstate[GMmePlaybackSkip_0] = WaitIdle_7;
            } else if (isInState(Queue_10)) {
                trace.info(skipMsgTransition, nameQueue_10, nameRequested_8, nameGMmePlaybackSkip_0);
                exitState(Queue_10);
                m_actions->vf7();
                enterState(Requested_8);
                m_activeSubstate[GMmePlaybackSkip_0] = Requested_8;
            } else if (!(fid == m_fid || m_fid == 0) && m_skipCounter == 0 && isInState(Requested_8)) {
                trace.info(skipMsgTransition, nameRequested_8, nameRequested_8, nameGMmePlaybackSkip_0);
                m_actions->vf5();
            } else if (isInState(WaitIdle_7)) {
                trace.info(skipMsgTransition, nameWaitIdle_7, nameWaitIdle_7, nameGMmePlaybackSkip_0);
                m_actions->vf7();
            } else if (fid != m_fid && isInState(WaitRequested_9)) {
                trace.info(skipMsgTransition, nameWaitRequested_9, nameWaitRequested_9, nameGMmePlaybackSkip_0);
                m_actions->vf7();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(skipMsgNotProcessed, skipStateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameSetPos[] __asm__("s_09505ac4");

void CGMmePlaybackSkipFSM::setPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time)
{
    CHBTrace trace(&traceSkipTrigger);
    trace.info(skipMsgTrigger, nameSetPos);
    if (m_state == Undefined) {
        hbAssertFailed(450, skipFileName);
    } else if (m_inAction) {
        CHBFormatString msg(skipMsgIllegalCall, skipClassName, nameSetPos);
        hbErrorMsg(453, skipFileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(WaitIdle_7)) {
                trace.info(skipMsgTransition, nameWaitIdle_7, nameRequested_8, nameGMmePlaybackSkip_0);
                exitState(WaitIdle_7);
                m_actions->onSetPos(fid, idx, path, time);
                m_timer.stop();
                enterState(Requested_8);
                m_activeSubstate[GMmePlaybackSkip_0] = Requested_8;
            } else if (isInState(Idle_4)) {
                trace.info(skipMsgTransition, nameIdle_4, nameRequested_8, nameGMmePlaybackSkip_0);
                exitState(Idle_4);
                m_actions->onSetPos(fid, idx, path, time);
                enterState(Requested_8);
                m_activeSubstate[GMmePlaybackSkip_0] = Requested_8;
            } else if (isInState(WaitRequested_9)) {
                trace.info(skipMsgTransition, nameWaitRequested_9, nameQueue_10, nameGMmePlaybackSkip_0);
                exitState(WaitRequested_9);
                m_actions->onSetPos(fid, idx, path, time);
                m_timer.stop();
                enterState(Queue_10);
                m_activeSubstate[GMmePlaybackSkip_0] = Queue_10;
            } else if (m_skipCounter == 0 && isInState(Requested_8)) {
                trace.info(skipMsgTransition, nameRequested_8, nameQueue_10, nameGMmePlaybackSkip_0);
                exitState(Requested_8);
                m_actions->onSetPos(fid, idx, path, time);
                enterState(Queue_10);
                m_activeSubstate[GMmePlaybackSkip_0] = Queue_10;
            } else if (isInState(Queue_10)) {
                trace.info(skipMsgTransition, nameQueue_10, nameQueue_10, nameGMmePlaybackSkip_0);
                m_actions->onSetPos(fid, idx, path, time);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(skipMsgNotProcessed, skipStateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char skipMsgInvalidEvent[] __asm__("s_09505960");

void CGMmePlaybackSkipFSM::processEvent(const CGMmePlaybackEvent &event)
{
    switch (event.m_id) {
    case 0:
        onEvent0();
        break;
    case 1:
        onEvent1();
        break;
    case 2:
        onEvent2();
        break;
    default:
        hbErrorMsg(1298, skipFileName, skipMsgInvalidEvent);
        break;
    }
}

extern const char nameStopConfirmed_71[] __asm__("s_09505dac");
extern const char nameStop_0[] __asm__("s_09505d80");
extern const char namePauseRequestDelayed_153[] __asm__("s_09505e00");
extern const char namePlayRequestDelayed_145[] __asm__("s_09505ee0");
extern const char nameFastSlowUnexpectedStop_157[] __asm__("s_09505f74");
extern const char nameDevFilePos[] __asm__("s_09506318");
extern const char nameDevPlayState[] __asm__("s_09506330");

void CGMmePlaybackMainFSM::devFilePos(const unsigned long long &fileId)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameDevFilePos);
    if (m_state == Undefined) {
        hbAssertFailed(2039, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameDevFilePos);
        hbErrorMsg(2042, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowConfirmed_38, nameFastSlow_3);
                m_actions->vf32();
            } else if (isInState(FastSlowOnHold_117)) {
                trace.info(msgTransition, nameFastSlowOnHold_117, nameFastSlowOnHold_117, nameFastSlow_3);
                m_actions->vf32();
            } else if (isInState(FastSlowUnexpectedStop_157)) {
                trace.info(msgTransition, nameFastSlowUnexpectedStop_157, nameFastSlowConfirmed_38, nameFastSlow_3);
                exitState(FastSlowUnexpectedStop_157);
                m_actions->vf32();
                enterState(FastSlowConfirmed_38);
                m_activeSubstate[FastSlow_3] = FastSlowConfirmed_38;
            } else if (isInState(FastSlowRequested_37)) {
                trace.info(msgTransition, nameFastSlowRequested_37, nameFastSlowRequested_37, nameFastSlow_3);
                m_actions->vf32();
            } else if (isInState(PlayConfirmed_51)) {
                trace.info(msgTransition, namePlayConfirmed_51, namePlayConfirmed_51, namePlay_2);
                m_actions->vf32();
            } else if (isInState(PlayRequested_50)) {
                trace.info(msgTransition, namePlayRequested_50, namePlayRequested_50, namePlay_2);
                m_actions->vf32();
            } else if (isInState(PlayOnHold_105)) {
                trace.info(msgTransition, namePlayOnHold_105, namePlayOnHold_105, namePlay_2);
                m_actions->vf32();
            } else if (isInState(PlayUnexpectedStop_139)) {
                trace.info(msgTransition, namePlayUnexpectedStop_139, namePlayConfirmed_51, namePlay_2);
                exitState(PlayUnexpectedStop_139);
                m_actions->vf32();
                enterState(PlayConfirmed_51);
                m_activeSubstate[Play_2] = PlayConfirmed_51;
            } else if (isInState(PauseRequested_35)) {
                trace.info(msgTransition, namePauseRequested_35, namePauseRequested_35, namePause_1);
                m_actions->vf32();
            } else if (isInState(PauseConfirmed_51)) {
                trace.info(msgTransition, namePauseConfirmed_51, namePauseConfirmed_51, namePause_1);
                m_actions->vf32();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::devPlayState(const int &playState)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameDevPlayState);
    if (m_state == Undefined) {
        hbAssertFailed(1658, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameDevPlayState);
        hbErrorMsg(1661, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (playState == m_requestedPlayState && m_108 == m_f8 && isInState(FastSlowRequested_37)) {
                transition(FastSlow_3, FastSlowRequested_37, FastSlowConfirmed_38);
            } else if (isFastSlowState(playState) && isInState(FastSlowOnHold_117)) {
                transition(FastSlow_3, FastSlowOnHold_117, FastSlowConfirmed_38);
            } else if (playState == 3 && isInState(FastSlowOnHold_117)) {
                trace.info(msgTransition, nameFastSlowOnHold_117, nameFastSlowOnHold_117, nameFastSlow_3);
            } else if (playState == 7 && isInState(FastSlowConfirmed_38)) {
                transition(FastSlow_3, FastSlowConfirmed_38, FastSlowUnexpectedStop_157);
            } else if (isFastSlowState(playState) && isInState(FastSlowUnexpectedStop_157)) {
                transition(FastSlow_3, FastSlowUnexpectedStop_157, FastSlowConfirmed_38);
            } else if (isFastSlowState(playState) && isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowConfirmed_38, nameFastSlow_3);
                m_actions->vf26();
            } else if (playState == 2 && isInState(FastSlowConfirmed_38)) {
                transition(FastSlow_3, FastSlowConfirmed_38, FastSlowUnexpectedPlay_238);
            } else if (isFastSlowState(playState) && isInState(FastSlowUnexpectedPlay_238)) {
                transition(FastSlow_3, FastSlowUnexpectedPlay_238, FastSlowConfirmed_38);
            } else if (playState == 2 && isInState(PlayRequested_50)) {
                transition(Play_2, PlayRequested_50, PlayConfirmed_51);
            } else if (playState == 2 && isInState(PlayOnHold_105)) {
                transition(Play_2, PlayOnHold_105, PlayConfirmed_51);
            } else if (playState == 3 && isInState(PlayOnHold_105)) {
                trace.info(msgTransition, namePlayOnHold_105, namePlayOnHold_105, namePlay_2);
            } else if (playState == 7 && isInState(PlayConfirmed_51)) {
                transition(Play_2, PlayConfirmed_51, PlayUnexpectedStop_139);
            } else if (playState == 7 && isInState(PlayRequestDelayed_145)) {
                trace.info(msgTransition, namePlayRequestDelayed_145, namePlayRequested_50, namePlay_2);
                exitState(PlayRequestDelayed_145);
                m_actions->vf7();
                enterState(PlayRequested_50);
                m_activeSubstate[Play_2] = PlayRequested_50;
            } else if (playState == 2 && isInState(PlayUnexpectedStop_139)) {
                transition(Play_2, PlayUnexpectedStop_139, PlayConfirmed_51);
            } else if (playState == 3 && isInState(PauseRequested_35)) {
                transition(Pause_1, PauseRequested_35, PauseConfirmed_51);
            } else if (playState == 7 && isInState(PauseRequestDelayed_153)) {
                trace.info(msgTransition, namePauseRequestDelayed_153, namePauseRequested_35, namePause_1);
                exitState(PauseRequestDelayed_153);
                m_actions->vf8();
                enterState(PauseRequested_35);
                m_activeSubstate[Pause_1] = PauseRequested_35;
            } else if (playState == 3 && isInState(PauseUnexpectedStop_223)) {
                transition(Pause_1, PauseUnexpectedStop_223, PauseConfirmed_51);
            } else if (playState == 7 && isInState(PauseRequested_35)) {
                transition(Pause_1, PauseRequested_35, PauseUnexpectedStop_223);
            } else if (playState == 7 && isInState(StopRequested_69)) {
                transition(Stop_0, StopRequested_69, StopConfirmed_71);
            } else if (playState != 7 && isInState(StopConfirmed_71)) {
                trace.info(msgTransition, nameStopConfirmed_71, nameStopConfirmed_71, nameStop_0);
                m_actions->vf29();
            } else if (playState == 7 && isInState(Pause_1)) {
                transition(NormalOperation_1, Pause_1, Stop_0);
            } else if (playState == 7 && m_requestedPlayState == 0 && isInState(Play_2)) {
                transition(NormalOperation_1, Play_2, Stop_0);
            } else if (playState == 2 && m_requestedPlayState == 0 && isInState(FastSlow_3)) {
                transition(NormalOperation_1, FastSlow_3, Play_2);
            } else if (playState == 7 && m_requestedPlayState == 0 && isInState(FastSlow_3)) {
                transition(NormalOperation_1, FastSlow_3, Stop_0);
            } else if (playState == 2 && m_requestedPlayState == 0 && isInState(Pause_1)) {
                transition(NormalOperation_1, Pause_1, Play_2);
            } else if (playState == 3 && m_requestedPlayState == 0 && isInState(Play_2)) {
                transition(NormalOperation_1, Play_2, Pause_1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo traceUpdateTrackSessionViewPos __asm__("d_09cdb44c");
extern const CHBTraceInfo traceGetTracksessionFileId __asm__("d_09cdb434");
extern const char msgPredecessors[] __asm__("s_095066c8");
extern const char msgTracksessionFileId[] __asm__("s_095067f0");

void CGMmePlaybackDms::updateTrackSessionViewPos()
{
    CHBTrace trace(&traceUpdateTrackSessionViewPos);
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        mPos = 0;
        for (int i = 0; i < mTrackSessionArray.count(); i++) {
            if (mTrackSessionArray[i] == mCurrentFid) {
                mPos = i;
                break;
            }
        }
        mPredecessors = mPos;
        mSuccessors = mTrackSessionArray.count() - mPos - 1;
    } else if (mTrackSessionValid && mResult) {
        unsigned count = mResult->count();
        if (count) {
            mPos = 0;
            int lo = (int)mCurrentFid;
            for (unsigned i = 0; i < count; i++) {
                if (mResult->get(i, 0).toUInt() == lo) {
                    mPos = i;
                    break;
                }
            }
            mPredecessors = mPos;
            mSuccessors = count - mPos - 1;
        }
    }
    trace.info(msgPredecessors, mPredecessors, mSuccessors);
}

void CGMmePlaybackDms::fileChange(const CFileChangeEventData &data)
{
    mCurrentFid = data.m_fid;
    updateTrackSessionViewPos();
}

unsigned long long CGMmePlaybackDms::getAbsoluteTracksessionFileId(int pos) const
{
    CHBTrace trace(&traceGetTracksessionFileId);
    unsigned long long fid = 0;
    if (pos < 0)
        return 0;
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        if (pos < mTrackSessionArray.count() && mTrackSessionArray.count() > 0 && mTrackSessionArray[pos] != 0
            && mTrackSessionArray[pos] > 0)
            fid = mTrackSessionArray[pos];
    } else if (mResult && mResult->count()) {
        if (pos < (int)mResult->count() && pos >= 0 && (unsigned)pos < mResult->count())
            fid = mResult->get(pos, 0).toUInt64();
    }
    trace.info(msgTracksessionFileId, pos, (int)fid);
    return fid;
}

extern const char msgAutoPlayInfo[] __asm__("s_0950481c");
extern const char nameTrackSessionViewChange[] __asm__("s_09505aa8");
extern const char nameRequestDelayed_154[] __asm__("s_095057b4");

void CGMmePlaybackIf::setAutoPlayInfo(const CAutoPlayInfo &info)
{
    CHBTrace trace(&traceUpdateTrackSession);
    trace.info(msgAutoPlayInfo, m_name.c_str(), info.m_10, info.m_current, info.m_next, info.m_14);
    onSetAutoPlayInfo(info);
}

void CGMmePlaybackSkipFSM::postEvent(int event)
{
    CGMmePlaybackSkipFSMMsg *msg = CGMmePlaybackSkipFSMMsg::create(event);
    if (msg) {
        msg->m_target = m_queue;
        msg->post();
    }
}

extern const char nameSetPlayPos[] __asm__("s_0950616c");
extern const char msgEventReceived[] __asm__("s_095061c0");
extern const char eventCheckDevicePlayState[] __asm__("s_09506268");
extern const char nameOnEventCheckDevicePlayState[] __asm__("s_09506280");
extern const char msgInvalidEvent[] __asm__("s_095062a0");
extern const char msgInvalidTimer[] __asm__("s_09506404");
extern const char nameStopEnter_65[] __asm__("s_09505d88");
extern const char nameStopRequested_69[] __asm__("s_09505d98");
extern const char namePauseEnter_1[] __asm__("s_09505dc8");
extern const char namePlayEnter_53[] __asm__("s_09505e7c");
extern const char nameFastSlowEnter_39[] __asm__("s_09505f34");

void CGMmePlaybackMainFSM::setPlayPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameSetPlayPos);
    if (m_state == Undefined) {
        hbAssertFailed(1227, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameSetPlayPos);
        hbErrorMsg(1230, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(PlayConfirmed_51)) {
                trace.info(msgTransition, namePlayConfirmed_51, namePlayConfirmed_51, namePlay_2);
                m_actions->vf15(fid, idx, path, time);
            } else if (isInState(PlayRequested_50)) {
                trace.info(msgTransition, namePlayRequested_50, namePlayRequested_50, namePlay_2);
                m_actions->vf15(fid, idx, path, time);
            } else if (isInState(PlayOnHold_105)) {
                trace.info(msgTransition, namePlayOnHold_105, namePlayOnHold_105, namePlay_2);
                m_actions->vf15(fid, idx, path, time);
            } else if (isInState(PlayExpectStop_132)) {
                trace.info(msgTransition, namePlayExpectStop_132, namePlayExpectStop_132, namePlay_2);
                m_actions->vf17(fid, idx, path, time);
            } else if (isInState(PauseConfirmed_51)) {
                trace.info(msgTransition, namePauseConfirmed_51, namePauseConfirmed_51, namePause_1);
                m_actions->vf16(fid, idx, path, time);
            } else if (isInState(PauseRequested_35)) {
                trace.info(msgTransition, namePauseRequested_35, namePauseRequested_35, namePause_1);
                m_actions->vf16(fid, idx, path, time);
            } else if (isInState(StopConfirmed_71)) {
                trace.info(msgTransition, nameStopConfirmed_71, nameStopConfirmed_71, nameStop_0);
                m_actions->vf17(fid, idx, path, time);
            } else if (isInState(StopRequested_69)) {
                trace.info(msgTransition, nameStopRequested_69, nameStopRequested_69, nameStop_0);
                m_actions->vf17(fid, idx, path, time);
            } else if (isInState(Root_0)) {
                trace.info(msgTransition, nameRoot_0, nameRoot_0, nameGMmePlaybackMain_0);
                m_actions->vf4();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameNotConnected_0[] __asm__("s_09505d44");
extern const char nameNotConnectedDefault_22[] __asm__("s_09505d54");
extern const char nameSlow[] __asm__("s_0950636c");
extern const char nameFast[] __asm__("s_09506388");

void CGMmePlaybackMainFSM::slow(const int &direction, const int &speed)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameSlow);
    if (m_state == Undefined) {
        hbAssertFailed(926, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameSlow);
        hbErrorMsg(929, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (!(direction == m_108 && (m_devicePlayState == 8 || m_devicePlayState == 9)) && isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowRequested_37, nameFastSlow_3);
                exitState(FastSlowConfirmed_38);
                m_actions->vf10(direction, speed);
                enterState(FastSlowRequested_37);
                m_activeSubstate[FastSlow_3] = FastSlowRequested_37;
            } else if (isInState(FastSlowRequested_37)) {
                trace.info(msgTransition, nameFastSlowRequested_37, nameFastSlowRequested_37, nameFastSlow_3);
                m_actions->vf10(direction, speed);
            } else if (direction == m_108 && (m_devicePlayState == 8 || m_devicePlayState == 9) && isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowConfirmed_38, nameFastSlow_3);
                m_actions->vf10(direction, speed);
            } else if (isInState(Play_2)) {
                trace.info(msgTransition, namePlay_2, nameFastSlow_3, nameNormalOperation_1);
                exitState(Play_2);
                m_actions->vf18(direction, speed);
                enterState(FastSlow_3);
                m_activeSubstate[NormalOperation_1] = FastSlow_3;
            } else if (isInState(Pause_1)) {
                trace.info(msgTransition, namePause_1, nameFastSlow_3, nameNormalOperation_1);
                exitState(Pause_1);
                m_actions->vf18(direction, speed);
                enterState(FastSlow_3);
                m_activeSubstate[NormalOperation_1] = FastSlow_3;
            } else if (isInState(NotConnectedDefault_22)) {
                trace.info(msgTransition, nameNotConnectedDefault_22, nameNotConnectedDefault_22, nameNotConnected_0);
                m_actions->vf3();
            } else if (isInState(Root_0)) {
                trace.info(msgTransition, nameRoot_0, nameRoot_0, nameGMmePlaybackMain_0);
                m_actions->vf4();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::fast(const int &direction, const int &speed)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgTrigger, nameFast);
    if (m_state == Undefined) {
        hbAssertFailed(767, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameFast);
        hbErrorMsg(770, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (direction == m_108 && (m_devicePlayState == 4 || m_devicePlayState == 5) && isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowConfirmed_38, nameFastSlow_3);
                m_actions->vf10(direction, speed);
            } else if (isInState(FastSlowRequested_37)) {
                trace.info(msgTransition, nameFastSlowRequested_37, nameFastSlowRequested_37, nameFastSlow_3);
                m_actions->vf10(direction, speed);
            } else if (!(direction == m_108 && (m_devicePlayState == 4 || m_devicePlayState == 5)) && isInState(FastSlowConfirmed_38)) {
                trace.info(msgTransition, nameFastSlowConfirmed_38, nameFastSlowRequested_37, nameFastSlow_3);
                exitState(FastSlowConfirmed_38);
                m_actions->vf10(direction, speed);
                enterState(FastSlowRequested_37);
                m_activeSubstate[FastSlow_3] = FastSlowRequested_37;
            } else if (isInState(Play_2)) {
                trace.info(msgTransition, namePlay_2, nameFastSlow_3, nameNormalOperation_1);
                exitState(Play_2);
                m_actions->vf18(direction, speed);
                enterState(FastSlow_3);
                m_activeSubstate[NormalOperation_1] = FastSlow_3;
            } else if (isInState(Pause_1)) {
                trace.info(msgTransition, namePause_1, nameFastSlow_3, nameNormalOperation_1);
                exitState(Pause_1);
                m_actions->vf18(direction, speed);
                enterState(FastSlow_3);
                m_activeSubstate[NormalOperation_1] = FastSlow_3;
            } else if (isInState(NotConnectedDefault_22)) {
                trace.info(msgTransition, nameNotConnectedDefault_22, nameNotConnectedDefault_22, nameNotConnected_0);
                m_actions->vf3();
            } else if (isInState(Root_0)) {
                trace.info(msgTransition, nameRoot_0, nameRoot_0, nameGMmePlaybackMain_0);
                m_actions->vf4();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::onEventCheckDevicePlayState()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgEventReceived, eventCheckDevicePlayState);
    if (m_state == Undefined) {
        hbAssertFailed(2983, fileName);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, className, nameOnEventCheckDevicePlayState);
        hbErrorMsg(2986, fileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (!((int)(m_devicePlayState == 4 || m_devicePlayState == 5 || m_devicePlayState == 8 || m_devicePlayState == 9) && m_f8 == m_108 && m_fc == m_10c && m_requestedPlayState == 0) && isInState(FastSlowEnter_39)) {
                trace.info(msgTransition, nameFastSlowEnter_39, nameFastSlowRequested_37, nameFastSlow_3);
                exitState(FastSlowEnter_39);
                m_actions->vf10(m_f8, m_fc);
                enterState(FastSlowRequested_37);
                m_activeSubstate[FastSlow_3] = FastSlowRequested_37;
            } else if ((int)(m_devicePlayState == 4 || m_devicePlayState == 5 || m_devicePlayState == 8 || m_devicePlayState == 9) && m_f8 == m_108 && m_fc == m_10c && m_requestedPlayState == 0 && isInState(FastSlowEnter_39)) {
                trace.info(msgTransition, nameFastSlowEnter_39, nameFastSlowConfirmed_38, nameFastSlow_3);
                exitState(FastSlowEnter_39);
                m_actions->vf10(m_f8, m_fc);
                enterState(FastSlowConfirmed_38);
                m_activeSubstate[FastSlow_3] = FastSlowConfirmed_38;
            } else if (!(m_devicePlayState == 2 && m_requestedPlayState == 0) && isInState(PlayEnter_53)) {
                trace.info(msgTransition, namePlayEnter_53, namePlayRequested_50, namePlay_2);
                exitState(PlayEnter_53);
                m_actions->vf7();
                enterState(PlayRequested_50);
                m_activeSubstate[Play_2] = PlayRequested_50;
            } else if (m_160 == 0 && m_devicePlayState == 2 && m_requestedPlayState == 0 && isInState(PlayEnter_53)) {
                transition(Play_2, PlayEnter_53, PlayConfirmed_51);
            } else if (m_160 != 0 && m_devicePlayState == 2 && m_requestedPlayState == 0 && isInState(PlayEnter_53)) {
                trace.info(msgTransition, namePlayEnter_53, namePlayConfirmed_51, namePlay_2);
                exitState(PlayEnter_53);
                m_actions->vf7();
                enterState(PlayConfirmed_51);
                m_activeSubstate[Play_2] = PlayConfirmed_51;
            } else if (!(m_devicePlayState == 3 && m_requestedPlayState == 0) && isInState(PauseEnter_1)) {
                trace.info(msgTransition, namePauseEnter_1, namePauseRequested_35, namePause_1);
                exitState(PauseEnter_1);
                m_actions->vf8();
                enterState(PauseRequested_35);
                m_activeSubstate[Pause_1] = PauseRequested_35;
            } else if (m_devicePlayState == 3 && m_requestedPlayState == 0 && isInState(PauseEnter_1)) {
                transition(Pause_1, PauseEnter_1, PauseConfirmed_51);
            } else if (!(m_devicePlayState == 7 && m_requestedPlayState == 0) && isInState(StopEnter_65)) {
                trace.info(msgTransition, nameStopEnter_65, nameStopRequested_69, nameStop_0);
                exitState(StopEnter_65);
                m_actions->vf9();
                enterState(StopRequested_69);
                m_activeSubstate[Stop_0] = StopRequested_69;
            } else if (m_lastStopReceivedWasUnexpected == 0 && m_devicePlayState == 7 && m_requestedPlayState == 0 && isInState(StopEnter_65)) {
                transition(Stop_0, StopEnter_65, StopConfirmed_71);
            } else if (m_lastStopReceivedWasUnexpected != 0 && m_devicePlayState == 7 && m_requestedPlayState == 0 && isInState(StopEnter_65)) {
                trace.info(msgTransition, nameStopEnter_65, nameStopConfirmed_71, nameStop_0);
                exitState(StopEnter_65);
                m_actions->vf9();
                enterState(StopConfirmed_71);
                m_activeSubstate[Stop_0] = StopConfirmed_71;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

void CGMmePlaybackMainFSM::processEvent(const CGMmePlaybackEvent &event)
{
    switch (event.m_id) {
    case 0:
        onEventCheckDevicePlayState();
        break;
    case 1:
        onEvent1();
        break;
    case 2:
        onEvent2();
        break;
    default:
        hbErrorMsg(3358, fileName, msgInvalidEvent);
        break;
    }
}

void CGMmePlaybackMainFSM::processEvent(const CHBTimerEvent &event)
{
    const CHBTimer *timer = event.m_timer;
    if (*timer == m_timerB8)
        onTimerStopPendingCheck();
    else if (*timer == m_timerCC)
        onTimerCC();
    else if (*timer == m_timer)
        onTimerE0();
    else
        hbErrorMsg(3334, fileName, msgInvalidTimer);
}

void CGMmePlaybackMainFSM::postEvent(int event)
{
    CGMmePlaybackMainFSMMsg *msg = CGMmePlaybackMainFSMMsg::create(event);
    if (msg) {
        msg->m_target = m_queue;
        msg->post();
    }
}

void CGMmePlaybackSkipFSM::trackSessionViewChange()
{
    CHBTrace trace(&traceSkipTrigger);
    trace.info(skipMsgTrigger, nameTrackSessionViewChange);
    if (m_state == Undefined) {
        hbAssertFailed(725, skipFileName);
    } else if (m_inAction) {
        CHBFormatString msg(skipMsgIllegalCall, skipClassName, nameTrackSessionViewChange);
        hbErrorMsg(728, skipFileName, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(RequestDelayed_154)) {
                trace.info(skipMsgTransition, nameRequestDelayed_154, nameRequestExecute_153, nameRequested_8);
                exitState(RequestDelayed_154);
                m_actions->vf8();
                enterState(RequestExecute_153);
                m_activeSubstate[Requested_8] = RequestExecute_153;
            } else if (isInState(WaitIdle_7)) {
                trace.info(skipMsgTransition, nameWaitIdle_7, nameWaitIdle_7, nameGMmePlaybackSkip_0);
                m_actions->vf8();
            } else if (isInState(WaitRequested_9)) {
                trace.info(skipMsgTransition, nameWaitRequested_9, nameWaitRequested_9, nameGMmePlaybackSkip_0);
                m_actions->vf8();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(skipMsgNotProcessed, skipStateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

unsigned long long CGMmePlaybackDms::getRelativeTracksessionFileId(int offset) const
{
    unsigned long long fid = 0;
    if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
        int pos = mPos + offset;
        if (pos >= 0 && pos < mTrackSessionArray.count())
            fid = mTrackSessionArray[pos];
    } else if (mTrackSessionValid && mResult) {
        unsigned pos = mPos + offset;
        if ((int)pos >= 0 && pos < mResult->count())
            fid = mResult->get(pos, 0).toUInt64();
    }
    return fid;
}

CGMmePlaybackSkipFSMMsg *CGMmePlaybackSkipFSMMsg::create(const int &event)
{
    return new CGMmePlaybackSkipFSMMsg(event);
}

CGMmePlaybackMainFSMMsg *CGMmePlaybackMainFSMMsg::create(const int &event)
{
    return new CGMmePlaybackMainFSMMsg(event);
}

void CGMmePlaybackImpl::init()
{
    mMainFSM.setPlayMode(0);
    mMainFSM.resetDevicePlayState();
    mMainFSM.setDeviceSpeed(0);
    mMainFSM.setDeviceFileId(s_noFileId);
    mMainFSM.setStatus(-1, -1, -1, -1);
    mMainFSM.setRequestedPlayState(0);
    mMainFSM.set138(0);
    mMainFSM.setF8(0);
    mMainFSM.setFc(0);
    mMainFSM.setAutoPause(mDevCtrl->getConfig().m_8);
    mMainFSM.set134(0);
    mMainFSM.setLastStopReceivedWasUnexpected(0);
    mMainFSM.set160(0);
    mMainFSM.setNextFileId(s_noFileId);
    mMainFSM.setPlayedFileId(s_noFileId);
    mSkipFSM.reset(s_noFileId);
    mPlaybackIf.setPlayMode(0);
    setRandomMode(0);
    setRepeatMode(0);
    setScanMode(0);
    mTrackSessionId = 0;
    m_3f4 = 0;
    m_3f8 = 0;
    m_3fc = 0;
    m_400 = 0;
    m_404 = 0;
    mNeedToInvalidatePos = 0;
    mSkipActive = 0;
    m_410 = 0;
    mConsecutiveNonplayableFiles = 0;
    m_420 = 0;
    m_trkSessionView.m_random = 0;
    m_trkSessionView.m_repeat = 0;
    m_trkSessionView.m_scan = 0;
    m_430 = 0;
    mStopAdvancedSkip = 0;
}

CAutoPlayInfo::CAutoPlayInfo()
{
    m_current = 0;
    m_next = 0;
    m_10 = 0;
    m_14 = 0;
}

extern const char vtblZoneNotifyEvent[] __asm__("d_0950563c");

CGMmeZoneNotifyEvent::CGMmeZoneNotifyEvent(int type, unsigned int value)
{
    m_vptr = vtblZoneNotifyEvent;
    m_type = type;
    m_data = 0;
    m_fileId.m_lo = value;
}

void CGMmePlaybackIf::sendUpdate(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000007:
        m_120 = 1;
        kind = 0x203;
        break;
    case 0xc0000003:
        m_124 = 1;
        kind = 0x203;
        break;
    case 0xc0000009:
        m_128 = 1;
        kind = 0x203;
        break;
    case 0xc0000000:
        m_state = 1;
        kind = 0x203;
        break;
    case 0xc0000001:
        m_130 = 1;
        kind = 0x203;
        break;
    case 0xc0000002:
        m_134 = 1;
        kind = 0x203;
        break;
    case 0xc0000004:
        m_138 = 1;
        kind = 0x203;
        break;
    case 0xc0000006:
        m_13c = 1;
        kind = 0x203;
        break;
    case 0xc0000005:
        m_140 = 1;
        kind = 0x203;
        break;
    case 0xc0000008:
        m_144 = 1;
        kind = 0x203;
        break;
    case 0xc000000a:
        m_148 = 1;
        kind = 0x203;
        break;
    case 0xc000000d:
        m_14c = 1;
        kind = 0x203;
        break;
    case 0xc000000b:
        m_150 = 1;
        kind = 0x203;
        break;
    case 0xc000000c:
        m_154 = 1;
        kind = 0x203;
        break;
    case 0x80000000:
        kind = 0x201;
        break;
    case 0x80000001:
        kind = 0x201;
        break;
    case 0x80000002:
        kind = 0x201;
        break;
    case 0x80000003:
        kind = 0x201;
        break;
    case 0x80000004:
        kind = 0x201;
        break;
    case 0x80000006:
        kind = 0x201;
        break;
    case 0x80000005:
        kind = 0x201;
        break;
    case 12:
        request = 0x80000002;
        kind = 0x204;
        break;
    case 23:
        request = 0x80000003;
        kind = 0x204;
        break;
    case 35:
        request = 0x80000006;
        kind = 0x204;
        break;
    case 32:
        request = 0x80000005;
        kind = 0x204;
        break;
    case 30:
        request = 0x80000005;
        kind = 0x204;
        break;
    case 31:
        request = 0x80000005;
        kind = 0x204;
        break;
    }
    int client = findClient(request);
    if (client >= 0)
        send(client, new CPlaybackStubMsg(m_clients.at(client).m_address, kind, id));
}

void CGMmePlaybackImpl::setRandomMode(const int &mode)
{
    if (mMainFSM.getPlayMode() == 0 && mode > 99) {
        mPlaybackIf.notifyError(1, 26, 0ULL);
        return;
    }
    if (isConnected() != 0 && (mTrackSessionId != 0 || mMainFSM.get138() == 5)) {
        if (mode != m_trkSessionView.m_random || m_400 != 0)
            requestRandomMode(mode);
    } else {
        mPlaybackIf.setRandomMode(mode);
    }
    m_trkSessionView.m_random = mode;
}

void CGMmePlaybackImpl::setRepeatMode(const int &mode)
{
    if (mMainFSM.getPlayMode() == 0 && mode > 99) {
        mPlaybackIf.notifyError(1, 26, 0ULL);
        return;
    }
    if (isConnected() != 0 && (mTrackSessionId != 0 || mMainFSM.get138() == 5)) {
        if (mode != m_trkSessionView.m_repeat || m_400 != 0)
            requestRepeatMode(mode);
    } else {
        mPlaybackIf.setRepeatMode(mode);
    }
    m_trkSessionView.m_repeat = mode;
}

void CGMmePlaybackImpl::setScanMode(const int &mode)
{
    if (isConnected() != 0) {
        if (mode != m_trkSessionView.m_scan)
            requestScanMode(mode);
    } else {
        mPlaybackIf.setScanMode(mode);
    }
    m_trkSessionView.m_scan = mode;
}

void CGMmePlaybackImpl::requestRandomMode(const int &mode)
{
    int value = 0;
    switch (mode) {
    case 0:
        value = 0;
        break;
    case 1:
        value = 1;
        break;
    case 100:
        value = 3;
        break;
    case 101:
        value = 4;
        break;
    case 102:
        value = 2;
        break;
    case 103:
        value = 1;
        break;
    }
    int err = mmeSetRandom(mHandle, value);
    if (err == 0)
        mSkipFSM.setA0(0);
    else
        checkError(err);
}

void CGMmePlaybackImpl::requestRepeatMode(const int &mode)
{
    int value = 0;
    switch (mode) {
    case 0:
        value = 0;
        break;
    case 2:
        value = 1;
        break;
    case 1:
        value = 2;
        break;
    case 100:
        value = 3;
        break;
    case 101:
        value = 4;
        break;
    }
    checkError(mmeSetRepeat(mHandle, value));
}

void CGMmePlaybackImpl::requestScanMode(const int &mode)
{
    int value = 0;
    if (mode == 1)
        value = mDevCtrl->getConfig().m_scanTime;
    checkError(mmeSetScan(mHandle, value));
}

void CGMmePlaybackImpl::restoreTrackSession(const unsigned long long &id)
{
    if (isConnected() != 0) {
        mMainFSM.set138(4);
        if (restore(id) == 0)
            mPlaybackIf.notifyError(1, 10, id);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::attachOutput(const unsigned long long &id)
{
    if (isConnected() != 0) {
        int err = mmeAttachOutput(mHandle, id);
        if (err != 0)
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::detachOutput(const unsigned long long &id)
{
    if (isConnected() != 0) {
        int err = mmeDetachOutput(mHandle, id);
        if (err != 0)
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::deleteBookmark(const unsigned long long &id)
{
    if (isConnected() != 0) {
        int err = mmeDeleteBookmark(mHandle, id, 0ULL);
        if (err == 0)
            mDevCtrl->m_dms.tableChanged(tableBookmarks);
        else
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::deleteTrackSession(const unsigned long long &id)
{
    if (isConnected() != 0) {
        if (id != mTrackSessionId || mMainFSM.getDevicePlayState() == 7 || mMainFSM.getRequestedPlayState() == 7) {
            if (id == mTrackSessionId)
                setTrackSession(noTrackSession);
            int err = mmeDeleteTrackSession(mHandle, id);
            if (err == 0)
                mDevCtrl->m_dms.tableChanged(tableTrackSessions);
            else
                checkError(err);
        } else {
            mPlaybackIf.notifyError(1, 10, id);
        }
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::resumeBookmark(const unsigned long long &id)
{
    if (mMainFSM.getDevicePlayState() == 7 || mMainFSM.getRequestedPlayState() == 7) {
        mMainFSM.set138(6);
        mMainFSM.setBookmarkId(id);
    } else if (mMainFSM.getDevicePlayState() == 2 || mMainFSM.getRequestedPlayState() == 2) {
        int err = mmeResumeBookmark(mHandle, id);
        if (err != 0) {
            mMainFSM.setRequestedPlayState(0);
            handleError(err);
        } else {
            m_3f4 = 1;
        }
    } else {
        mPlaybackIf.notifyError(1, 4, 0ULL);
    }
}

void CGMmePlaybackImpl::resume(const unsigned long long &msid)
{
    mMainFSM.set138(5);
    mMainFSM.setResumeMsid(msid);
    if ((mMainFSM.getRequestedPlayState() == 0 && mMainFSM.getDevicePlayState() == 2) || mMainFSM.getRequestedPlayState() == 2) {
        mMainFSM.prepareResume();
        handleError(mmeStop(mHandle));
    }
    if ((mMainFSM.getRequestedPlayState() == 0 && mMainFSM.getDevicePlayState() == 3) || mMainFSM.getRequestedPlayState() == 3)
        m_404 = 1;
}

void CGMmePlaybackImpl::setTrackSession(const unsigned long long &id)
{
    if (isConnected() != 0) {
        mSkipFSM.resetPosition(s_noFileId);
        mMainFSM.set138(0);
        unsigned long long session = id;
        if (session != 0) {
            if (restore(id) == 0)
                mPlaybackIf.notifyError(1, 10, id);
        } else if (mMainFSM.getDevicePlayState() == 7 || mMainFSM.getRequestedPlayState() == 7) {
            int err = mmeSetTrackSession(mHandle, 0ULL);
            if (err == 0) {
                mTrackSessionId = session;
                mPlaybackIf.updateTrackSession(mTrackSessionId);
            } else {
                checkError(err);
            }
        } else {
            mPlaybackIf.notifyError(1, 10, id);
        }
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::createBookmark(int type)
{
    unsigned long long id = 0;
    if (isConnected() != 0) {
        int err = mmeCreateBookmark(mHandle, type, &id);
        if (err != 0)
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
    mDevCtrl->m_dms.tableChanged(tableBookmarks);
    mPlaybackIf.bookmarkCreated(id);
}

void CGMmePlaybackImpl::errorNotPossible()
{
    mPlaybackIf.notifyError(1, 3, 0ULL);
}

void CGMmePlaybackImpl::errorNotConnected()
{
    mPlaybackIf.notifyError(1, 1, 0ULL);
}

void CGMmePlaybackImpl::errorWrongState()
{
    mPlaybackIf.notifyError(1, 4, 0ULL);
}

void CGMmePlaybackImpl::setRequestedModes(const int &f8, const int &fc)
{
    mMainFSM.setF8(f8);
    mMainFSM.setFc(fc);
    if (mMainFSM.getRequestedPlayState() == 2) {
        mMainFSM.setDeviceSpeed(1000);
        m_420 = 1;
    }
}

void CGMmePlaybackImpl::showStopped()
{
    if (m_410 == 0)
        mPlaybackIf.setPlayState(0, 1000);
}

void CGMmePlaybackImpl::showPlaying()
{
    if (m_410 == 0)
        mPlaybackIf.setPlayState(1, 0);
}

void CGMmePlaybackImpl::showPlayingReset()
{
    mPlaybackIf.setPlayState(1, 0);
    mMainFSM.setRequestedPlayState(0);
    mMainFSM.setLastStopReceivedWasUnexpected(0);
    mMainFSM.set160(0);
}

void CGMmePlaybackImpl::showPaused()
{
    mPlaybackIf.setPlayState(2, 0);
}

void CGMmePlaybackImpl::markStopUnexpected()
{
    mMainFSM.setLastStopReceivedWasUnexpected(1);
}

void CGMmePlaybackImpl::mark160()
{
    mMainFSM.set160(1);
}

void CGMmePlaybackImpl::showFastSlow()
{
    if (mMainFSM.getF8() == 0) {
        if ((unsigned)mMainFSM.getFc() > 999)
            mPlaybackIf.setPlayState(3, mMainFSM.getFc());
        else
            mPlaybackIf.setPlayState(5, mMainFSM.getFc());
    } else {
        if ((unsigned)mMainFSM.getFc() > 999)
            mPlaybackIf.setPlayState(4, mMainFSM.getFc());
        else
            mPlaybackIf.setPlayState(6, mMainFSM.getFc());
    }
}

void CGMmePlaybackImpl::showStoppedReset()
{
    mPlaybackIf.setPlayState(2, 0);
    mPlaybackIf.resetTimeInfo();
    if (mPlaybackIf.mediaInfoState().m_video == 2)
        mPlaybackIf.resetVideoInfo();
    if (mPlaybackIf.mediaInfoState().m_audio == 2)
        mPlaybackIf.resetAudioInfo();
    mMainFSM.setRequestedPlayState(0);
    mMainFSM.setLastStopReceivedWasUnexpected(0);
    mMainFSM.set160(0);
}

void CGMmePlaybackImpl::requestFile(const unsigned long long &fid)
{
    mSkipFSM.setRequestFile(fid, s_noRequestFileId, s_noRequestPath);
}

void CGMmePlaybackImpl::triggerStop()
{
    CHBTrace trace(&traceTriggerStop);
    if (mMainFSM.getRequestedPlayState() == 2
        || (mMainFSM.getRequestedPlayState() == 3 && mMainFSM.getDevicePlayState() == 7))
        m_3f8 = 1;
    if (mMainFSM.get164() && mMainFSM.get138() == 5) {
        mTrackSessionId = 0;
        mPlaybackIf.updateTrackSession(mTrackSessionId);
    }
    mSkipFSM.abort();
    trace.info(msgStopStoredFile, mFileChangeData.m_storedSkipViewIdx,
        (int)mDms.getAbsoluteStoredSkipViewFile(mFileChangeData.m_storedSkipViewIdx - 1), (int)mLastErrorFid);
    if (mDms.getAbsoluteStoredSkipViewFile(mFileChangeData.m_storedSkipViewIdx - 1) == mLastErrorFid) {
        trace.info(msgStopResetSkipCounter);
        mConsecutiveNonplayableFiles = 0;
        mFileChangeData.m_storedSkipViewIdx = 0;
        mSkipFSM.setSkipCounter(0);
    }
    m_404 = 0;
    int err = mmeStop(mHandle);
    if (err != 0)
        handleError(err);
    mMainFSM.setRequestedPlayState(7);
    if (mMainFSM.getDeviceFileId() != 0) {
        mSkipFSM.setFileId(mMainFSM.getDeviceFileId());
        mSkipFSM.setTime(mMainFSM.getTime());
        mMainFSM.set138(1);
    }
    m_410 = 0;
}

void CGMmePlaybackImpl::skipPaused(const int &direction, const int &force)
{
    if (mDevCtrl->getConfig().getEnhancedSkipEnabled() && mMainFSM.getPlayMode() == 0) {
        if (force)
            mSkipFSM.forceskip(direction);
        else
            mSkipFSM.skip(direction);
        return;
    }
    mmeSetAutoPause(mHandle, 1);
    m_3fc = 1;
    int err;
    if (direction == 0)
        err = mmeNext(mHandle);
    else
        err = mmePrev(mHandle);
    if (err == 0)
        m_3f4 = 1;
    else
        handleError(err);
    mmeSetAutoPause(mHandle, mMainFSM.getAutoPause() ^ 1);
}

void CGMmePlaybackImpl::storePlayPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time)
{
    if (fid != 0) {
        mSkipFSM.setPath(path);
        mSkipFSM.setTime(time);
        mSkipFSM.setIndex(-1);
        if (isEmptyString(path)) {
            mSkipFSM.setFileId(fid);
            mSkipFSM.setMsid(s_noRequestFileId);
            mMainFSM.set138(1);
        } else {
            mSkipFSM.setFileId(s_noFileId);
            mSkipFSM.setMsid(fid);
            mMainFSM.set138(3);
        }
    } else if (idx != -1) {
        mSkipFSM.setFileId(s_noFileId);
        mSkipFSM.setIndex(idx);
        mSkipFSM.setTime(time);
        mSkipFSM.setMsid(s_noRequestFileId);
        mSkipFSM.setPath(s_noRequestPath);
        mMainFSM.set138(2);
    } else {
        mMainFSM.set138(0);
    }
}

int CGMmePlaybackImpl::doSetPlayPos(const unsigned long long &fid, const int &idx, const CHBString &path,
    const int &time, const int pause, int force)
{
    CHBTrace trace(&traceDoSetPlayPos);
    int result = 0;
    int forced = force;
    if (mNeedToInvalidatePos)
        forced = 1;
    if (m_430 & s_noNextViewMask)
        forced = 1;
    if (mMainFSM.getPlayMode() == 0 && mConsecutiveNonplayableFiles == 0
        && mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles()
        && mDevCtrl->getConfig().getEnhancedSkipEnabled() && fid > 0
        && (mStopAdvancedSkip & 1) == 0 && mMainFSM.getDevicePlaylistLen() > 0) {
        mFileChangeData.m_fid = fid;
        mFileChangeData.m_8 = mDms.getAbsoluteTracksessionPos(fid);
        trace.info(msgSavedFidOnSetPlayPos, (int)mFileChangeData.m_fid, mFileChangeData.m_8);
        mFileChangeData.m_storedSkipViewIdx = mDms.storeSkipView(mFileChangeData.m_8,
            mDevCtrl->getConfig().getMaxNumOfConsecutiveNonplayableFiles(), fid);
    }
    if (pause) {
        doSetAutoPause(1);
        m_3fc = 1;
    }
    int pos;
    if (mMainFSM.getPlayMode() == 0)
        pos = mMainFSM.getDevicePlaylistPos();
    else if (mMainFSM.getPlayMode() == 2 || mMainFSM.getPlayMode() == 3)
        pos = mMainFSM.getViewPos();
    else if (mMainFSM.getViewLen() <= 1)
        pos = mMainFSM.getDevicePlaylistPos();
    else
        pos = mMainFSM.getViewPos();
    int err;
    if (fid == 0 && idx == -1 && isEmptyString(path)) {
        trace.info(msgPlayFromStart);
        err = mmePlay(mHandle, 0);
        if (err == 0) {
            m_3f4 = 1;
            mMainFSM.setDeviceFileId(s_noFileId);
            mMainFSM.setDevicePlaylistPos(-1);
        } else {
            checkError(err);
            result = err;
        }
    } else if ((mMainFSM.getDeviceFileId() != fid && fid != 0 && isEmptyString(path))
        || (pos != idx && idx != -1) || forced || !isEmptyString(path)) {
        if (time > 0 && isClear(pause)) {
            doSetAutoPause(1);
            m_3fc = 1;
        }
        if (idx == -1) {
            if (isEmptyString(path)) {
                err = mmePlay(mHandle, fid);
                mMainFSM.setDevicePlaylistPos(-1);
            } else {
                err = mmePlayFile(mHandle, fid, path);
                mMainFSM.setDeviceFileId(s_noFileId);
                mMainFSM.setDevicePlaylistPos(-1);
            }
        } else {
            err = mmePlayAt(mHandle, idx);
            mMainFSM.setDeviceFileId(s_noFileId);
        }
        if (err == 0) {
            m_3f4 = 1;
        } else {
            checkError(err);
            result = err;
        }
        if (time > 0) {
            if (!pause)
                doSetAutoPause(mMainFSM.getAutoPause() ^ 1);
            err = mmeSeekToTime(mHandle, time);
            checkError(err);
            if (!pause) {
                err = mmePlaySetSpeed(mHandle, 1000);
                checkError(err);
            }
        }
    } else if (time >= 0 && absValue(mMainFSM.getTime() - time) > 1000) {
        checkError(mmeSeekToTime(mHandle, time));
    }
    if (pause)
        doSetAutoPause(mMainFSM.getAutoPause() ^ 1);
    return result;
}

void CGMmePlaybackImpl::setPosPaused(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time)
{
    if (mDevCtrl->getConfig().getEnhancedSkipEnabled() && mMainFSM.getPlayMode() == 0) {
        mSkipFSM.setPos(fid, idx, path, time);
        return;
    }
    if (mMainFSM.getPlayMode() == 3) {
        restartPos(fid, idx, path, time);
        m_404 = 1;
    } else {
        int err = doSetPlayPos(fid, idx, path, time, 1, 0);
        if (err != 0)
            handleError(err);
    }
}

void CGMmePlaybackImpl::setPosPlaying(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time)
{
    if (mDevCtrl->getConfig().getEnhancedSkipEnabled() && mMainFSM.getPlayMode() == 0) {
        mSkipFSM.setPos(fid, idx, path, time);
        return;
    }
    int err = doSetPlayPos(fid, idx, path, time, 0, 0);
    if (err != 0)
        handleError(err);
}

void CGMmePlaybackImpl::updatePlayPosition()
{
    CPlayPosition pos;
    pos.m_fileId = mMainFSM.getDeviceFileId();
    pos.m_time = mMainFSM.getTime();
    pos.m_duration = mMainFSM.getDuration();
    if (mMainFSM.getPlayMode() == 0) {
        pos.m_pos = mMainFSM.getDevicePlaylistPos();
        pos.m_length = mMainFSM.getDevicePlaylistLen();
    } else if (mMainFSM.getPlayMode() == 2 || mMainFSM.getPlayMode() == 3) {
        pos.m_pos = mMainFSM.getViewPos();
        pos.m_length = mMainFSM.getViewLen();
    } else if (mMainFSM.getViewLen() <= 1) {
        pos.m_pos = mMainFSM.getDevicePlaylistPos();
        pos.m_length = mMainFSM.getDevicePlaylistLen();
    } else {
        pos.m_pos = mMainFSM.getViewPos();
        pos.m_length = mMainFSM.getViewLen();
    }
    mPlaybackIf.setPlayPosition(pos);
}

void CGMmePlaybackImpl::notifyFileEnd()
{
    if (mMainFSM.getDevicePlayState() == 5 || mMainFSM.getDevicePlayState() == 9)
        mPlaybackIf.notifyEvent(1, mMainFSM.getDeviceFileId(), mMainFSM.getPlayedFileId());
    else
        mPlaybackIf.notifyEvent(2, mMainFSM.getDeviceFileId(), mMainFSM.getPlayedFileId());
    mPlaybackIf.resetTimeInfo();
}

void CGMmePlaybackImpl::onPlayStarted()
{
    if (mPlaybackIf.getState() == 2)
        mPlaybackIf.resetTimeInfo();
    mPlaybackIf.notifyEvent(0, mMainFSM.getDeviceFileId(), mMainFSM.getPlayedFileId());
    if (mDevCtrl->getConfig().m_8) {
        if (mMainFSM.getAutoPause() == 0) {
            mMainFSM.setAutoPause(1);
            doSetAutoPause(0);
        }
    } else if (mMainFSM.getAutoPause()) {
        mMainFSM.setAutoPause(0);
        doSetAutoPause(1);
    }
}

void CGMmePlaybackImpl::onListFinished(const int &reason)
{
    CHBTrace trace(&traceListFinished);
    if (reason == 0)
        mPlaybackIf.notifyEvent(3, s_noFileId, m_414);
    else
        mPlaybackIf.notifyEvent(4, s_noFileId, m_414);
    mPlaybackIf.resetTimeInfo();
    mSkipFSM.resetPosition(s_noFileId);
    mMainFSM.set138(0);
    mMainFSM.setDeviceFileId(s_noFileId);
    trace.info(msgFinishedStoredFile, mFileChangeData.m_storedSkipViewIdx,
        (int)mDms.getAbsoluteStoredSkipViewFile(mFileChangeData.m_storedSkipViewIdx - 1), (int)mLastErrorFid);
    if (mDms.getAbsoluteStoredSkipViewFile(mFileChangeData.m_storedSkipViewIdx - 1) == mLastErrorFid) {
        trace.info(msgFinishedResetSkipCounter);
        mConsecutiveNonplayableFiles = 0;
        mFileChangeData.m_storedSkipViewIdx = 0;
        mSkipFSM.setSkipCounter(0);
    }
}

void CGMmePlaybackImpl::skipExecute()
{
    int pause = 0;
    if ((mMainFSM.getRequestedPlayState() == 0 && mMainFSM.getDevicePlayState() == 3)
        || mMainFSM.getRequestedPlayState() == 3)
        pause = 1;
    const unsigned long long &skipFid = mSkipFSM.getFid();
    int idx = mSkipFSM.getIndex();
    unsigned long long fid = skipFid;
    const CHBString &path = mSkipFSM.getPath();
    if (!isEmptyString(path))
        fid = mSkipFSM.getMsid();
    int err = doSetPlayPos(fid, idx, path, mSkipFSM.getTime(), pause, 1);
    if (err != 0) {
        mSkipFSM.postEvent(0);
        checkError(err);
    }
}

void CGMmePlaybackImpl::skipFinished()
{
    mSkipFSM.set98(1);
    mSkipFSM.setTime(-1);
    mSkipFSM.setError(0);
    mSkipFSM.setOffset(0);
    mSkipFSM.setIndex(-1);
    mSkipFSM.setMsid(s_noRequestFileId);
    mSkipFSM.setPath(s_noRequestPath);
    mPlaybackIf.resetSkipPreview();
}

void CGMmePlaybackImpl::updateSkipOffset()
{
    if (mSkipFSM.getA0())
        mSkipFSM.setOffset(mDms.getRelativeTracksessionPos(mSkipFSM.getFileId()));
}

void CGMmePlaybackImpl::trackSessionViewChanged()
{
    int offset;
    if (mSkipFSM.getFileId() != 0)
        offset = mDms.getRelativeTracksessionPos(mSkipFSM.getFileId());
    else
        offset = mSkipFSM.getOffset();
    if (offset != (int)0x80000000) {
        mSkipFSM.setOffset(offset);
        mSkipFSM.setError(0);
    } else {
        mSkipFSM.setOffset(0);
        mSkipFSM.setError(0);
        offset = 0;
    }
    unsigned long long fid = mDms.getRelativeTracksessionFileId(offset);
    if (fid != 0) {
        mSkipFSM.setFileId(fid);
    } else {
        offset = 0;
        mSkipFSM.setFileId(mMainFSM.getDeviceFileId());
        mSkipFSM.setOffset(0);
    }
    CSkipPreview preview;
    preview.m_fileId = fid;
    preview.m_index = mMainFSM.getDevicePlaylistPos() + offset;
    if (mMainFSM.getDevicePlaylistPos() == -1)
        preview.m_index = mDms.getPos() + offset;
    preview.m_state = mSkipFSM.getError();
    mPlaybackIf.setSkipPreview(preview);
}

void CGMmePlaybackImpl::saveTrackSessionState()
{
    if (isConnected() != 0) {
        if (mMainFSM.getDevicePlayState() != 7 && mMainFSM.getRequestedPlayState() != 7) {
            int err = mmeTrksessionSaveState(mHandle);
            if (err != 0)
                handleError(err);
        } else {
            mPlaybackIf.notifyError(1, 4, 0ULL);
        }
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::updateTrackSessionView()
{
    CHBTrace trace(&traceTrackSessionViewUpdate);
    if (g_traceAdvancedSkip) {
        for (int i = 0; i <= mDms.getTracksessionSize() - 1; i++)
            trace.info(msgViewBefore, mDms.getPos(), mDms.getAbsoluteTracksessionPos(mDms.getAbsoluteTracksessionFileId(i)),
                (int)mDms.getAbsoluteTracksessionFileId(i));
    }
    if (isConnected() != 0) {
        int err = mmeTrksessionviewUpdate(mHandle);
        if (err == 0) {
            if (mDevCtrl->getConfig().getUseTrackSessionArray()) {
                mDms.updTrkSessionView(mTrackSessionId, &m_trkSessionView);
                mPlaybackIf.notifyListEvent(1, mTrackSessionId);
                if (g_traceAdvancedSkip) {
                    for (int i = 0; i <= mDms.getTracksessionSize() - 1; i++)
                        trace.info(msgViewAfter, mDms.getPos(), mDms.getAbsoluteTracksessionPos(mDms.getAbsoluteTracksessionFileId(i)),
                            (int)mDms.getAbsoluteTracksessionFileId(i));
                }
            }
        } else {
            handleError(err);
        }
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::writeTrackSessionView()
{
    if (isConnected() != 0)
        handleError(mmeTrksessionviewWriteDb(mHandle));
    else
        mPlaybackIf.notifyError(1, 1, 0ULL);
}

void CGMmePlaybackImpl::pressButton(const int &button)
{
    if (isConnected() != 0) {
        int key;
        switch (button) {
        case 0:
            key = 11;
            break;
        case 1:
            key = 10;
            break;
        case 2:
            key = 12;
            break;
        case 3:
            key = 13;
            break;
        case 4:
            key = 14;
            break;
        case 5:
            key = 3;
            break;
        case 6:
            key = 4;
            break;
        case 7:
            key = 5;
            break;
        case 8:
            key = 6;
            break;
        case 9:
            key = 7;
            break;
        case 10:
            key = 8;
            break;
        case 11:
            key = 27;
            break;
        case 12:
            key = 26;
            break;
        case 14:
            key = 28;
            break;
        case 15:
            key = 0;
            break;
        case 16:
            key = 1;
            break;
        case 29:
            key = 29;
            break;
        case 30:
            key = 30;
            break;
        case 31:
            key = 31;
            break;
        case 32:
            key = 32;
            break;
        case 33:
            key = 33;
            break;
        case 34:
            key = 34;
            break;
        case 35:
            key = 35;
            break;
        case 36:
            key = 36;
            break;
        case 37:
            key = 37;
            break;
        case 38:
            key = 38;
            break;
        default:
            mPlaybackIf.notifyError(1, 6, 0ULL);
            return;
        }
        int err = mmeButton(mHandle, key);
        if (err != 0)
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::setOutputAttributes(const unsigned long long &id, const COutputAttributes &attr)
{
    if (isConnected() != 0) {
        CPlayOutputAttr out;
        out.m_attr[0] = attr.m_attr[0];
        out.m_attr[1] = attr.m_attr[1];
        out.m_attr[2] = attr.m_attr[2];
        out.m_attr[3] = attr.m_attr[3];
        out.m_10 = attr.m_10;
        int err = mmePlaySetOutputAttr(mHandle, id, &out);
        if (err != 0)
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::setVideoProperties(const int &format, const CVideoSettings &settings)
{
    if (isConnected() != 0) {
        CVideoProperties props;
        switch (format) {
        case 0:
            props.m_mask = 8;
            props.m_aspect = 0;
            break;
        case 1:
            props.m_mask = 8;
            props.m_aspect = 1;
            break;
        case 2:
            props.m_mask = 8;
            props.m_aspect = 2;
            break;
        case 3:
            props.m_mask = 8;
            props.m_aspect = 3;
            break;
        case 5:
            props.m_mask = 0;
            props.m_values[0] = settings.m_values[0];
            props.m_values[1] = settings.m_values[1];
            props.m_values[2] = settings.m_values[2];
            props.m_values[3] = settings.m_values[3];
            props.m_values[4] = settings.m_values[4];
            props.m_values[5] = settings.m_values[5];
            props.m_values[6] = settings.m_values[6];
            props.m_values[7] = settings.m_values[7];
            props.m_values[8] = settings.m_values[8];
            props.m_values[9] = settings.m_values[9];
            props.m_reserved = 0;
            break;
        default:
            props.m_mask = 1;
            break;
        }
        int err = mmeVideoSetProperties(mHandle, &props);
        if (err != 0)
            handleError(err);
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
}

void CGMmePlaybackImpl::createTrackSession(const CHBString &statement, int activate)
{
    if (isConnected() != 0) {
        unsigned long long id = 0;
        int err;
        if (mMainFSM.getPlayMode() == 0 || mMainFSM.getPlayMode() == 2 || mMainFSM.getPlayMode() == 3)
            err = mmeNewTrackSession(mHandle, statement, 0, &id);
        else
            err = mmeNewTrackSession(mHandle, statement, 1, &id);
        if (err == 0) {
            mPlaybackIf.trackSessionCreated(id);
            if (activate) {
                mSkipFSM.resetPosition(s_noFileId);
                mMainFSM.set138(0);
                if (restore(id)) {
                    requestRandomMode(m_trkSessionView.m_random);
                    requestRepeatMode(m_trkSessionView.m_repeat);
                }
            } else {
                mDevCtrl->m_dms.tableChanged(tableTrackSessions);
            }
        } else {
            mPlaybackIf.trackSessionCreated(noTrackSession);
            checkError(err);
        }
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
        mPlaybackIf.trackSessionCreated(noTrackSession);
    }
}

void CGMmePlaybackImpl::setPlayMode(const int &mode)
{
    int previous = mMainFSM.getPlayMode();
    mMainFSM.setPlayMode(mode);
    mPlaybackIf.setPlayMode(mode);
    mSkipFSM.resetPosition(s_noFileId);
    mMainFSM.set138(0);
    if (previous != 0 && mode == 0) {
        if (m_trkSessionView.m_random > 99)
            setRandomMode(0);
        if (m_trkSessionView.m_repeat > 99)
            setRepeatMode(0);
    }
}

void CGMmePlaybackImpl::connected()
{
    unsigned long long id;
    int err = mmeGetCcid(mHandle, &id);
    if (err == 0)
        mPlaybackIf.setZoneId(id);
    else
        checkError(err);
    mPlaybackIf.setPlayState(2);
    mPlaybackIf.updateTrackSession(mTrackSessionId);
    requestScanMode(m_trkSessionView.m_scan);
    if (mTrackSessionId != 0) {
        checkError(mmeSetTrackSession(mHandle, mTrackSessionId));
        requestRandomMode(m_trkSessionView.m_random);
        requestRepeatMode(m_trkSessionView.m_repeat);
    }
    doSetAutoPause(mMainFSM.getAutoPause() ^ 1);
    checkError(mmePlaySetTransition(mHandle, 0, mDevCtrl->getConfig().m_transition));
    CPlayOutputAttr attr;
    err = mmePlayGetOutputAttr(mHandle, 0, &attr);
    if (err == 0) {
        CTimeInfo info;
        info.m_0 = attr.m_attr[0];
        info.m_4 = attr.m_attr[1];
        info.m_8 = attr.m_attr[2];
        info.m_c = attr.m_attr[3];
        info.m_10 = attr.m_10;
        mPlaybackIf.setTimeInfo(info);
    } else {
        checkError(err);
    }
}

void CGMmePlaybackImpl::requestAutoPause(int pause)
{
    mMainFSM.setAutoPause(pause);
    if (isConnected() != 0)
        doSetAutoPause(pause ^ 1);
    else
        updateAutoPlayInfo();
}

void CGMmePlaybackImpl::onPauseReached()
{
    mMainFSM.set134(1);
    updateAutoPlayInfo();
}

void CGMmePlaybackImpl::onFastSlowStarted()
{
    if (mMainFSM.getFast() == 0) {
        if ((unsigned)mMainFSM.getDeviceSpeed() > 999)
            mPlaybackIf.setPlayState(3, mMainFSM.getDeviceSpeed());
        else
            mPlaybackIf.setPlayState(5, mMainFSM.getDeviceSpeed());
    } else {
        if ((unsigned)mMainFSM.getDeviceSpeed() > 999)
            mPlaybackIf.setPlayState(4, mMainFSM.getDeviceSpeed());
        else
            mPlaybackIf.setPlayState(6, mMainFSM.getDeviceSpeed());
    }
    mMainFSM.set134(0);
    updateAutoPlayInfo();
    mMainFSM.setRequestedPlayState(0);
    mMainFSM.setLastStopReceivedWasUnexpected(0);
    mMainFSM.set160(0);
}

void CGMmePlaybackImpl::onPlayResumed()
{
    mPlaybackIf.setPlayState(0, 1000);
    mMainFSM.set134(0);
    updateAutoPlayInfo();
    mMainFSM.setRequestedPlayState(0);
    mMainFSM.setLastStopReceivedWasUnexpected(0);
    mMainFSM.set160(0);
}

void CGMmePlaybackImpl::disconnected()
{
    mSkipFSM.abort();
    mPlaybackIf.resetPlayState();
    mPlaybackIf.resetTimeInfo();
    mPlaybackIf.resetTrackSession();
    mPlaybackIf.resetSkipPreview();
    if (mMainFSM.getDeviceFileId() != 0) {
        mSkipFSM.setFileId(mMainFSM.getDeviceFileId());
        mSkipFSM.setTime(mMainFSM.getTime());
        mMainFSM.set138(1);
    } else {
        mMainFSM.set138(0);
    }
    mMainFSM.setDevicePlayState(7);
    mMainFSM.setDeviceSpeed(0);
    mMainFSM.setDeviceFileId(s_noFileId);
    mMainFSM.setStatus(-1, -1, -1, -1);
    mMainFSM.setRequestedPlayState(0);
    mMainFSM.setAutoPause(mDevCtrl->getConfig().m_8);
    mMainFSM.setLastStopReceivedWasUnexpected(0);
    mMainFSM.set160(0);
    mMainFSM.set134(0);
    mMainFSM.setNextFileId(s_noFileId);
    mMainFSM.setPlayedFileId(s_noFileId);
    updateAutoPlayInfo();
    mPlaybackIf.sendUpdate(0xc000000d);
    mPlaybackIf.sendUpdate(0xc000000a);
    mPlaybackIf.sendUpdate(0xc000000c);
    mPlaybackIf.sendUpdate(0xc0000009);
    m_3f4 = 0;
    m_3f8 = 0;
    m_3fc = 0;
    m_400 = 0;
    m_404 = 0;
    mNeedToInvalidatePos = 0;
    mSkipActive = 0;
    mConsecutiveNonplayableFiles = 0;
    m_420 = 0;
    m_410 = 0;
}

void CGMmePlaybackImpl::notifyPlayState(int state)
{
    CMmePlayState playState;
    playState.m_state = state;
    switch (state) {
    case 3:
    case 7:
        playState.m_speed = 0;
        break;
    case 2:
        playState.m_speed = 1000;
        break;
    default:
        playState.m_speed = mMainFSM.getDeviceSpeed();
        break;
    }
    CGMmeZoneNotifyEvent ev(playState);
    CGMmeZoneNotifyMsg *msg = CGMmeZoneNotifyMsg::create(ev);
    msg->m_target = &mDevCtrl->m_queue;
    msg->post();
}

void CGMmePlaybackImpl::checkPlayState()
{
    CPlayStatusInfo status;
    int err = mmePlayGetStatus(mHandle, &status);
    if (err == 0) {
        if (isStoppedState(status.m_info[0]) || status.m_info[0] == 0) {
            mMainFSM.setRequestedPlayState(0);
            notifyPlayState(7);
        }
    } else {
        checkError(err);
    }
}

void CGMmePlaybackImpl::continueFastSlow()
{
    int err;
    if (mMainFSM.getF8() == 0)
        err = mmePlaySetSpeed(mHandle, mMainFSM.getFc());
    else
        err = mmePlaySetSpeed(mHandle, -mMainFSM.getFc());
    if (err != 0) {
        handleError(err);
        mmeStop(mHandle);
        mMainFSM.setRequestedPlayState(0);
        notifyPlayState(7);
    }
}

void CGMmePlaybackImpl::continueNormalSpeed()
{
    int err = mmePlaySetSpeed(mHandle, 1000);
    if (err != 0) {
        handleError(err);
        mmeStop(mHandle);
        mMainFSM.setRequestedPlayState(0);
        notifyPlayState(7);
    }
}

void CGMmePlaybackImpl::triggerFastSlow(const int &direction, const int &speed)
{
    mSkipFSM.trigger();
    int state;
    int value;
    if (direction == 0) {
        value = speed;
        state = (unsigned)speed > 999 ? 4 : 8;
    } else {
        value = -speed;
        state = (unsigned)speed > 999 ? 5 : 9;
    }
    int err = mmePlaySetSpeed(mHandle, value);
    if (err == 0) {
        if (mMainFSM.getDevicePlayState() != state || m_420)
            mMainFSM.setRequestedPlayState(state);
        mMainFSM.setF8(direction);
        mMainFSM.setFc(speed);
    } else {
        notifyPlayState(mMainFSM.getDevicePlayState());
        handleError(err);
    }
}

int CGMmePlaybackImpl::restore(const unsigned long long &id)
{
    int result = 1;
    int playing = 0;
    if ((mMainFSM.getRequestedPlayState() == 0 && mMainFSM.getDevicePlayState() == 2)
        || mMainFSM.getRequestedPlayState() == 2)
        playing = 1;
    if (mTrackSessionId == 0) {
        CTrkSessionInfo info;
        int err = mmeTrksessionviewGetInfo(mHandle, 0, 0, &info);
        checkError(err);
        mTrackSessionId = info.m_id;
        if (mTrackSessionId != 0 && mTrackSessionId == id)
            mPlaybackIf.updateTrackSession(mTrackSessionId);
    }
    int err = mmeSetTrackSession(mHandle, id);
    if (err == 0) {
        if (id != mTrackSessionId)
            m_400 = 1;
        mTrackSessionId = id;
        if (mMainFSM.getPlayMode() == 0) {
            mSkipFSM.setA0(0);
            mDms.updTrkSessionView(mTrackSessionId, &m_trkSessionView);
        }
    } else if (err == 12 && isSet(playing)) {
        mMainFSM.prepareResume();
        mmeStop(mHandle);
        mmeSetTrackSession(mHandle, id);
        mTrackSessionId = id;
        if (mMainFSM.getPlayMode() == 0) {
            mSkipFSM.setA0(0);
            mDms.updTrkSessionView(mTrackSessionId, &m_trkSessionView);
        }
    } else {
        checkError(err);
        result = 0;
    }
    return result;
}

void CGMmePlaybackImpl::skipRequested(const int &direction)
{
    int offset = mSkipFSM.getOffset();
    if (offset == (int)0x80000000)
        offset = 0;
    if (direction == 0) {
        if (mSkipFSM.getA0()) {
            if (offset < mDms.getNumSuccessors()) {
                mSkipFSM.setError(0);
                offset++;
                mSkipFSM.setTime(mDevCtrl->getConfig().m_skipToStart ? 0 : -1);
            } else if (mDevCtrl->getConfig().m_wrapAround || m_trkSessionView.m_repeat == 1) {
                offset = offset - mDms.getTracksessionSize() + 1;
                mSkipFSM.setError(0);
                mSkipFSM.setTime(mDevCtrl->getConfig().m_skipToStart ? 0 : -1);
            } else {
                mSkipFSM.setError(2);
            }
        } else {
            offset++;
            mSkipFSM.setTime(mDevCtrl->getConfig().m_skipToStart ? 0 : -1);
        }
    } else {
        if (mSkipFSM.get98() && mDevCtrl->getConfig().m_restartTime > 0
            && mMainFSM.getTime() >= mDevCtrl->getConfig().m_restartTime) {
            offset = 0;
            mSkipFSM.setTime(0);
        } else if (mSkipFSM.getA0()) {
            if (offset > -mDms.getNumPredecessors()) {
                mSkipFSM.setError(0);
                offset--;
                mSkipFSM.setTime(mDevCtrl->getConfig().m_skipToStart ? 0 : -1);
            } else if (mDevCtrl->getConfig().m_wrapAround || m_trkSessionView.m_repeat == 1) {
                offset = offset + mDms.getTracksessionSize() - 1;
                mSkipFSM.setError(0);
                mSkipFSM.setTime(mDevCtrl->getConfig().m_skipToStart ? 0 : -1);
            } else {
                mSkipFSM.setError(1);
            }
        } else {
            offset--;
            mSkipFSM.setTime(mDevCtrl->getConfig().m_skipToStart ? 0 : -1);
        }
    }
    mSkipFSM.set98(0);
    mSkipFSM.setOffset(offset);
    unsigned long long fid = 0;
    if (mSkipFSM.getA0())
        fid = mDms.getRelativeTracksessionFileId(offset);
    mSkipFSM.setFileId(fid);
    mSkipFSM.setIndex(-1);
    mSkipFSM.setMsid(s_noRequestFileId);
    mSkipFSM.setPath(s_noRequestPath);
    int pos = mMainFSM.getDevicePlaylistPos() + offset;
    if (mMainFSM.getDevicePlaylistPos() == -1)
        pos = mDms.getPos() + offset;
    if ((pos > mMainFSM.getDevicePlaylistLen() || pos <= 0) && mSkipFSM.getError() == 0)
        mSkipFSM.setError(5);
    if (mConsecutiveNonplayableFiles == 0) {
        CSkipPreview preview;
        preview.m_fileId = fid;
        preview.m_index = pos;
        preview.m_state = mSkipFSM.getError();
        mPlaybackIf.setSkipPreview(preview);
    }
}

void CGMmePlaybackImpl::posRequested(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time)
{
    int offset;
    unsigned long long file = 0;
    unsigned long long msid = 0;
    if (idx == -1) {
        if (isEmptyString(path)) {
            offset = mDms.getRelativeTracksessionPos(fid);
            file = fid;
        } else {
            offset = 0;
            msid = fid;
        }
    } else {
        offset = 0;
        file = 0;
        if (mMainFSM.getDevicePlaylistPos() != -1) {
            offset = idx - mMainFSM.getDevicePlaylistPos();
            file = mDms.getRelativeTracksessionFileId(offset);
        }
    }
    mSkipFSM.set98(0);
    mSkipFSM.setOffset(offset);
    mSkipFSM.setFileId(file);
    mSkipFSM.setIndex(idx);
    mSkipFSM.setMsid(msid);
    mSkipFSM.setPath(path);
    mSkipFSM.setTime(time);
    mSkipFSM.setError(0);
    if (mConsecutiveNonplayableFiles == 0) {
        CSkipPreview preview;
        preview.m_fileId = file;
        if (offset != (int)0x80000000) {
            preview.m_index = mMainFSM.getDevicePlaylistPos() + offset;
            if (mMainFSM.getDevicePlaylistPos() == -1)
                preview.m_index = mDms.getPos() + offset;
        } else {
            preview.m_index = 0;
        }
        preview.m_state = mSkipFSM.getError();
        mPlaybackIf.setSkipPreview(preview);
    }
}

CFileIdList::CFileIdList()
{
    m_files.m_default = 0;
}

CGMmeZoneNotifyEvent::CGMmeZoneNotifyEvent(const CGMmeZoneNotifyEvent &ev)
{
    m_vptr = vtblZoneNotifyEvent;
    m_type = ev.m_type;
    memcpy(m_raw, ev.m_raw, sizeof m_raw);
}

void CGMmePlaybackImpl::triggerPause()
{
    CHBTrace trace(&tracePlayControl);
    int notified = 0;
    mSkipFSM.abort();
    if (mMainFSM.getRequestedPlayState() == 7 && mMainFSM.getDevicePlayState() != 7) {
        trace.info(msgPauseDelayed);
        mMainFSM.postEvent(1);
    } else if ((mMainFSM.getDevicePlayState() == 7 && mMainFSM.getRequestedPlayState() != 2)
        || mMainFSM.getRequestedPlayState() == 7) {
        int err;
        switch (mMainFSM.get138()) {
        case 4:
        case 5:
        case 6:
            trace.info(msgPauseNotPossible);
            err = 0;
            break;
        case 1:
            trace.info(msgPauseFromFid);
            err = doSetPlayPos(mSkipFSM.getFileId(), -1, s_noRequestPath, mSkipFSM.getTime(), 1, 1);
            break;
        case 2:
            trace.info(msgPauseFromIndex);
            err = doSetPlayPos(s_noFileId, mSkipFSM.getIndex(), s_noRequestPath, mSkipFSM.getTime(), 1, 1);
            break;
        case 3:
            trace.info(msgPauseFromPath);
            err = 0;
            if (mMainFSM.getPlayMode() != 3)
                err = doSetPlayPos(mSkipFSM.getMsid(), -1, mSkipFSM.getPath(), mSkipFSM.getTime(), 1, 1);
            break;
        default:
            trace.info(msgPauseFromDefault);
            doSetAutoPause(1);
            trace.info(msgPausePlayDefault);
            err = mmePlay(mHandle, 0);
            if (err == 6) {
                mPlaybackIf.notifyError(1, 11, 0ULL);
                notified = 1;
            }
            mMainFSM.setDeviceFileId(s_noFileId);
            mMainFSM.setDevicePlaylistPos(-1);
            doSetAutoPause(mMainFSM.getAutoPause() ^ 1);
            break;
        }
        if (err == 0) {
            mMainFSM.setRequestedPlayState(3);
            m_410 = 0;
            m_3f4 = 1;
        } else {
            m_410 = 1;
            mMainFSM.setRequestedPlayState(0);
            notifyPlayState(7);
            if (!notified)
                handleError(err);
        }
    } else {
        trace.info(msgPauseAfterPlay);
        int err = mmePlaySetSpeed(mHandle, 0);
        if (err == 0) {
            mMainFSM.setRequestedPlayState(3);
            m_410 = 0;
        } else {
            notifyPlayState(mMainFSM.getDevicePlayState());
            handleError(err);
        }
    }
}

void CGMmePlaybackImpl::triggerPlay()
{
    CHBTrace trace(&tracePlayControl);
    int notified = 0;
    if (mMainFSM.getRequestedPlayState() == 7 && (mMainFSM.getDevicePlayState() != 7 || m_3f8)) {
        trace.info(msgPlayDelayed);
        mMainFSM.postEvent(1);
    } else if (mMainFSM.getDevicePlayState() == 7 || mMainFSM.getRequestedPlayState() == 7
        || mMainFSM.get160() || m_404) {
        trace.info(msgPlayFromStop);
        int err;
        switch (mMainFSM.get138()) {
        case 4:
            trace.info(msgPlayFromSession);
            err = mmeTrksessionResumeState(mHandle);
            if (err == 6 || err == 7) {
                checkError(mmeStop(mHandle));
                trace.info(msgPlaySessionFallback);
                err = mmePlay(mHandle, 0);
                mMainFSM.setDeviceFileId(s_noFileId);
                mMainFSM.setDevicePlaylistPos(-1);
            }
            break;
        case 5:
            trace.info(msgPlayFromDevice);
            err = mmePlayResumeMsid(mHandle, mMainFSM.getResumeMsid());
            if (err != 0) {
                mTrackSessionId = 0;
                mPlaybackIf.updateTrackSession(mTrackSessionId);
            }
            m_400 = 1;
            break;
        case 6:
            trace.info(msgPlayFromBookmark);
            err = mmeResumeBookmark(mHandle, mMainFSM.getBookmarkId());
            if (err == 6) {
                checkError(mmeStop(mHandle));
                trace.info(msgPlayBookmarkFallback);
                err = mmePlay(mHandle, 0);
                mMainFSM.setDeviceFileId(s_noFileId);
                mMainFSM.setDevicePlaylistPos(-1);
            }
            break;
        case 1:
            trace.info(msgPlayFromFid);
            err = doSetPlayPos(mSkipFSM.getFileId(), -1, s_noRequestPath, mSkipFSM.getTime(), 0, 1);
            break;
        case 2:
            trace.info(msgPlayFromIndex);
            err = doSetPlayPos(s_noFileId, mSkipFSM.getIndex(), s_noRequestPath, mSkipFSM.getTime(), 0, 1);
            break;
        case 3:
            trace.info(msgPlayFromPath);
            err = doSetPlayPos(mSkipFSM.getMsid(), -1, mSkipFSM.getPath(), mSkipFSM.getTime(), 0, 1);
            break;
        default:
            trace.info(msgPlayFromDefault);
            trace.info(msgPlayDefault);
            err = mmePlay(mHandle, 0);
            if (err == 6) {
                mPlaybackIf.notifyError(1, 11, 0ULL);
                notified = 1;
            }
            mMainFSM.setDeviceFileId(s_noFileId);
            mMainFSM.setDevicePlaylistPos(-1);
            break;
        }
        if (err == 0) {
            mMainFSM.setRequestedPlayState(2);
            mConsecutiveNonplayableFiles = 0;
            mSkipFSM.setSkipCounter(0);
            m_410 = 0;
            m_3f4 = 1;
        } else {
            m_410 = 1;
            mMainFSM.setRequestedPlayState(0);
            notifyPlayState(7);
            if (!notified)
                handleError(err);
        }
        m_404 = 0;
    } else {
        trace.info(msgPlayAfterPause);
        mSkipFSM.trigger();
        int err = mmePlaySetSpeed(mHandle, 1000);
        if (err == 0) {
            mMainFSM.setRequestedPlayState(2);
            m_410 = 0;
        } else {
            notifyPlayState(mMainFSM.getDevicePlayState());
            handleError(err);
        }
    }
}

void CGMmePlaybackImpl::skipOnExecute()
{
    CHBTrace trace(&traceSkipOnExecute);
    if (mSkipFSM.getA0()) {
        int pause = 0;
        if ((mMainFSM.getRequestedPlayState() == 0 && mMainFSM.getDevicePlayState() == 3)
            || mMainFSM.getRequestedPlayState() == 3)
            pause = 1;
        int idx = mSkipFSM.getIndex();
        int time = mSkipFSM.getTime();
        mSkipFSM.setFid(mSkipFSM.getFileId());
        unsigned long long fid = mSkipFSM.getFileId();
        if (!isEmptyString(mSkipFSM.getPath()))
            fid = mSkipFSM.getMsid();
        trace.info(msgSkipOnExecute, (int)fid, idx);
        int err = doSetPlayPos(fid, idx, mSkipFSM.getPath(), time, pause, 0);
        if (err != 0) {
            mSkipFSM.postEvent(0);
            checkError(err);
        }
        if (((mMainFSM.getDeviceFileId() == mSkipFSM.getFileId() && mMainFSM.getDeviceFileId() != 0)
                || (mMainFSM.getDevicePlaylistPos() == idx && mMainFSM.getDevicePlaylistPos() != -1))
            && !mNeedToInvalidatePos) {
            mSkipFSM.postEvent(0);
            if (pause) {
                CMmeTime position;
                position.m_time = time < 0 ? mMainFSM.getTime() : time;
                position.m_duration = mMainFSM.getDuration();
                CGMmeZoneNotifyEvent ev(position);
                CGMmeZoneNotifyMsg *msg = CGMmeZoneNotifyMsg::create(ev);
                msg->m_target = &mDevCtrl->m_queue;
                msg->post();
            }
        }
    } else {
        mSkipFSM.postEvent(1);
    }
}

void CGMmePlaybackImpl::trackSessionData(const int &track, const int &length)
{
    CFileIdList files;
    if (isConnected() != 0) {
        if (length > 0 && track > 0) {
            int count = length;
            if (count > 1000)
                count = 1000;
            int delivered = 0;
            unsigned long long *fids = new unsigned long long[count];
            int err = mmeGetTrackSessionFiles(mHandle, (long long *)fids, track - 1, count, &delivered);
            if (err == 0) {
                files.reserve(delivered);
                for (int i = 0; i < delivered; i++)
                    files.append(fids[i]);
            } else {
                handleError(err);
            }
            delete[] fids;
        }
    } else {
        mPlaybackIf.notifyError(1, 1, 0ULL);
    }
    mPlaybackIf.responseTrackSessionData(files);
}

void CGMmePlaybackImpl::metadataList(const int &track, const int &length, const int &metadata)
{
    CMetadataList list;
    int result = 0;
    int request = mPlaybackIf.newRequest();
    if (isConnected() != 0) {
        CHBString columns = metaColList(metadata);
        void *data = 0;
        for (int i = track; i < track + length; i++) {
            int err;
            int pos;
            int offset = 1;
            if (mMainFSM.getPlayMode() == 0) {
                pos = i;
            } else if (mMainFSM.getPlayMode() == 2 || mMainFSM.getPlayMode() == 3) {
                pos = mMainFSM.getDevicePlaylistPos();
                offset = i;
            } else if (mMainFSM.getViewLen() <= 1) {
                pos = i;
                if (i > mMainFSM.getDevicePlaylistLen()) {
                    err = 5;
                    goto failed;
                }
            } else {
                pos = mMainFSM.getDevicePlaylistPos();
                offset = i;
            }
            err = mmeTrksessionviewMetadataGet(mHandle, pos, offset, 1, columns, data);
            if (err != 0) {
            failed:
                if (i == track)
                    result = 3;
                else
                    result = 1;
                checkError(err);
                break;
            }
            CMetadataEntry entry;
            entry.m_track = i;
            fillMetaList(&entry.m_values, data, metadata);
            list.append(entry);
            freeMetadata(data);
        }
    } else {
        result = 2;
    }
    mPlaybackIf.resumeRequest(request);
    mPlaybackIf.responseMetadataList(list, result);
}

void CGMmePlaybackImpl::metadata(const unsigned long long &msid, const CHBString &path, const int &metadata)
{
    CMetadataList list;
    int result = 0;
    int request = mPlaybackIf.newRequest();
    if (isConnected() != 0) {
        CHBString columns = metaColList(metadata);
        void *data = 0;
        int err = mmeMsMetadataGet(mHandle, msid, path, columns, data);
        if (err == 0) {
            CMetadataEntry entry;
            entry.m_track = 0;
            fillMetaList(&entry.m_values, data, metadata);
            list.append(entry);
            freeMetadata(data);
        } else {
            result = 3;
            checkError(err);
        }
    } else {
        result = 2;
    }
    mPlaybackIf.resumeRequest(request);
    mPlaybackIf.responseMetadataList(list, result);
}
