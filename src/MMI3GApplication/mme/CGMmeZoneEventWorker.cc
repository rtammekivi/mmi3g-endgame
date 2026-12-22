/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CGMmeZoneNotifyEventC1EiRKy=0x083ffba0 _ZN20CGMmeZoneNotifyEventD1Ev=0x083ffdf0 strncpy=0x0804b1ac memcpy=0x08049910 _ZN20CGMmeZoneNotifyEventC1ERK13CMmePlayState=0x083ffbe0 _ZN20CGMmeZoneNotifyEventC1ERK15CMmePlayWarning=0x083ffda4 _ZN20CGMmeZoneNotifyEventC1ERK13CMmePlayError=0x083ffd80 _ZN20CGMmeZoneNotifyEventC1ERK8CMmeUOps=0x083ffce8 _ZN20CGMmeZoneNotifyEventC1ERK11CMmeDvd1007=0x083ffd0c _ZN20CGMmeZoneNotifyEventC1ERK11CMmeDvd1008=0x083ffd34 _ZN20CGMmeZoneNotifyEventC1ERK14CMmeFileChange=0x083ffc04 _ZN20CGMmeZoneNotifyEventC1ERK8CMmeTime=0x083ffc28 _ZN20CGMmeZoneNotifyEventC1ERK12CMmeTimeInfo=0x083ffc4c _ZN20CGMmeZoneNotifyEventC1ERK15CMmeVideoStatus=0x083ffc9c _ZN20CGMmeZoneNotifyEventC1ERK20CMmeOutputAttrChange=0x083ffcc4 _ZN20CGMmeZoneNotifyEventC1ERK11CMmeDvd1009=0x083ffd5c _ZN20CGMmeZoneNotifyEventC1ERK15CMmeAudioStatus=0x083ffc74 __movstrSI12_i4=0x0804d180 _ZN20CGMmeZoneEventWorkerC1EP12CGMmeDevCtrlRK9CHBStringS4_=0x083ffec0 _ZN16CGMmeEventThreadC2ERK9CHBStringS2_ii=0x08f95000 _ZTV20CGMmeZoneEventWorker=0x0950565c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceWorker __asm__("d_09cdb3d8");
extern const char msgWorkerEvent[] __asm__("s_095056a4");
extern const long long noRegion __asm__("d_0950569c");

const char *eventTypeName(int type) __asm__("FUN_08f9c55c");
extern "C" char *strncpy(char *dst, const char *src, unsigned n);
extern "C" void *memset(void *dst, int c, unsigned n);

struct CMmePlayState {
    int m_0;
    int m_4;
};

struct CMmePlayWarning {
    int m_0;
    int m_4;
};

struct CMmePlayError {
    int m_code;
    unsigned long long m_value;
};

struct CMmeOutputAttr {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};

struct CMmeOutputAttrChange {
    unsigned long long m_id;
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};

struct CMmeVideoInfo {
    short m_0;
    short m_2;
    int m_4;
    int m_8;
    int m_12;
    int m_pad16[3];
    int m_28;
    int m_32;
    char m_name[32];
};

struct CMmeVideoStatus {
    int m_valid;
    char m_name[32];
    int m_36;
    int m_40;
    short m_44;
    short m_46;
    int m_48;
    int m_52;
    int m_56;
};

struct CMmeTime {
    int m_position;
    int m_duration;
};

struct CMmePlayInfo {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    unsigned m_16;
    int m_20;
    int m_24;
    int m_pad28[7];
    unsigned m_56;
    int m_pad60[5];
};

struct CMmeUOps {
    int m_mask;
    int m_domain;
};

struct CMmeDvd1007 {
    int m_0;
    int m_4;
    struct {
        char m_lang[2];
        char m_ext;
        char m_coding;
        char m_channels;
    } m_streams[8];
};

struct CMmeDvd1008 {
    int m_0;
    int m_4;
    struct {
        char m_lang[2];
        char m_ext;
    } m_subtitles[32];
};

struct CMmeDvd1009 {
    int m_angle;
    int m_count;
};

struct CMmeDvdAudioInfo {
    int m_0;
    signed char m_count;
    signed char m_current;
    struct {
        char m_lang[2];
        char m_ext;
        char m_coding;
        char m_channels;
        char m_5;
    } m_streams[8];
};

struct CMmeDvdSubtitleInfo {
    int m_0;
    unsigned char m_count;
    signed char m_current;
    struct {
        char m_lang[2];
        char m_ext;
    } m_subtitles[32];
};

struct CMmeAudioInfo {
    char m_name[32];
    int m_32;
    int m_36;
    int m_pad40[2];
    unsigned char m_48;
    unsigned char m_49;
    unsigned char m_50;
    int m_pad52[3];
};

struct CMmeAudioStatus {
    char m_name[32];
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
};

struct CMmeTimeInfo {
    int m_0;
    int m_4;
    int m_position;
    int m_offset;
    int m_16;
    int m_20;
};

struct CMmeFileChange {
    unsigned long long m_fid;
    unsigned long long m_id;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_flags;
    unsigned long long m_36;
};

struct CMmePlayStatus {
    int m_pad0[4];
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_pad32[6];
};

struct CMmeTrackInfo {
    int m_pad0[2];
    unsigned long long m_fid;
    int m_pad16[8];
    unsigned long long m_48;
    int m_flags;
    int m_60;
};

struct CGMmeZoneMsg {
    int m_type;
    int m_4;
    union {
        struct {
            unsigned long long m_data;
            unsigned long long m_value;
        };
        struct {
            int m_low;
            int m_high;
        };
        CMmePlayInfo m_status;
    };
    unsigned m_changed;
};

struct CGMmeApi {
    int trksessionviewGetInfo(unsigned long long id, CMmePlayStatus *status) __asm__("FUN_08f9a998");
    int playGetInfo(CMmeTrackInfo *info) __asm__("FUN_08f9abcc");
    int dvdGetDiscRegion(unsigned long long fid, unsigned *region) __asm__("FUN_08f98544");
    int dvdGetStatus(CMmePlayInfo *info) __asm__("FUN_08f9863c");
    int getTitleChapter(unsigned long long *a, unsigned long long *b, unsigned long long *c, unsigned long long *d) __asm__("FUN_08f98148");
    int videoGetInfo(CMmeVideoInfo *info) __asm__("FUN_08f99070");
    int playGetOutputAttr(unsigned long long id, CMmeOutputAttr *attr) __asm__("FUN_08f9651c");
    int videoGetAngleInfo(unsigned long long title, int *chapter, int *count) __asm__("FUN_08f98c58");
    int videoGetSubtitleInfo(unsigned long long title, CMmeDvdSubtitleInfo *info) __asm__("FUN_08f98830");
    int videoGetAudioInfo(unsigned long long title, CMmeDvdAudioInfo *info) __asm__("FUN_08f98a44");
    int audioGetStatus(CMmeAudioInfo *info) __asm__("FUN_08f9a8b0");
    int registerForEvents(int eventClass, int enable) __asm__("FUN_08f9c26c");
    int setNotificationInterval(int ms) __asm__("FUN_08f9bfc0");
    int trksessionGetInfo(unsigned long long *tsid, unsigned long long *b, unsigned long long *c) __asm__("FUN_08f9aab8");
};

class CGMmeZoneNotifyEvent {
public:
    CGMmeZoneNotifyEvent(int type, const unsigned long long &data);
    CGMmeZoneNotifyEvent(const CMmePlayState &state);
    CGMmeZoneNotifyEvent(const CMmePlayWarning &warning);
    CGMmeZoneNotifyEvent(const CMmePlayError &error);
    CGMmeZoneNotifyEvent(const CMmeOutputAttrChange &change);
    CGMmeZoneNotifyEvent(const CMmeVideoStatus &status);
    CGMmeZoneNotifyEvent(const CMmeFileChange &change);
    CGMmeZoneNotifyEvent(const CMmeUOps &uops);
    CGMmeZoneNotifyEvent(const CMmeDvd1007 &data);
    CGMmeZoneNotifyEvent(const CMmeDvd1008 &data);
    CGMmeZoneNotifyEvent(const CMmeDvd1009 &data);
    CGMmeZoneNotifyEvent(const CMmeAudioStatus &status);
    CGMmeZoneNotifyEvent(const CMmeTime &time);
    CGMmeZoneNotifyEvent(const CMmeTimeInfo &info);
    ~CGMmeZoneNotifyEvent();

private:
    const void *m_vptr;
    int m_type;
    union {
        unsigned long long m_data;
        CMmePlayError m_error;
        char m_pad[104];
    };
};

extern const char vtblZoneNotifyEvent[] __asm__("d_0950563c");

CGMmeZoneNotifyEvent::CGMmeZoneNotifyEvent(const CMmePlayError &error)
{
    m_vptr = vtblZoneNotifyEvent;
    m_type = 22;
    m_error = error;
}

struct CGMmeZoneCfg {
    char m_pad0[12];
    int m_notificationInterval;
    char m_pad10[52 - 16];
    int m_52;
    int getNotificationInterval() const { return m_notificationInterval; }
    int get52() const { return m_52; }
};

struct CGMmeDevCtrl {
    char m_pad0[0x48];
    CGMmeZoneCfg *m_cfg;
    const CGMmeZoneCfg &getConfig() const { return *m_cfg; }
};

class CGMmeEventThread {
public:
    CGMmeEventThread(const CHBString &path, const CHBString &name, int option, int flags);
    virtual ~CGMmeEventThread();

protected:
    char m_pad4[44 - 4];
    CGMmeApi m_api;
    char m_pad2c[0x78 - 44 - sizeof(CGMmeApi)];
    CHBString m_name;
    char m_pad7c[0x88 - 0x7c];
};

class CGMmeZoneEventWorker : public CGMmeEventThread {
public:
    virtual ~CGMmeZoneEventWorker();
    CGMmeZoneEventWorker(CGMmeDevCtrl *owner, const CHBString &path, const CHBString &name);
    void start() __asm__("FUN_08400bec");
    void processMsg(const CGMmeZoneMsg &msg) __asm__("FUN_08400c8c");

private:
    void on4(const CGMmeZoneMsg &msg) __asm__("FUN_08400b14");
    void on2(const CGMmeZoneMsg &msg) __asm__("FUN_08400944");
    void on1(const CGMmeZoneMsg &msg) __asm__("FUN_084007b8");
    void on37(const CGMmeZoneMsg &msg) __asm__("FUN_0840072c");
    void on36() __asm__("FUN_0840026c");
    void on35(const CGMmeZoneMsg &msg) __asm__("FUN_08400510");
    void on8(const CGMmeZoneMsg &msg) __asm__("FUN_08400480");
    void on22(const CGMmeZoneMsg &msg) __asm__("FUN_08400430");
    void on50(const CGMmeZoneMsg &msg) __asm__("FUN_084003e8");
    void post(const CGMmeZoneNotifyEvent &ev) __asm__("FUN_083fffd8");
    void checkResult(int result) __asm__("FUN_08f9560c");
    void postAudioStatus() __asm__("FUN_08400338");
    void postDvd1007(const unsigned long long &title) __asm__("FUN_08400184");
    void postDvd1008(const unsigned long long &title) __asm__("FUN_084000a4");
    void postDvd1009(const unsigned long long &title) __asm__("FUN_08400008");

    CGMmeDevCtrl *m_owner;
    int m_8c;
    CMmePlayInfo m_playInfo;
    int m_e0;
    int m_e4;
    int m_e8;
};

void CGMmeZoneEventWorker::start()
{
    post(CGMmeZoneNotifyEvent(1000, 1ULL));
    memset(&m_playInfo, 0, sizeof m_playInfo);
    checkResult(m_api.registerForEvents(25, 1));
    checkResult(m_api.setNotificationInterval(m_owner->getConfig().getNotificationInterval()));
}

void CGMmeZoneEventWorker::processMsg(const CGMmeZoneMsg &msg)
{
    CHBTrace trace(&traceWorker);
    int type = msg.m_type;
    trace.info(msgWorkerEvent, m_name.c_str(), eventTypeName(type), type, msg.m_data);
    switch (type) {
    case 4:
        on4(msg);
        break;
    case 2:
        on2(msg);
        break;
    case 1:
        on1(msg);
        break;
    case 37:
        on37(msg);
        break;
    case 9:
    case 10:
    case 11:
    case 20: {
        CGMmeZoneNotifyEvent ev(type, msg.m_data);
        post(ev);
        break;
    }
    case 5:
    case 12:
    case 16:
    case 21:
    case 41:
    case 45: {
        CGMmeZoneNotifyEvent ev(type, msg.m_data);
        post(ev);
        break;
    }
    case 36:
        on36();
        break;
    case 35:
        on35(msg);
        break;
    case 8:
        on8(msg);
        break;
    case 22:
        on22(msg);
        break;
    case 50:
        on50(msg);
        break;
    case 42:
    case 43:
    case 44: {
        CGMmeZoneNotifyEvent ev(type, msg.m_data);
        post(ev);
        break;
    }
    }
}

void CGMmeZoneEventWorker::postDvd1009(const unsigned long long &title)
{
    int angle = 0;
    int count = 0;
    int result = m_api.videoGetAngleInfo(title, &angle, &count);
    if (result == 0) {
        CMmeDvd1009 data;
        data.m_count = count;
        if (angle >= 0 && angle < count)
            data.m_angle = angle;
        else
            data.m_angle = -1;
        post(CGMmeZoneNotifyEvent(data));
    } else {
        checkResult(result);
    }
}

void CGMmeZoneEventWorker::postDvd1008(const unsigned long long &title)
{
    CMmeDvdSubtitleInfo info;
    int result = m_api.videoGetSubtitleInfo(title, &info);
    if (result == 0) {
        CMmeDvd1008 data;
        data.m_4 = info.m_count;
        if (data.m_4 > 32)
            data.m_4 = 32;
        if (info.m_current >= 0 && info.m_current < data.m_4)
            data.m_0 = info.m_current;
        else if (info.m_current == -1)
            data.m_0 = -1;
        else
            data.m_0 = -2;
        for (int i = 0; i < data.m_4; i++) {
            data.m_subtitles[i].m_lang[0] = info.m_subtitles[i].m_lang[0];
            data.m_subtitles[i].m_lang[1] = info.m_subtitles[i].m_lang[1];
            data.m_subtitles[i].m_ext = info.m_subtitles[i].m_ext;
        }
        post(CGMmeZoneNotifyEvent(data));
    } else {
        checkResult(result);
    }
}

void CGMmeZoneEventWorker::postDvd1007(const unsigned long long &title)
{
    CMmeDvdAudioInfo info;
    int result = m_api.videoGetAudioInfo(title, &info);
    if (result == 0) {
        CMmeDvd1007 data;
        data.m_4 = info.m_count;
        if (data.m_4 > 8)
            data.m_4 = 8;
        if (info.m_current >= 0 && info.m_current < data.m_4)
            data.m_0 = info.m_current;
        else if (info.m_current == -1)
            data.m_0 = -1;
        else
            data.m_0 = -2;
        for (int i = 0; i < data.m_4; i++) {
            data.m_streams[i].m_lang[0] = info.m_streams[i].m_lang[0];
            data.m_streams[i].m_lang[1] = info.m_streams[i].m_lang[1];
            data.m_streams[i].m_ext = info.m_streams[i].m_ext;
            data.m_streams[i].m_coding = info.m_streams[i].m_coding;
            data.m_streams[i].m_channels = info.m_streams[i].m_channels;
        }
        post(CGMmeZoneNotifyEvent(data));
    } else {
        checkResult(result);
    }
}

void CGMmeZoneEventWorker::postAudioStatus()
{
    CMmeAudioStatus status;
    CMmeAudioInfo info;
    info.m_name[0] = 0;
    int result = m_api.audioGetStatus(&info);
    if (result == 0) {
        status.m_32 = info.m_36;
        status.m_36 = info.m_32;
        status.m_40 = info.m_49;
        status.m_44 = info.m_48;
        status.m_48 = info.m_50;
        strncpy(status.m_name, info.m_name, 32);
    } else {
        status.m_32 = 0;
        status.m_36 = 0;
        status.m_40 = 0;
        status.m_44 = 0;
        status.m_48 = 0;
        status.m_name[0] = 0;
        checkResult(result);
    }
    post(CGMmeZoneNotifyEvent(status));
}

void CGMmeZoneEventWorker::on50(const CGMmeZoneMsg &msg)
{
    CMmePlayWarning warning;
    warning.m_0 = msg.m_low;
    warning.m_4 = msg.m_high;
    CGMmeZoneNotifyEvent ev(warning);
    post(ev);
}

void CGMmeZoneEventWorker::on22(const CGMmeZoneMsg &msg)
{
    CMmePlayError error;
    error.m_code = msg.m_low;
    error.m_value = msg.m_value;
    CGMmeZoneNotifyEvent ev(error);
    post(ev);
}

void CGMmeZoneEventWorker::on8(const CGMmeZoneMsg &msg)
{
    CMmeOutputAttrChange change;
    CMmeOutputAttr attr;
    change.m_id = msg.m_data;
    int result = m_api.playGetOutputAttr(msg.m_data, &attr);
    if (result == 0) {
        change.m_0 = attr.m_0;
        change.m_4 = attr.m_4;
        change.m_8 = attr.m_8;
        change.m_12 = attr.m_12;
        change.m_16 = attr.m_16;
    } else {
        change.m_0 = 0;
        change.m_4 = 0;
        change.m_8 = 0;
        change.m_12 = 0;
        change.m_16 = 0;
        checkResult(result);
    }
    CGMmeZoneNotifyEvent ev(change);
    post(ev);
}

void CGMmeZoneEventWorker::on37(const CGMmeZoneMsg &msg)
{
    unsigned long long tsid = 0;
    unsigned long long b = 0;
    unsigned long long c = 0;
    int result = m_api.trksessionGetInfo(&tsid, &b, &c);
    if (result != 0) {
        tsid = 0;
        checkResult(result);
    }
    CGMmeZoneNotifyEvent ev(37, tsid);
    post(ev);
}

void CGMmeZoneEventWorker::on36()
{
    CMmeVideoStatus status;
    CMmeVideoInfo info;
    info.m_name[0] = 0;
    int result = m_api.videoGetInfo(&info);
    if (result == 0) {
        status.m_valid = 1;
        status.m_36 = info.m_4;
        status.m_40 = info.m_8;
        status.m_44 = info.m_0;
        status.m_46 = info.m_2;
        status.m_48 = info.m_12;
        status.m_52 = info.m_28;
        status.m_56 = info.m_32;
        strncpy(status.m_name, info.m_name, 32);
    } else {
        status.m_valid = 1;
        status.m_36 = 0;
        status.m_40 = 0;
        status.m_44 = 0;
        status.m_46 = 0;
        status.m_48 = 0;
        status.m_52 = 0;
        status.m_56 = 0;
        status.m_name[0] = 0;
        checkResult(result);
    }
    CGMmeZoneNotifyEvent ev(status);
    post(ev);
}

void CGMmeZoneEventWorker::on1(const CGMmeZoneMsg &msg)
{
    {
        CMmeTime time;
        time.m_position = msg.m_low;
        time.m_duration = (int)msg.m_value;
        post(CGMmeZoneNotifyEvent(time));
    }
    if (m_e0 != 0) {
        CMmePlayInfo info;
        int result = m_api.dvdGetStatus(&info);
        if (result == 0) {
            unsigned long long a = 0;
            unsigned long long b = 0;
            unsigned long long c = 0;
            unsigned long long d = 0;
            result = m_api.getTitleChapter(&a, &b, &c, &d);
            if (result == 0) {
                m_e4 = (int)b;
                m_e8 = (int)d;
            } else {
                m_e4 = 0;
                m_e8 = 0;
                checkResult(result);
            }
            CMmeTimeInfo ti;
            ti.m_0 = info.m_16;
            ti.m_4 = info.m_20;
            ti.m_position = msg.m_low;
            ti.m_offset = msg.m_low - info.m_24;
            ti.m_16 = m_e4;
            ti.m_20 = m_e8;
            post(CGMmeZoneNotifyEvent(ti));
            m_playInfo = info;
        } else {
            if (m_playInfo.m_16 != -1) {
                m_e4 = 0;
                m_e8 = 0;
                CMmeTimeInfo ti;
                ti.m_0 = -1;
                ti.m_4 = -1;
                ti.m_position = -1;
                ti.m_offset = -1;
                ti.m_16 = 0;
                ti.m_20 = 0;
                post(CGMmeZoneNotifyEvent(ti));
            }
            m_playInfo.m_16 = -1;
            checkResult(result);
        }
    }
}

void CGMmeZoneEventWorker::on2(const CGMmeZoneMsg &msg)
{
    CMmeFileChange change;
    CMmePlayStatus status;
    CMmeTrackInfo track;
    if (msg.m_value != 0)
        change.m_fid = msg.m_value;
    else
        change.m_fid = msg.m_data;
    change.m_id = msg.m_data;
    int result = m_api.trksessionviewGetInfo(0, &status);
    if (result == 0) {
        change.m_16 = status.m_16;
        change.m_20 = status.m_20;
        change.m_24 = status.m_24;
        change.m_28 = status.m_28;
    } else {
        change.m_16 = 0;
        change.m_20 = 0;
        change.m_24 = 0;
        change.m_28 = 0;
        checkResult(result);
    }
    result = m_api.playGetInfo(&track);
    if (result == 0) {
        change.m_flags = track.m_flags;
        change.m_36 = track.m_48;
    } else {
        change.m_flags = 0;
        change.m_36 = 0;
        checkResult(result);
    }
    post(CGMmeZoneNotifyEvent(change));
    postAudioStatus();
    if (result == 0 && ((track.m_flags >> 2) & 1)) {
    } else {
        CMmeVideoStatus video;
        video.m_valid = 0;
        video.m_name[0] = 0;
        post(CGMmeZoneNotifyEvent(video));
    }
    m_e0 = track.m_flags & 1;
    if (m_e0 != 0) {
        unsigned region = 0;
        result = m_api.dvdGetDiscRegion(track.m_fid, &region);
        if (result == 0) {
            post(CGMmeZoneNotifyEvent(1010, region));
        } else {
            post(CGMmeZoneNotifyEvent(1010, noRegion));
            checkResult(result);
        }
    }
}

void CGMmeZoneEventWorker::on35(const CGMmeZoneMsg &msg)
{
    const CMmePlayInfo &status = msg.m_status;
    const unsigned &changed = msg.m_changed;
    if ((changed & 1) || ((changed >> 6) & 1)) {
        CMmeUOps uops;
        uops.m_mask = status.m_0;
        uops.m_domain = status.m_12;
        post(CGMmeZoneNotifyEvent(uops));
    }
    unsigned long long title = status.m_16;
    if ((changed >> 4) & 1) {
        if (status.m_4 == -1) {
            CMmeDvd1007 data;
            data.m_0 = -2;
            data.m_4 = 0;
            post(CGMmeZoneNotifyEvent(data));
        } else {
            postDvd1007(title);
        }
    }
    if ((changed >> 5) & 1) {
        if (status.m_8 == -1) {
            CMmeDvd1008 data;
            data.m_0 = -2;
            data.m_4 = 0;
            post(CGMmeZoneNotifyEvent(data));
        } else {
            postDvd1008(title);
        }
    }
    if ((changed >> 3) & 1)
        postDvd1009(title);
    if ((changed >> 7) & 1)
        post(CGMmeZoneNotifyEvent(1011, 0));
    if ((changed >> 8) & 1)
        post(CGMmeZoneNotifyEvent(1012, msg.m_status.m_56));
    m_playInfo = status;
    if (m_e0 == 0) {
        CMmeTrackInfo track;
        int result = m_api.playGetInfo(&track);
        if (result == 0) {
            m_e0 = track.m_flags & 1;
            post(CGMmeZoneNotifyEvent(1003, (unsigned)track.m_flags));
        } else {
            checkResult(result);
        }
    }
}

void CGMmeZoneEventWorker::on4(const CGMmeZoneMsg &msg)
{
    CMmePlayState state;
    state.m_0 = msg.m_low;
    state.m_4 = msg.m_high;
    CGMmeZoneNotifyEvent ev(state);
    post(ev);
}

extern const char s_evnt[] __asm__("s_09505694");

CGMmeZoneEventWorker::CGMmeZoneEventWorker(CGMmeDevCtrl *owner, const CHBString &path, const CHBString &name)
    : CGMmeEventThread(path, name + CHBString(s_evnt), owner->getConfig().get52(), 0), m_owner(owner)
{
    memset(&m_playInfo, 0, sizeof m_playInfo);
    m_e0 = 0;
    m_e4 = 0;
    m_e8 = 0;
}
