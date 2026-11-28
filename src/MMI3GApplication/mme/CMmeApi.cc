/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __get_errno_ptr=0x0804acc0 __udivdi3_i4=0x0804c428 ChannelCreate=0x0804ba18 ConnectAttach=0x0804b4a0 _ZN10CMmeWorkerC2ERK9CHBStringS2_ii=0x08f95000 _ZN14CMmeWorkerBaseC2Ev=0x08c781e8 _ZN7CMmeApiC1ERK9CHBStringS2_ijj=0x08f95a20 _ZN9CHBStringC1ERKS_=0x08078b38 _ZTV10CMmeWorker=0x09942db4 _ZTV7CMmeApi=0x09943170 _ZN13CMmeApiEventsC1Ev=0x08f9cd0c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceMmeApi __asm__("d_09d7769c");
extern const CHBTraceInfo traceMmeApiTrksession __asm__("d_09d77690");
extern const char msgNotConnected[] __asm__("s_0994377c");
extern const char nameGetRepeat[] __asm__("s_09945ee4");
extern const char msgGetRepeatOk[] __asm__("s_09945ef4");
extern const char msgGetRepeatFailed[] __asm__("s_09945f28");
extern const char nameSetRandom[] __asm__("s_09946040");
extern const char msgSetRandomOk[] __asm__("s_09946050");
extern const char msgSetRandomFailed[] __asm__("s_09946078");
extern const char nameSetRepeat[] __asm__("s_09945f5c");
extern const char msgSetRepeatOk[] __asm__("s_09945f6c");
extern const char msgSetRepeatFailed[] __asm__("s_09945f94");
extern const char nameSetScanMode[] __asm__("s_09945e70");
extern const char msgSetScanModeOk[] __asm__("s_09945e80");
extern const char msgSetScanModeFailed[] __asm__("s_09945eac");
extern const char nameGetRandom[] __asm__("s_09945fc8");
extern const char msgGetRandomOk[] __asm__("s_09945fd8");
extern const char msgGetRandomFailed[] __asm__("s_0994600c");
extern const char nameTrksessionviewGetInfo[] __asm__("s_0994612c");
extern const char msgTrksessionviewGetInfoOk[] __asm__("s_09946148");
extern const char msgTrksessionviewGetInfoFailed[] __asm__("s_099461b0");
extern const CHBTraceInfo traceSetApiTimeout __asm__("d_09d775f4");
extern const CHBTraceInfo traceMapError __asm__("d_09d77600");
extern const CHBTraceInfo traceMmeApiTrksessionRead __asm__("d_09d77684");
extern const char msgSetApiTimeoutOk[] __asm__("s_099433dc");
extern const char msgSetApiTimeoutFailed[] __asm__("s_0994340c");
extern const char msgTimeoutRemaining[] __asm__("s_099435ec");
extern const char msgNoResponse[] __asm__("s_09943630");
extern const char msgNoResponseLog[] __asm__("s_099436a4");
extern const char msgSilentIgnore[] __asm__("s_099436f4");
extern const char msgApiResult[] __asm__("s_09943760");
extern const char nameTrksessionviewRead[] __asm__("s_099467c4");
extern const char msgTrksessionviewReadOk[] __asm__("s_099467dc");
extern const char msgTrksessionviewReadFailed[] __asm__("s_09946814");
extern const char nameStop[] __asm__("s_09946620");
extern const char msgStopOk[] __asm__("s_0994662c");
extern const char msgStopFailed[] __asm__("s_09946650");
extern const char namePrev[] __asm__("s_099464ec");
extern const char msgPrevOk[] __asm__("s_099464f8");
extern const char msgPrevFailed[] __asm__("s_0994651c");
extern const char nameNext[] __asm__("s_09946548");
extern const char msgNextOk[] __asm__("s_09946554");
extern const char msgNextFailed[] __asm__("s_09946578");
extern const char namePlayGetOutputAttr[] __asm__("s_09943a44");
extern const char msgPlayGetOutputAttrOk[] __asm__("s_09943a60");
extern const char msgPlayGetOutputAttrFailed[] __asm__("s_09943a98");
extern const char nameGetTitleChapter[] __asm__("s_09944a78");
extern const char msgGetTitleChapterOk[] __asm__("s_09944a90");
extern const char msgGetTitleChapterFailed[] __asm__("s_09944ae4");
extern const char nameDvdGetDiscRegion[] __asm__("s_09944cec");
extern const char msgDvdGetDiscRegionOk[] __asm__("s_09944d04");
extern const char msgDvdGetDiscRegionFailed[] __asm__("s_09944d44");
extern const char nameDvdGetStatus[] __asm__("s_09944d80");
extern const char msgDvdGetStatusOk[] __asm__("s_09944d94");
extern const char msgDvdGetStatusFailed[] __asm__("s_09944dc0");
extern const char nameVideoGetInfo[] __asm__("s_09945314");
extern const char msgVideoGetInfoOk[] __asm__("s_09945328");
extern const char msgVideoGetInfoFailed[] __asm__("s_09945354");
extern const char nameTrksessionGetInfo[] __asm__("s_099461f8");
extern const char msgTrksessionGetInfoOk[] __asm__("s_09946210");
extern const char msgTrksessionGetInfoFailed[] __asm__("s_09946278");
extern const char namePlayGetInfo[] __asm__("s_099462b4");
extern const char msgPlayGetInfoOk[] __asm__("s_099462c8");
extern const char msgPlayGetInfoFailed[] __asm__("s_099462fc");
extern const CHBTraceInfo traceMmeApiOutput __asm__("d_09d7760c");
extern const CHBTraceInfo traceMmeApiDvd __asm__("d_09d77648");
extern const CHBTraceInfo traceMmeApiRegion __asm__("d_09d77654");
extern const CHBTraceInfo traceMmeApiConnect __asm__("d_09d776b4");
extern const char nameVideoGetSubtitleInfo[] __asm__("s_09944e8c");
extern const char msgVideoGetSubtitleInfoOk[] __asm__("s_09944ea8");
extern const char msgVideoGetSubtitleInfoFailed[] __asm__("s_09944ee0");
extern const char nameVideoGetAudioInfo[] __asm__("s_09944fac");
extern const char msgVideoGetAudioInfoOk[] __asm__("s_09944fc8");
extern const char msgVideoGetAudioInfoFailed[] __asm__("s_09945000");
extern const char nameVideoGetAngleInfo[] __asm__("s_099450c8");
extern const char msgVideoGetAngleInfoOk[] __asm__("s_099450e4");
extern const char msgVideoGetAngleInfoFailed[] __asm__("s_09945128");
extern const char nameAudioGetStatus[] __asm__("s_099460ac");
extern const char msgAudioGetStatusOk[] __asm__("s_099460c4");
extern const char msgAudioGetStatusFailed[] __asm__("s_099460f4");
extern const char msgDisconnectOk[] __asm__("s_099431e8");
extern const char msgDisconnectFailed[] __asm__("s_09943210");
extern const CHBTraceInfo traceMmeWorker __asm__("d_09d775dc");
extern const char msgWorkerTimeout[] __asm__("s_09942df0");
extern const char msgConnectOk[] __asm__("s_09946ebc");
extern const char msgEventOpenFailed[] __asm__("s_09946ef0");
extern const char msgConnectFailed[] __asm__("s_09946f14");

extern const char ar_0[] __asm__("s_09943448");
extern const char ar_1[] __asm__("s_0994345c");
extern const char ar_2[] __asm__("s_0994347c");
extern const char ar_3[] __asm__("s_09943494");
extern const char ar_4[] __asm__("s_099434b0");
extern const char ar_5[] __asm__("s_099434cc");
extern const char ar_6[] __asm__("s_099434ec");
extern const char ar_7[] __asm__("s_09943504");
extern const char ar_8[] __asm__("s_09943520");
extern const char ar_10[] __asm__("s_0994353c");
extern const char ar_11[] __asm__("s_09943560");
extern const char ar_12[] __asm__("s_09943574");
extern const char ar_13[] __asm__("s_0994358c");
extern const char ar_14[] __asm__("s_099435b0");
extern const char ar_def[] __asm__("s_099435d8");

struct mme_hdl_t;
struct mme_output_attr_t;
struct mme_dvd_status_t;
struct mme_video_info_t;

struct mme_video_subtitle_info_t;
struct mme_video_audio_info_t;
struct mme_audio_status_t;

struct mme_video_angle_info_t {
    int reserved;
    unsigned char total;
    signed char current;
};

struct mme_play_info_t {
    unsigned long long fid;
};

struct mme_trksessionview_info_t {
    unsigned long long trksessionid;
    int reserved[2];
    int track;
    int tracks;
    int title;
    int titles;
};

extern "C" {
int mme_getrepeat(mme_hdl_t *hdl) __asm__("FUN_093bfc40");
int mme_setrandom(mme_hdl_t *hdl, int mode) __asm__("FUN_093bfac0");
int mme_setrepeat(mme_hdl_t *hdl, int mode) __asm__("FUN_093bfbc0");
int mme_setscanmode(mme_hdl_t *hdl, unsigned long long time) __asm__("FUN_093bfe40");
int mme_getrandom(mme_hdl_t *hdl) __asm__("FUN_093bfb40");
int mme_trksessionview_get_info(mme_hdl_t *hdl, int a, int b, mme_trksessionview_info_t *info) __asm__("FUN_093c20c0");
int mme_stop(mme_hdl_t *hdl) __asm__("FUN_093bfcc0");
int mme_next(mme_hdl_t *hdl) __asm__("FUN_093bfd40");
int mme_prev(mme_hdl_t *hdl) __asm__("FUN_093bfdc0");
int mme_play_get_output_attr(mme_hdl_t *hdl, unsigned long long id, mme_output_attr_t *attr) __asm__("FUN_093be820");
int mme_dvd_get_disc_region(mme_hdl_t *hdl, unsigned long long id, unsigned *region) __asm__("FUN_093c1880");
int mme_dvd_get_status(mme_hdl_t *hdl, mme_dvd_status_t *status) __asm__("FUN_093c1660");
int mme_video_get_info(mme_hdl_t *hdl, mme_video_info_t *info) __asm__("FUN_093c1120");
int mme_trksession_get_info(mme_hdl_t *hdl, unsigned long long *trksession, unsigned long long *track,
                            unsigned long long *tracks) __asm__("FUN_093bf700");
int mme_play_get_info(mme_hdl_t *hdl, mme_play_info_t *info) __asm__("FUN_093c0740");
int mme_video_get_subtitle_info(mme_hdl_t *hdl, unsigned long long title, mme_video_subtitle_info_t *info)
    __asm__("FUN_093c1540");
int mme_video_get_audio_info(mme_hdl_t *hdl, unsigned long long title, mme_video_audio_info_t *info)
    __asm__("FUN_093c1420");
int mme_video_get_angle_info(mme_hdl_t *hdl, unsigned long long title, mme_video_angle_info_t *info)
    __asm__("FUN_093c1300");
int mme_audio_get_status(mme_hdl_t *hdl, mme_audio_status_t *status) __asm__("FUN_093c1080");
int mme_disconnect(mme_hdl_t *hdl) __asm__("FUN_093be640");
mme_hdl_t *mme_connect(const char *path, int flags) __asm__("FUN_093be5e0");
int mme_get_title_chapter(mme_hdl_t *hdl, unsigned long long *title, unsigned long long *titles,
                          unsigned long long *chapter, unsigned long long *chapters) __asm__("FUN_093c2000");
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime)
    __asm__("FUN_0804d0bc");
int mme_set_api_timeout(mme_hdl_t *hdl, int timeout) __asm__("FUN_093bd740");
int mme_get_api_timeout_remaining(mme_hdl_t *hdl, int *remaining) __asm__("FUN_093bd780");
int mme_trksessionview_read(mme_hdl_t *hdl, unsigned long long *fids, int size, int offset, int count, int flags) __asm__("FUN_093c24c0");
int *__get_errno_ptr() __attribute__((const));
}

extern "C" {
int ChannelCreate(unsigned flags);
int ConnectAttach(unsigned nd, int pid, int chid, unsigned index, int flags);
}

int hbThreadPriority(unsigned short id) __asm__("FUN_0808380c");

struct CMmeSigEvent {
    int sigev_notify;
    int sigev_coid;
    int sigev_value;
    short sigev_code;
    short sigev_priority;
};

struct CMmeApiEvents {
    int open(const CHBString &path) __asm__("FUN_08f9cd94");
    void close() __asm__("FUN_08f9cd34");

    CMmeApiEvents();

    void *m_vptr;
    int m_chid;
    int m_coid;
    CMmeSigEvent m_event;
};

const char *apiResultName(int result) __asm__("FUN_08f95eec");
void hbLog(int a, int level, const char *fmt, ...) __asm__("FUN_08082e60");

unsigned hbTickPeriod() __asm__("FUN_08084014");

class CMmeApi {
public:
    CMmeApi(const CHBString &path, const CHBString &name, int checkTimeouts, unsigned timeout, unsigned b);
    virtual ~CMmeApi();
    int getRepeat(int *repeat) __asm__("FUN_08f9a4f0");
    int setRandom(int mode) __asm__("FUN_08f9a7c0");
    int setRepeat(int mode) __asm__("FUN_08f9a5e0");
    int setScanMode(unsigned time) __asm__("FUN_08f9a3fc");
    int getRandom(int *random) __asm__("FUN_08f9a6d0");
    int trksessionviewGetInfo(int a, int b, mme_trksessionview_info_t *info) __asm__("FUN_08f9a998");
    int stop() __asm__("FUN_08f9b328");
    int prev() __asm__("FUN_08f9b078");
    int next() __asm__("FUN_08f9b158");
    int trksessionviewRead(unsigned long long *fids, int offset, int count, int *delivered) __asm__("FUN_08f9b710");
    int playGetOutputAttr(unsigned long long id, mme_output_attr_t *attr) __asm__("FUN_08f9651c");
    int getTitleChapter(unsigned long long &title, unsigned long long &titles, unsigned long long &chapter,
                        unsigned long long &chapters) __asm__("FUN_08f98148");
    int dvdGetDiscRegion(unsigned long long id, unsigned *region) __asm__("FUN_08f98544");
    int dvdGetStatus(mme_dvd_status_t *status) __asm__("FUN_08f9863c");
    int videoGetInfo(mme_video_info_t *info) __asm__("FUN_08f99070");
    int trksessionGetInfo(unsigned long long *trksession, unsigned long long *track, unsigned long long *tracks)
        __asm__("FUN_08f9aab8");
    int playGetInfo(mme_play_info_t *info) __asm__("FUN_08f9abcc");
    int connect(int flags) __asm__("FUN_08f9c418");
    const CHBString &path() const __asm__("FUN_08f95b3c");
    int disconnect() __asm__("FUN_08f95b50");
    int videoGetSubtitleInfo(unsigned long long title, mme_video_subtitle_info_t *info) __asm__("FUN_08f98830");
    int videoGetAudioInfo(unsigned long long title, mme_video_audio_info_t *info) __asm__("FUN_08f98a44");
    int videoGetAngleInfo(unsigned long long title, int *angle, int *angles) __asm__("FUN_08f98c58");
    int audioGetStatus(mme_audio_status_t *status) __asm__("FUN_08f9a8b0");
private:
    void setApiTimeout(int timeout) __asm__("FUN_08f95e5c");
    int mapError(int error) __asm__("FUN_08f95fac");
    void setConnected(int flags)
    {
        m_connected = 1;
        m_flags = flags;
    }
    void prepareConnect(unsigned ms, unsigned long long *timeout) __asm__("FUN_08f9c3dc");

    CHBString m_path;
    CHBString m_name;
    mme_hdl_t *m_hdl;
    int m_connected;
    int m_flags;
    CMmeApiEvents m_events;
    unsigned m_timeout;
    unsigned m_38;
    int m_busy;
    const char *m_call;
    unsigned long long m_connectTimeout;
};

struct CMmeWorkerBase {
    CMmeWorkerBase();
    virtual ~CMmeWorkerBase();
    char m_pad4[44 - 4];
};

struct CMmeWorker : CMmeWorkerBase {
    CMmeWorker(const CHBString &path, const CHBString &name, int option, int flags);
    virtual ~CMmeWorker();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void onStateChanged();

    void checkResult(int result) __asm__("FUN_08f9560c");
    void onTimeout() __asm__("FUN_08f951f4");

    CMmeApi m_api;
    CHBString m_name;
    int m_7c;
    unsigned m_80;
    int m_state;
};

CMmeWorker::CMmeWorker(const CHBString &path, const CHBString &name, int option, int flags)
    : m_api(path, name, option, 0, 0), m_name(name), m_7c(flags), m_80(hbTickPeriod() * 4 / 10), m_state(0)
{
    if (m_80 < 1 || m_80 > 10000)
        m_80 = 10000;
    if (m_80 < 1000)
        m_80 = 1000;
}

extern const CHBTraceInfo traceMmeApiCtor __asm__("d_09d776b4");
extern const char msgMmeApiCtor[] __asm__("s_09943190");
const char *boolName(int value) __asm__("FUN_08f95a00") __attribute__((pure));

CMmeApi::CMmeApi(const CHBString &path, const CHBString &name, int checkTimeouts, unsigned timeout, const unsigned b)
    : m_path(path), m_name(name), m_hdl(0), m_connected(0), m_flags(0), m_timeout(timeout), m_38(b), m_busy(0),
      m_call(0), m_connectTimeout(0)
{
    CHBTrace trace(&traceMmeApiCtor);
    unsigned tick = hbTickPeriod();
    if (checkTimeouts) {
        if (m_timeout == 0 || tick < m_timeout)
            m_timeout = tick * 8 / 10;
        if (m_38 == 0 || tick < m_38)
            m_38 = tick * 8 / 10;
    } else {
        m_timeout = 0;
        m_38 = 0;
    }
    trace.info(msgMmeApiCtor, m_name.c_str(), boolName(checkTimeouts), tick, m_38, m_timeout);
}

void CMmeApi::setApiTimeout(int timeout)
{
    CHBTrace trace(&traceSetApiTimeout);
    if (timeout) {
        if (mme_set_api_timeout(m_hdl, timeout) != -1)
            trace.info(msgSetApiTimeoutOk, m_name.c_str(), timeout);
        else
            trace.warning(msgSetApiTimeoutFailed, m_name.c_str(), timeout, *__get_errno_ptr());
    }
}

int CMmeApi::mapError(int error)
{
    int result = 8;
    CHBTrace trace(&traceMapError);
    switch (error) {
    case 22:
        result = 5;
        break;
    case 61:
        result = 6;
        break;
    case 2:
        result = 7;
        break;
    case 9:
        result = 4;
        break;
    case 11:
        result = 10;
        break;
    case 16:
        result = 11;
        break;
    case 47:
        result = 12;
        break;
    case 89:
        result = 13;
        break;
    case 260:
        result = 2;
        m_busy = 1;
        break;
    case 4: {
        result = 14;
        int remaining;
        int rc = mme_get_api_timeout_remaining(m_hdl, &remaining);
        trace.warning(msgTimeoutRemaining, remaining, rc);
        if (rc != -1) {
            if (remaining == 0) {
                result = 2;
                trace.error(msgNoResponse, m_name.c_str(), m_call, m_timeout, remaining);
                hbLog(0, 2, msgNoResponseLog, m_name.c_str(), m_call, m_timeout, remaining);
                m_busy = 1;
            }
        } else if (*__get_errno_ptr() != 22) {
            trace.warning(msgSilentIgnore);
        }
        break;
    }
    }
    trace.warning(msgApiResult, error, apiResultName(result));
    return result;
}

int CMmeApi::getRepeat(int *repeat)
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameGetRepeat);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameGetRepeat;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_getrepeat(m_hdl);
    if (rc != -1) {
        trace.info(msgGetRepeatOk, m_name.c_str(), rc);
        *repeat = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgGetRepeatFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::getRandom(int *random)
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameGetRandom);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameGetRandom;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_getrandom(m_hdl);
    if (rc != -1) {
        trace.info(msgGetRandomOk, m_name.c_str(), rc);
        *random = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgGetRandomFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::trksessionviewGetInfo(int a, int b, mme_trksessionview_info_t *info)
{
    CHBTrace trace(&traceMmeApiTrksession);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameTrksessionviewGetInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameTrksessionviewGetInfo;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_trksessionview_get_info(m_hdl, a, b, info);
    if (rc != -1) {
        trace.info(msgTrksessionviewGetInfoOk, m_name.c_str(), a, b, info->trksessionid, info->track, info->tracks,
                   info->title, info->titles);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgTrksessionviewGetInfoFailed, m_name.c_str(), a, b, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::stop()
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameStop);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameStop;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_stop(m_hdl);
    if (rc != -1) {
        trace.info(msgStopOk, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgStopFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::prev()
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), namePrev);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = namePrev;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_prev(m_hdl);
    if (rc != -1) {
        trace.info(msgPrevOk, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgPrevFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::next()
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameNext);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameNext;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_next(m_hdl);
    if (rc != -1) {
        trace.info(msgNextOk, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgNextFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::playGetOutputAttr(unsigned long long id, mme_output_attr_t *attr)
{
    int result = 0;
    CHBTrace trace(&traceMmeApiOutput);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), namePlayGetOutputAttr);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = namePlayGetOutputAttr;
    setApiTimeout(m_timeout);
    int rc = mme_play_get_output_attr(m_hdl, id, attr);
    if (rc != -1) {
        trace.info(msgPlayGetOutputAttrOk, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgPlayGetOutputAttrFailed, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::getTitleChapter(unsigned long long &title, unsigned long long &titles, unsigned long long &chapter,
                             unsigned long long &chapters)
{
    CHBTrace trace(&traceMmeApiDvd);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameGetTitleChapter);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameGetTitleChapter;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_get_title_chapter(m_hdl, &title, &titles, &chapter, &chapters);
    if (rc != -1) {
        trace.info(msgGetTitleChapterOk, m_name.c_str(), title, titles, chapter, chapters);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgGetTitleChapterFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::dvdGetDiscRegion(unsigned long long id, unsigned *region)
{
    CHBTrace trace(&traceMmeApiRegion);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameDvdGetDiscRegion);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameDvdGetDiscRegion;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_dvd_get_disc_region(m_hdl, id, region);
    if (rc != -1) {
        trace.info(msgDvdGetDiscRegionOk, m_name.c_str(), *region);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgDvdGetDiscRegionFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::dvdGetStatus(mme_dvd_status_t *status)
{
    CHBTrace trace(&traceMmeApiDvd);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameDvdGetStatus);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameDvdGetStatus;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_dvd_get_status(m_hdl, status);
    if (rc != -1) {
        trace.info(msgDvdGetStatusOk, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgDvdGetStatusFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::videoGetInfo(mme_video_info_t *info)
{
    CHBTrace trace(&traceMmeApiDvd);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameVideoGetInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameVideoGetInfo;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_video_get_info(m_hdl, info);
    if (rc != -1) {
        trace.info(msgVideoGetInfoOk, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgVideoGetInfoFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::trksessionGetInfo(unsigned long long *trksession, unsigned long long *track,
                               unsigned long long *tracks)
{
    CHBTrace trace(&traceMmeApiTrksession);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameTrksessionGetInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameTrksessionGetInfo;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_trksession_get_info(m_hdl, trksession, track, tracks);
    if (rc != -1) {
        trace.info(msgTrksessionGetInfoOk, m_name.c_str(), *trksession, *track, *tracks);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgTrksessionGetInfoFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::playGetInfo(mme_play_info_t *info)
{
    CHBTrace trace(&traceMmeApiTrksession);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), namePlayGetInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = namePlayGetInfo;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_play_get_info(m_hdl, info);
    if (rc != -1) {
        trace.info(msgPlayGetInfoOk, m_name.c_str(), info->fid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgPlayGetInfoFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::connect(int flags)
{
    int result = 1;
    CHBTrace trace(&traceMmeApiConnect);
    if (!m_connected) {
        prepareConnect(m_38, &m_connectTimeout);
        m_hdl = mme_connect(m_path.c_str(), 0);
        if (m_hdl != 0) {
            trace.info(msgConnectOk, m_name.c_str(), m_path.c_str(), m_hdl);
            setConnected(flags);
            if (flags != 0) {
                if (m_events.open(m_path) == 2)
                    trace.error(msgEventOpenFailed, m_path.c_str());
            }
            result = 0;
            m_busy = 0;
        } else {
            int error = *__get_errno_ptr();
            if (error == 2)
                trace.info(msgConnectFailed, m_name.c_str(), m_path.c_str(), error);
            else
                trace.error(msgConnectFailed, m_name.c_str(), m_path.c_str(), error);
            if (error != 4) {
                if (error == 0x104) {
                    result = 2;
                    m_busy = 1;
                }
            } else {
                result = 14;
                if ((int)(m_connectTimeout / 1000000) == 0) {
                    result = 2;
                    m_busy = 1;
                }
            }
        }
    } else {
        result = 0;
    }
    return result;
}

void CMmeApi::prepareConnect(unsigned ms, unsigned long long *timeout)
{
    if (ms != 0) {
        unsigned long long ns = (unsigned long long)ms * 1000000;
        TimerTimeout(2, 0x50, 0, &ns, timeout);
    }
}

void CMmeWorker::onTimeout()
{
    CHBTrace trace(&traceMmeWorker);
    trace.error(msgWorkerTimeout, m_name.c_str(), m_api.path().c_str());
    m_state = 3;
    onStateChanged();
}

void CMmeWorker::checkResult(int result)
{
    if (result == 2)
        onTimeout();
}

int CMmeApi::videoGetSubtitleInfo(unsigned long long title, mme_video_subtitle_info_t *info)
{
    CHBTrace trace(&traceMmeApiRegion);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameVideoGetSubtitleInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameVideoGetSubtitleInfo;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_video_get_subtitle_info(m_hdl, title, info);
    if (rc != -1) {
        trace.info(msgVideoGetSubtitleInfoOk, m_name.c_str(), title);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgVideoGetSubtitleInfoFailed, m_name.c_str(), title, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::videoGetAudioInfo(unsigned long long title, mme_video_audio_info_t *info)
{
    CHBTrace trace(&traceMmeApiRegion);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameVideoGetAudioInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameVideoGetAudioInfo;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_video_get_audio_info(m_hdl, title, info);
    if (rc != -1) {
        trace.info(msgVideoGetAudioInfoOk, m_name.c_str(), title);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgVideoGetAudioInfoFailed, m_name.c_str(), title, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::audioGetStatus(mme_audio_status_t *status)
{
    CHBTrace trace(&traceMmeApiTrksession);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameAudioGetStatus);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameAudioGetStatus;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_audio_get_status(m_hdl, status);
    if (rc != -1) {
        trace.info(msgAudioGetStatusOk, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgAudioGetStatusFailed, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::videoGetAngleInfo(unsigned long long title, int *angle, int *angles)
{
    CHBTrace trace(&traceMmeApiRegion);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameVideoGetAngleInfo);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameVideoGetAngleInfo;
    setApiTimeout(m_timeout);
    int result = 0;
    mme_video_angle_info_t info;
    int rc = mme_video_get_angle_info(m_hdl, title, &info);
    if (rc != -1) {
        trace.info(msgVideoGetAngleInfoOk, m_name.c_str(), title, info.current, info.total);
        *angle = info.current;
        *angles = info.total;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgVideoGetAngleInfoFailed, m_name.c_str(), title, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::disconnect()
{
    int result = 1;
    CHBTrace trace(&traceMmeApiConnect);
    if (m_connected) {
        m_events.close();
        int rc = mme_disconnect(m_hdl);
        if (rc != -1) {
            trace.info(msgDisconnectOk, m_name.c_str());
            m_connected = 0;
            result = 0;
        } else {
            int error = *__get_errno_ptr();
            trace.error(msgDisconnectFailed, m_name.c_str(), error);
            if (error == 9) {
                m_connected = 0;
                result = 0;
            }
        }
    } else {
        result = 0;
    }
    return result;
}

int CMmeApi::trksessionviewRead(unsigned long long *fids, int offset, int count, int *delivered)
{
    CHBTrace trace(&traceMmeApiTrksessionRead);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameTrksessionviewRead);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameTrksessionviewRead;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_trksessionview_read(m_hdl, fids, 8, offset, count, 0);
    if (rc != -1) {
        trace.info(msgTrksessionviewReadOk, m_name.c_str(), offset, count);
        *delivered = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgTrksessionviewReadFailed, m_name.c_str(), offset, count, error);
        result = mapError(error);
    }
    return result;
}

const char *apiResultName(int result)
{
    switch (result) {
    case 0: return ar_0;
    case 1: return ar_1;
    case 2: return ar_2;
    case 3: return ar_3;
    case 4: return ar_4;
    case 5: return ar_5;
    case 6: return ar_6;
    case 7: return ar_7;
    case 8: return ar_8;
    case 10: return ar_10;
    case 11: return ar_11;
    case 12: return ar_12;
    case 13: return ar_13;
    case 14: return ar_14;
    default: return ar_def;
    }
}

int CMmeApiEvents::open(const CHBString &path)
{
    int result = 2;
    m_chid = ChannelCreate(0);
    if (m_chid != -1) {
        m_coid = ConnectAttach(0, 0, m_chid, 0x40000000, 0);
        if (m_coid != -1) {
            CMmeSigEvent *event = &m_event;
            event->sigev_notify = 4;
            event->sigev_coid = m_coid;
            event->sigev_priority = hbThreadPriority(0xffff);
            event->sigev_code = 5;
            event->sigev_value = 0;
            result = 0;
        }
    }
    return result;
}

int CMmeApi::setRandom(int mode)
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameSetRandom);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameSetRandom;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_setrandom(m_hdl, mode);
    if (rc != -1) {
        trace.info(msgSetRandomOk, m_name.c_str(), mode);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgSetRandomFailed, m_name.c_str(), mode, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::setRepeat(int mode)
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameSetRepeat);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameSetRepeat;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_setrepeat(m_hdl, mode);
    if (rc != -1) {
        trace.info(msgSetRepeatOk, m_name.c_str(), mode);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgSetRepeatFailed, m_name.c_str(), mode, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApi::setScanMode(unsigned time)
{
    CHBTrace trace(&traceMmeApi);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), nameSetScanMode);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = nameSetScanMode;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_setscanmode(m_hdl, time);
    if (rc != -1) {
        trace.info(msgSetScanModeOk, m_name.c_str(), time);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(msgSetScanModeFailed, m_name.c_str(), time, error);
        result = mapError(error);
    }
    return result;
}
