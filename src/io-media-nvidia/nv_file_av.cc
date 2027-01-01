/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -fno-exceptions -fno-rtti */
extern "C" {
void *malloc(unsigned n);
void free(void *p);
void *memset(void *d, int c, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
void *memmove(void *d, const void *s, unsigned n);
int memcmp(const void *a, const void *b, unsigned n);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_destroy(void *m);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int sprintf(char *s, const char *fmt, ...);
unsigned delay(unsigned ms);
int open(const char *path, int flags, ...);
int close(int fd);
int unlink(const char *path);
void iom_dbg_line(const char *line, int len);
int nv_video_prepare(void *graph, const char *url, int fmt, void *conf, unsigned long long *dur);
}

inline void *operator new(unsigned, void *p) { return p; }

#include "nv_file_video.h"

#define NV_FULL ((int)0x80000012)
#define NV_LATE ((int)0x8000001f)
#define NV_UNSUPPORTED ((int)0x8000000a)
#define NV_NOT_IMPLEMENTED ((int)0x8000000c)
#define NV_NO_MEMORY ((int)0x80000010)
#define NV_BUSY ((int)0x80000014)
#define NV_NO_TIME ((long long)0x8000000000000000ULL)
#define NV_MAX_TIME 0x7fffffffffffffffLL
#define NV_PREROLL 31500
#define NV_VIDEO_ENDING 1
#define FILM_FILE "/fs/tmpfs/film_video"
#define NV_AUDIO_ENDING 2

struct NvAudio {
    int x[10];
};

struct NvAReq {
    int type;
    int x4;
    int x8;
    int channels;
    int rate;
    char pad20[76];
};

void nv_audio_init(NvAudio *a) __asm__("FUN_080e0400");
void nv_audio_free(NvAudio *a) __asm__("FUN_080e0460");
int nv_audio_open(NvAudio *a, void *cb, void *clock) __asm__("FUN_080e04a0");
int nv_audio_close(NvAudio *a) __asm__("FUN_080e04c0");
int nv_audio_flush(NvAudio *a) __asm__("FUN_080e0520");
int nv_audio_eos(NvAudio *a) __asm__("FUN_080e0560");
int nv_audio_push(NvAudio *a, void *buf) __asm__("FUN_080e05a0");
int nv_audio_set_conf(NvAudio *a, void *conf) __asm__("FUN_080e05e0");
int nv_audio_configure(NvAudio *a, NvAReq *r) __asm__("FUN_080e0620");
void nv_areq_init(NvAReq *r) __asm__("FUN_080e0280");
void *nv_realloc(void *p, unsigned n) __asm__("FUN_0816ff00");
int nv_demux_need_video(NvDemux *d) __asm__("FUN_08105ae0");
int nv_demux_seek(NvDemux *d, long long t, long long *start, long long stop) __asm__("FUN_08105b60");
int nv_demux_speed(NvDemux *d, long long start, float speed) __asm__("FUN_08105ba0");
int nv_holder_flush(NvHolder *h) __asm__("FUN_080de8c0");

struct AvBuf {
    void *vt;
    unsigned char *data;
    unsigned size;
    unsigned char *pos;
    unsigned len;
    long long pts;
};

struct CFileAv;

struct AvDemuxCb {
    virtual void d1();
    virtual void d0();
    virtual int PutVideo(AvBuf *buf);
    virtual int PutAudio(AvBuf *buf);
    virtual int Started();
    virtual int Closed();
    virtual int Error(int err);
    CFileAv *f;
};

struct AvVideoCb {
    virtual void d1();
    virtual void d0();
    virtual int Need();
    virtual int Error(int err);
    virtual int Eos();
    virtual int Extra();
    CFileAv *f;
};

struct AvAudioCb {
    virtual void d1();
    virtual void d0();
    virtual int Need();
    virtual int Error(int err);
    virtual int Eos();
    CFileAv *f;
};

struct AvClockCb {
    virtual void d1();
    virtual void d0();
    virtual int c0();
    virtual int OnPtm(long long t);
    CFileAv *f;
};

struct CFileAv {
    virtual int AddRef();
    virtual int Release();
    virtual void d1();
    virtual void d0();
    virtual int Open(NvOwner *owner);
    virtual int Close();
    virtual int s6();
    virtual int s7();
    virtual int s8();
    virtual int s9();
    virtual int PlayStart();
    virtual int PlayStop();
    virtual int s12();
    virtual int s13();
    virtual int SetSpeed(float speed);
    virtual int SetPosition(long long t);

    int Configure(const char *url, int fmt);
    int ConfigureVideo();
    int ConfigureAudio();
    int Stop();
    int Speed(float s);
    int Seek(long long pos);
    void Rejoin();
    void Halt();
    int Resume(int preroll);
    void Ending();
    void Ended(int stream);
    int Yield(AvBuf *buf);

    int refs;
    int opened;
    int locked;
    int running;
    float speed;
    float saved;
    long long start;
    long long last_pts;
    long long duration;
    NvOwner *owner;
    NvClock *clock;
    NvDemux demux;
    NvHolder video;
    NvAudio audio;
    AvDemuxCb dcb;
    AvVideoCb vcb;
    AvAudioCb acb;
    AvClockCb ccb;
    NvVReq vreq;
    NvAReq areq;
    int has_video;
    int has_audio;
    int video_seen;
    int audio_seen;
    int ending;
    int scanned;
    volatile int halting;
    int yielded;
    unsigned char head[1024];
    unsigned head_len;
    int head_read;
    int refused;
    long long left;
    int mutex[2];
};

static void av_log(const char *fmt, int a = 0, int b = 0, int c = 0, int d = 0)
{
    char buf[160];
    iom_dbg_line(buf, sprintf(buf, fmt, a, b, c, d));
}

static char video_lock;
static char film_lock;
static char film_cmd;
static CFileAv *film;
volatile int nv_raw_video_open;
volatile int nv_film_leaving;

static int try_lock(char *lock)
{
    int got;
    __asm__ volatile("tas.b @%1\n\tmovt %0" : "=r"(got) : "r"(lock) : "t", "memory");
    return got;
}

static void unlock(char *lock)
{
    __asm__ volatile("" : : : "memory");
    *(volatile char *)lock = 0;
}

static void wait_lock(char *lock)
{
    while (!try_lock(lock))
        delay(2);
}

void nv_decoder_lock(void)
{
    wait_lock(&film_lock);
}

int nv_decoder_trylock(void)
{
    return try_lock(&film_lock);
}

void nv_decoder_unlock(void)
{
    unlock(&film_lock);
}

void nv_film_mark(void)
{
    if (film || nv_dvd_open())
        close(open(FILM_FILE, 0x301, 0666));
    else
        unlink(FILM_FILE);
}

void nv_film_give_way(void)
{
    wait_lock(&film_lock);
    nv_dvd_give_way();
    if (film && film->has_video && !film->yielded) {
        av_log("av video gives way to Android Auto\n");
        film->yielded = 1;
        film->left = film->clock->Time();
        nv_film_leaving = 1;
        nv_holder_flush(&film->video);
        nv_holder_close(&film->video);
        nv_film_leaving = 0;
        nv_demux_need_video(&film->demux);
        if (film->ending & NV_VIDEO_ENDING)
            film->Ended(NV_VIDEO_ENDING);
    }
    unlock(&film_lock);
}

void nv_film_return(void)
{
    nv_dvd_return();
    wait_lock(&film_cmd);
    if (film)
        film->Rejoin();
    unlock(&film_cmd);
}

int CFileAv::AddRef()
{
    return ++refs;
}

int CFileAv::Release()
{
    int n = --refs;
    if (n == 0) {
        nv_audio_free(&audio);
        nv_holder_free(&video);
        nv_demux_free(&demux);
        if (clock)
            clock->Release();
        if (locked)
            unlock(&video_lock);
        pthread_mutex_destroy(mutex);
        free(this);
    }
    return n;
}

void CFileAv::d1()
{
}

void CFileAv::d0()
{
}

int CFileAv::Open(NvOwner *o)
{
    int r = clock->Attach(&ccb);
    if (r < 0)
        return r;
    r = nv_demux_attach(&demux, &dcb);
    if (r >= 0)
        r = nv_holder_set(&video, &vcb, clock);
    if (r >= 0)
        r = nv_audio_open(&audio, &acb, clock);
    if (r < 0) {
        nv_demux_detach(&demux);
        clock->Detach(&ccb);
        return r;
    }
    owner = o;
    opened = 1;
    return 0;
}

int CFileAv::Close()
{
    if (!opened)
        return 0;
    wait_lock(&film_cmd);
    Stop();
    nv_demux_detach(&demux);
    wait_lock(&film_lock);
    if (film == this) {
        film = 0;
        nv_film_mark();
    }
    nv_holder_close(&video);
    unlock(&film_lock);
    nv_audio_close(&audio);
    clock->Detach(&ccb);
    opened = 0;
    owner = 0;
    if (locked)
        unlock(&video_lock);
    locked = 0;
    unlock(&film_cmd);
    return 0;
}

int CFileAv::s6()
{
    return NV_NOT_IMPLEMENTED;
}

int CFileAv::s7()
{
    return NV_NOT_IMPLEMENTED;
}

int CFileAv::s8()
{
    return NV_NOT_IMPLEMENTED;
}

int CFileAv::s9()
{
    return NV_NOT_IMPLEMENTED;
}

int CFileAv::s12()
{
    return NV_NOT_IMPLEMENTED;
}

int CFileAv::s13()
{
    return NV_NOT_IMPLEMENTED;
}

int CFileAv::ConfigureVideo()
{
    nv_vreq_init(&vreq);
    int r = nv_demux_vinfo(&demux, &vreq);
    if (r != 0)
        return r;
    av_log("av video %.4s %dx%d rate %d\n", (int)&vreq.fourcc, vreq.width, vreq.height, (int)(vreq.rate * 100));
    if (vreq.width > 720 || vreq.height > 576)
        return NV_UNSUPPORTED;
    if (!(vreq.aspect > 0.0f))
        vreq.aspect = (float)vreq.width / vreq.height;
    wait_lock(&film_lock);
    yielded = nv_raw_video_open != 0;
    r = yielded ? 0 : nv_holder_configure(&video, &vreq);
    if (r >= 0) {
        has_video = 1;
        film = this;
        nv_film_mark();
    }
    unlock(&film_lock);
    return r < 0 ? r : 0;
}

int CFileAv::ConfigureAudio()
{
    nv_areq_init(&areq);
    int r = nv_demux_ainfo(&demux, &areq);
    if (r != 0)
        return r;
    av_log("av audio type %d channels %d rate %d\n", areq.type, areq.channels, areq.rate);
    r = nv_audio_configure(&audio, &areq);
    if (r < 0)
        return r;
    has_audio = 1;
    return 0;
}

int CFileAv::Configure(const char *url, int fmt)
{
    int r = nv_demux_open(&demux, url, fmt);
    if (r < 0)
        return r;
    int v = ConfigureVideo();
    if (v < 0)
        return v;
    r = ConfigureAudio();
    if (r < 0)
        return r;
    if (v > 0 && r == 0)
        return NV_UNSUPPORTED;
    NvInfo info;
    r = nv_demux_info(&demux, &info);
    if (r < 0)
        return r;
    duration = info.duration > 0 ? info.duration : NV_MAX_TIME;
    start = 0;
    last_pts = NV_MAX_TIME;
    speed = 1.0f;
    saved = 0.0f;
    nv_demux_speed(&demux, 0, speed);
    clock->SetRate(speed);
    return 0;
}

void CFileAv::Halt()
{
    halting = 1;
    clock->Stop();
    nv_demux_stop(&demux);
    pthread_mutex_lock(mutex);
    ending = 0;
    pthread_mutex_unlock(mutex);
    nv_audio_flush(&audio);
    wait_lock(&film_lock);
    nv_holder_flush(&video);
    unlock(&film_lock);
}

int CFileAv::Resume(int preroll)
{
    halting = 0;
    video_seen = 0;
    audio_seen = 0;
    last_pts = speed < 0.0f ? NV_NO_TIME : NV_MAX_TIME;
    clock->Start(start, preroll);
    return nv_demux_start(&demux);
}

int CFileAv::PlayStart()
{
    wait_lock(&film_cmd);
    Stop();
    int r = Resume(NV_PREROLL);
    if (r < 0)
        av_log("av demux start failed %x\n", r);
    else
        running = 1;
    unlock(&film_cmd);
    return r < 0 ? r : 0;
}

int CFileAv::PlayStop()
{
    wait_lock(&film_cmd);
    Stop();
    unlock(&film_cmd);
    return 0;
}

int CFileAv::Stop()
{
    if (!running)
        return 0;
    Halt();
    running = 0;
    return 0;
}

void CFileAv::Rejoin()
{
    if (yielded && !nv_raw_video_open && running && speed == 1.0f) {
        long long t = has_audio ? clock->Time() : left;
        Seek(t < 0 ? 0 : t);
    }
}

int CFileAv::SetSpeed(float s)
{
    wait_lock(&film_cmd);
    int r = Speed(s);
    unlock(&film_cmd);
    return r;
}

int CFileAv::SetPosition(long long pos)
{
    int r = 0;
    wait_lock(&film_cmd);
    if (scanned)
        scanned = 0;
    else
        r = Seek(pos);
    unlock(&film_cmd);
    return r;
}

int CFileAv::Speed(float s)
{
    s = (float)(int)(s < 0.0f ? s - 0.5f : s + 0.5f);
    if (s == speed)
        return 0;
    if (speed == 0.0f && s == saved) {
        speed = s;
        clock->SetRate(s);
        Rejoin();
        return 0;
    }
    if (s == 0.0f) {
        saved = speed;
        speed = s;
        clock->SetRate(s);
        return 0;
    }
    if (!running)
        return 1;
    NvInfo info;
    int r = nv_demux_info(&demux, &info);
    if (r < 0)
        return r;
    if (!info.seekable || !info.x12)
        return 1;
    float was = speed == 0.0f ? saved : speed;
    long long pts = last_pts;
    Halt();
    long long t = clock->Time();
    if (was < 0.0f ? pts > t : pts < t)
        t = pts;
    if (t < 0)
        t = 0;
    if (t >= info.duration)
        t = info.duration - 1;
    speed = s;
    r = nv_demux_seek(&demux, t, &start, t);
    if (r >= 0)
        r = nv_demux_speed(&demux, start, s);
    if (r >= 0) {
        clock->SetRate(s);
        r = Resume(0);
    }
    scanned = r >= 0 && s == 1.0f;
    if (r < 0) {
        av_log("av speed failed %x\n", r);
        Stop();
    }
    return r < 0 ? r : 0;
}

int CFileAv::Seek(long long pos)
{
    NvInfo info;
    int r = nv_demux_info(&demux, &info);
    if (r < 0)
        return r;
    if (!info.seekable || pos < 0 || pos >= info.duration)
        return NV_UNSUPPORTED;
    long long t = start;
    if (running) {
        t = clock->Time();
        Halt();
    }
    r = nv_demux_seek(&demux, pos, &start, t);
    if (r >= 0 && running) {
        float rate;
        r = clock->GetRate(&rate);
        if (r >= 0)
            r = Resume(rate < 0.0f ? -NV_PREROLL : NV_PREROLL);
    }
    if (r < 0) {
        av_log("av seek failed %x\n", r);
        Stop();
        return r;
    }
    return 0;
}

void CFileAv::Ending()
{
    pthread_mutex_lock(mutex);
    ending = (video_seen && !yielded ? NV_VIDEO_ENDING : 0) | (audio_seen ? NV_AUDIO_ENDING : 0);
    if (!ending)
        ending = has_video ? NV_VIDEO_ENDING : NV_AUDIO_ENDING;
    pthread_mutex_unlock(mutex);
}

void CFileAv::Ended(int stream)
{
    pthread_mutex_lock(mutex);
    int done = ending == stream;
    ending &= ~stream;
    pthread_mutex_unlock(mutex);
    if (done && owner) {
        owner->OnDemuxEnd();
        owner->OnEnd();
    }
}

void AvDemuxCb::d1()
{
}

void AvDemuxCb::d0()
{
}

static int find_picture(const NvVReq *q, const AvBuf *b, int *keyframe)
{
    int h264 = !memcmp(&q->fourcc, "H264", 4);
    *keyframe = !h264;
    if (b->len < 4 || b->pos[0] || b->pos[1])
        return 0;
    for (unsigned i = 0; i + 4 < b->len; i++) {
        const unsigned char *p = b->pos + i;
        if (p[0] || p[1] || p[2] != 1)
            continue;
        int type = h264 ? p[3] & 0x1f : p[3];
        if (h264 && type >= 1 && type <= 5) {
            *keyframe = type == 5;
            return i;
        }
        if (!h264 && type == 0xb6) {
            *keyframe = !(p[4] & 0xc0);
            return i;
        }
    }
    return 0;
}

static int prepend(AvBuf *b, const unsigned char *head, unsigned len)
{
    unsigned at = b->pos - b->data;
    if (at + b->len + len > b->size) {
        unsigned char *p = (unsigned char *)nv_realloc(b->data, at + b->len + len);
        if (!p)
            return 0;
        b->data = p;
        b->pos = p + at;
        b->size = at + b->len + len;
    }
    memmove(b->pos + len, b->pos, b->len);
    memcpy(b->pos, head, len);
    b->len += len;
    return 1;
}

int CFileAv::Yield(AvBuf *buf)
{
    int keyframe;
    while (yielded && nv_raw_video_open && !halting && (!has_audio || speed != 1.0f))
        delay(20);
    if (!yielded)
        return 0;
    if (refused)
        return 1;
    find_picture(&vreq, buf, &keyframe);
    if (nv_raw_video_open || speed != 1.0f || !keyframe || !try_lock(&film_lock))
        return 1;
    if (!nv_raw_video_open) {
        int r = nv_holder_configure(&video, &vreq);
        av_log("av video is back %x\n", r);
        if (r >= 0 && prepend(buf, head, head_len)) {
            yielded = 0;
        } else {
            refused = 1;
            nv_holder_close(&video);
        }
    }
    unlock(&film_lock);
    return yielded;
}

int AvDemuxCb::PutVideo(AvBuf *buf)
{
    if (!f->has_video) {
        int r = f->ConfigureVideo();
        if (r != 0)
            return r < 0 ? r : 0;
    }
    if (!f->head_read) {
        int keyframe;
        unsigned len = find_picture(&f->vreq, buf, &keyframe);
        f->head_len = len <= sizeof f->head ? len : 0;
        memcpy(f->head, buf->pos, f->head_len);
        f->head_read = 1;
    }
    if (f->Yield(buf))
        return 0;
    if (buf->pts == 0)
        buf->pts = 1;
    if (!try_lock(&film_lock))
        return 0;
    int r = f->yielded ? 0 : nv_holder_push(&f->video, buf);
    unlock(&film_lock);
    if (r < 0)
        return r;
    if (buf->pts != NV_NO_TIME)
        f->last_pts = buf->pts;
    f->video_seen = 1;
    return r;
}

int AvDemuxCb::PutAudio(AvBuf *buf)
{
    if (!f->has_audio) {
        int r = f->ConfigureAudio();
        if (r != 0)
            return r < 0 ? r : 0;
    }
    if (f->speed != 1.0f && !(f->speed == 0.0f && f->saved == 1.0f))
        return 0;
    int r = nv_audio_push(&f->audio, buf);
    if (r >= 0)
        f->audio_seen = 1;
    return r;
}

int AvDemuxCb::Started()
{
    return 0;
}

int AvDemuxCb::Closed()
{
    f->Ending();
    wait_lock(&film_lock);
    int away = f->yielded;
    if (f->has_video)
        nv_holder_eos(&f->video);
    unlock(&film_lock);
    if (away)
        f->Ended(NV_VIDEO_ENDING);
    if (f->has_audio)
        nv_audio_eos(&f->audio);
    return 0;
}

int AvDemuxCb::Error(int err)
{
    av_log("av demux error %x\n", err);
    if (f->owner)
        f->owner->OnError(err);
    return 0;
}

void AvVideoCb::d1()
{
}

void AvVideoCb::d0()
{
}

int AvVideoCb::Need()
{
    return nv_demux_need_video(&f->demux);
}

int AvVideoCb::Error(int err)
{
    if (err == NV_LATE)
        return 0;
    av_log("av video error %x\n", err);
    if (f->owner)
        f->owner->OnError(err);
    return 0;
}

int AvVideoCb::Eos()
{
    f->Ended(NV_VIDEO_ENDING);
    return 0;
}

int AvVideoCb::Extra()
{
    return 0;
}

void AvAudioCb::d1()
{
}

void AvAudioCb::d0()
{
}

int AvAudioCb::Need()
{
    return nv_demux_kick(&f->demux);
}

int AvAudioCb::Error(int err)
{
    av_log("av audio error %x\n", err);
    if (f->owner)
        f->owner->OnError(err);
    return 0;
}

int AvAudioCb::Eos()
{
    f->Ended(NV_AUDIO_ENDING);
    return 0;
}

void AvClockCb::d1()
{
}

void AvClockCb::d0()
{
}

int AvClockCb::c0()
{
    return 0;
}

int AvClockCb::OnPtm(long long t)
{
    if (t >= 0 && t < f->duration && f->owner)
        f->owner->OnPtm(t);
    return 0;
}

int nv_video_prepare(void *g, const char *url, int fmt, void *conf, unsigned long long *dur)
{
    NvGraph *graph = (NvGraph *)g;
    if (!try_lock(&video_lock)) {
        av_log("av video is in use, audio only\n");
        return NV_BUSY;
    }
    CFileAv *f = (CFileAv *)malloc(sizeof(CFileAv));
    if (!f) {
        unlock(&video_lock);
        return NV_NO_MEMORY;
    }
    memset(f, 0, sizeof(*f));
    new (f) CFileAv;
    new (&f->dcb) AvDemuxCb;
    new (&f->vcb) AvVideoCb;
    new (&f->acb) AvAudioCb;
    new (&f->ccb) AvClockCb;
    f->dcb.f = f;
    f->vcb.f = f;
    f->acb.f = f;
    f->ccb.f = f;
    f->refs = 1;
    f->locked = 1;
    pthread_mutex_init(f->mutex, 0);
    nv_demux_init(&f->demux);
    nv_holder_init(&f->video);
    nv_audio_init(&f->audio);
    int r = nv_avsync_create(&f->clock);
    if (r >= 0)
        r = f->Open((NvOwner *)((char *)graph + 4));
    if (r >= 0)
        r = nv_audio_set_conf(&f->audio, conf);
    if (r >= 0)
        r = f->Configure(url, fmt);
    if (r < 0) {
        av_log("av prepare %d failed %x, trying audio\n", fmt, r);
        f->Close();
        f->Release();
        return r;
    }
    graph->duration = f->duration == NV_MAX_TIME ? 0x7fffffffULL * 90 : f->duration;
    graph->width = f->vreq.width;
    graph->height = f->vreq.height;
    graph->aspect = f->vreq.aspect;
    graph->video = f;
    *dur = graph->duration;
    return 0;
}
