#ifndef CGMMEPLAYBACKMAINFSM_H
#define CGMMEPLAYBACKMAINFSM_H

struct CFileId {
    unsigned m_lo;
    unsigned m_hi;
};

struct CFileChangeEventData {
    unsigned long long m_fid;
    unsigned long long m_playedFid;
    int m_status[4];
    int m_stopAdvancedSkip;
    unsigned long long m_24;
};

struct CGMmePlaybackEvent {
    int m_0[5];
    int m_id;
};

class CHBTimer;

struct CHBTimerEvent {
    int m_0[5];
    const CHBTimer *m_timer;
};

class CHBTimer {
public:
    void stop() __asm__("FUN_08094a38");
    void start(int interval, int count) __asm__("FUN_08094afc");
    int operator==(const CHBTimer &other) const __asm__("FUN_080949b0");

private:
    int m_0[4];
};

class CGMmePlaybackMainFSMActions {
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
    virtual void vf10(const int &mode, const int &speed);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time);
    virtual void vf16(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time);
    virtual void vf17(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time);
    virtual void vf18(const int &direction, const int &speed);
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
    virtual void onDevTimePos();
    virtual void onDevFileEnd();
    virtual void vf32();
    virtual void onDevListEnd(const int &errorCode);
    virtual void onTimerStopPendingCheck();
    virtual void vf35();
    virtual void vf36(const int &on);
};

class CGMmePlaybackMainFSMMsg {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void post();

    CGMmePlaybackMainFSMMsg(const int &event);
    void *operator new(unsigned size) throw();
    static CGMmePlaybackMainFSMMsg *create(const int &event) __asm__("FUN_08404440");

    void *m_target;
    char m_pad8[24 - 8];
};

class CGMmePlaybackMainFSM {
public:
    enum State {
        GMmePlaybackMain_0 = 0,
        Root_0 = 1,
        NotConnected_0 = 2,
        NotConnectedDefault_22 = 3,
        NormalOperation_1 = 4,
        Stop_0 = 5,
        StopEnter_65 = 6,
        StopRequested_69 = 7,
        StopConfirmed_71 = 8,
        Pause_1 = 9,
        PauseEnter_1 = 10,
        PauseRequested_35 = 11,
        PauseConfirmed_51 = 12,
        PauseRequestDelayed_153 = 13,
        PauseRequestObsolete_164 = 14,
        PauseUnexpectedStop_223 = 15,
        Play_2 = 16,
        PlayRequested_50 = 17,
        PlayConfirmed_51 = 18,
        PlayEnter_53 = 19,
        PlayOnHold_105 = 20,
        PlayExpectStop_132 = 21,
        PlayUnexpectedStop_139 = 22,
        PlayRequestObsolete_142 = 23,
        PlayRequestDelayed_145 = 24,
        FastSlow_3 = 25,
        FastSlowRequested_37 = 26,
        FastSlowConfirmed_38 = 27,
        FastSlowEnter_39 = 28,
        FastSlowOnHold_117 = 29,
        FastSlowExpectStop_136 = 30,
        FastSlowUnexpectedStop_157 = 31,
        FastSlowUnexpectedPlay_238 = 32,
        Error_15 = 33,
        Undefined = 34
    };

    void onTimerStopPendingCheck() __asm__("FUN_084036c4");
    void onTimerCC() __asm__("FUN_0840354c");
    void onTimerE0() __asm__("FUN_08406dac");
    void processEvent(const CHBTimerEvent &event) __asm__("FUN_08406ef4");
    void processEvent(const CGMmePlaybackEvent &event) __asm__("FUN_08405570");
    void onEventCheckDevicePlayState() __asm__("FUN_0840509c");
    void onEvent1() __asm__("FUN_0840498c");
    void onEvent2() __asm__("FUN_08404860");
    void setPlayPos(const unsigned long long &fid, const int &idx, const CHBString &path, const int &time) __asm__("FUN_08403df0");
    void devFileEnd() __asm__("FUN_0840380c");
    void devTimePos() __asm__("FUN_08403a10");
    void continuePlay() __asm__("FUN_08403c4c");
    void devPlayAutoPaused() __asm__("FUN_08404aec");
    void devListEnd(const int &errorCode) __asm__("FUN_084055dc");
    void devPlayState(const int &playState) __asm__("FUN_08405c90");
    void devFilePos(const unsigned long long &fileId) __asm__("FUN_08405954");

    void slow(const int &direction, const int &speed) __asm__("FUN_08406438");
    void fast(const int &direction, const int &speed) __asm__("FUN_08406758");

    void setNewFileId(const CFileId &fid) { m_128.m_lo = fid.m_lo; m_128.m_hi = fid.m_hi; }
    void setStatus(const int *info) { m_status[0] = info[0]; m_status[1] = info[1]; m_status[2] = info[2]; m_status[3] = info[3]; }
    void setFileChange(const CFileChangeEventData &data)
    {
        m_deviceFileId = data.m_fid;
        m_playedFileId = data.m_playedFid;
        setStatus(data.m_status[0], data.m_status[1], data.m_status[2], data.m_status[3]);
    }
    void setStatus(const int &a, const int &b, const int &c, const int &d)
    {
        m_status[0] = a;
        m_status[1] = b;
        m_status[2] = c;
        m_status[3] = d;
    }
    void setDevicePlayState(const int &state)
    {
        m_devicePlayState = state;
        int fast = state == 5 || state == 9;
        if (fast)
            m_108 = 1;
        else
            m_108 = 0;
    }
    void setPlayMode(int mode) { m_playMode = mode; }
    void setF8(int v) { m_f8 = v; }
    const int &getF8() const { return m_f8; }
    const int &getFc() const { return m_fc; }
    void resetDevicePlayState() { m_devicePlayState = 7; m_108 = 0; }
    void setFc(int v) { m_fc = v; }
    void set138(const int &v) { m_138 = v; }
    void setBookmarkId(const unsigned long long &id) { m_resume.m_id = id; }
    void setResumeMsid(const unsigned long long &msid) { m_resume.m_msid = msid; }
    const unsigned long long &getResumeMsid() const { return m_resume.m_msid; }
    const unsigned long long &getBookmarkId() const { return m_resume.m_id; }
    void prepareResume() __asm__("FUN_08406fa0");
    void set134(const int &v) { m_134 = v; }
    void set160(const int &v) { m_160 = v; }
    const int &get160() const { return m_160; }
    const int &get164() const { return m_164; }
    const int &getDevicePlaylistPos() const { return m_status[0]; }
    const int &getViewPos() const { return m_status[2]; }
    const int &getViewLen() const { return m_status[3]; }
    const int &getTime() const { return *(const int *)&m_128.m_lo; }
    const int &getDuration() const { return *(const int *)&m_128.m_hi; }
    const int &getDeviceSpeed() const { return m_10c; }
    void setDevicePlaylistPos(const int &pos) { m_status[0] = pos; }
    void setAutoPause(const int &v) { m_autoPause = v; }
    void setLastStopReceivedWasUnexpected(const int &v) { m_lastStopReceivedWasUnexpected = v; }
    void setDeviceFileId(const unsigned long long &fid) { m_deviceFileId = fid; }
    void setPlayedFileId(const unsigned long long &fid) { m_playedFileId = fid; }
    void setDeviceSpeed(int speed) { m_10c = speed; }
    const int &getFast() const { return m_108; }
    const int &getDevicePlayState() const { return m_devicePlayState; }
    const int &getDevicePlaylistLen() const { return m_status[1]; }
    const int &getPlayMode() const { return m_playMode; }
    static int isFastSlowState(const int &state) { return state == 4 || state == 5 || state == 8 || state == 9; }
    void setRequestedPlayState(const int &state) { m_requestedPlayState = state; }
    const int &getRequestedPlayState() const { return m_requestedPlayState; }
    const int &getLastStopReceivedWasUnexpected() const { return m_lastStopReceivedWasUnexpected; }
    const int &getAutoPause() const { return m_autoPause; }
    const int &get134() const { return m_134; }
    const int &get138() const { return m_138; }
    void setNextFileId(const unsigned long long &fid) { m_nextFileId = fid; }
    const unsigned long long &getNextFileId() const { return m_nextFileId; }
    const unsigned long long &getDeviceFileId() const { return m_deviceFileId; }
    const unsigned long long &getPlayedFileId() const { return m_playedFileId; }

    void postEvent(int event) __asm__("FUN_08404478");

private:
    bool isInState(int state) __asm__("FUN_084030b8");
    void exitState(int state) __asm__("FUN_084030f4");
    void enterState(int state) __asm__("FUN_084044b0");
    void transition(int parent, int from, int to) __asm__("FUN_084047cc");

    char m_pad0[0x10];
    char m_queue[0x10];
    CGMmePlaybackMainFSMActions *m_actions;
    int m_activeSubstate[35];
    int m_state;
    int m_inAction;
    CHBTimer m_timerB8;
    int m_intervalB8;
    CHBTimer m_timerCC;
    int m_intervalCC;
    CHBTimer m_timer;
    int m_interval;

public:
    int m_playMode;
    int m_f8;
    int m_fc;
    int m_requestedPlayState;
    int m_devicePlayState;
    int m_108;
    int m_10c;
    unsigned long long m_deviceFileId;
    int m_status[4];
    CFileId m_128;
    int m_autoPause;
    int m_134;
    int m_138;
    struct {
        unsigned long long m_msid;
        unsigned long long m_id;
    } m_resume;
    unsigned long long m_nextFileId;
    unsigned long long m_playedFileId;
    int m_lastStopReceivedWasUnexpected;
    int m_160;
    int m_164;
};

#endif
