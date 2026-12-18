/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -fno-exceptions -fno-rtti */
extern "C" {
void *malloc(unsigned n);
void free(void *p);
void *memset(void *d, int c, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
void *memmove(void *d, const void *s, unsigned n);
void *realloc(void *p, unsigned n);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_destroy(void *m);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_init(void *c, const void *attr);
int pthread_cond_destroy(void *c);
int pthread_cond_wait(void *c, void *m);
int pthread_cond_broadcast(void *c);
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
int clock_gettime(int id, void *ts);
int shm_open(const char *name, int oflag, int mode);
void *mmap(void *addr, unsigned len, int prot, int flags, int fd, long off);
int munmap(void *addr, unsigned len);
unsigned delay(unsigned ms);
int sprintf(char *s, const char *fmt, ...);
int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);
int atoi(const char *s);
void iom_dbg_line(const char *line, int len);
int nv_video_prepare(void *graph, const char *url, int fmt, unsigned long long *dur);
void aa_lat_reset(void);
void aa_lat_push(unsigned k, unsigned len);
}

inline void *operator new(unsigned, void *p) { return p; }

struct NvClock {
    virtual int AddRef();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual long long Time();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int Stop();
    virtual int Start(long long t, long long preroll);
    virtual int SetRate(float rate);
    virtual int GetRate(float *rate);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int Attach(void *cb);
    virtual int Detach(void *cb);
};

struct NvOwner {
    virtual void d1();
    virtual void d0();
    virtual void OnPtm(long long t);
    virtual void OnError(int err);
    virtual void Stop();
    virtual void OnEnd();
    virtual void Nop();
};

struct NvDemux {
    int cb;
    int type;
    void *dev;
};

struct NvHolder {
    void *cb;
    void *clock;
    int c;
    int type;
    void *obj;
    int mode[2];
};

struct NvVReq {
    char pad0[0x428];
    unsigned char profile;
    char pad429[0x43c - 0x429];
    signed char level;
    char pad43d[3];
    int fourcc;
    int x444;
    int width;
    int height;
    float aspect;
    float rate;
    char pad458[0x468 - 0x458];
};

struct NvInfo {
    long long duration;
    int seekable;
    int x12;
};

struct NvGraph {
    char pad0[24];
    void *video;
    char pad28[64 - 28];
    unsigned long long duration;
    int width;
    int height;
    float aspect;
};

int nv_avsync_create(NvClock **c) __asm__("FUN_08179f40");
void nv_demux_init(NvDemux *d) __asm__("FUN_08105880");
void nv_demux_free(NvDemux *d) __asm__("FUN_081058e0");
int nv_demux_attach(NvDemux *d, void *cb) __asm__("FUN_08105920");
int nv_demux_detach(NvDemux *d) __asm__("FUN_08105940");
int nv_demux_open(NvDemux *d, const char *url, int type) __asm__("FUN_08105980");
int nv_demux_info(NvDemux *d, NvInfo *i) __asm__("FUN_081059e0");
int nv_demux_start(NvDemux *d) __asm__("FUN_08105a20");
int nv_demux_stop(NvDemux *d) __asm__("FUN_08105aa0");
int nv_demux_kick(NvDemux *d) __asm__("FUN_08105b20");
int nv_demux_vinfo(NvDemux *d, NvVReq *r) __asm__("FUN_08105be0");
int nv_demux_ainfo(NvDemux *d, void *conf) __asm__("FUN_08105c20");
void nv_vreq_init(NvVReq *r) __asm__("FUN_080de5a0");
void nv_holder_init(NvHolder *h) __asm__("FUN_080de7a0");
void nv_holder_free(NvHolder *h) __asm__("FUN_080de800");
int nv_holder_set(NvHolder *h, void *cb, void *clock) __asm__("FUN_080de840");
int nv_holder_close(NvHolder *h) __asm__("FUN_080de880");
int nv_holder_eos(NvHolder *h) __asm__("FUN_080de940");
int nv_holder_push(NvHolder *h, void *buf) __asm__("FUN_080de980");
int nv_holder_configure(NvHolder *h, NvVReq *r) __asm__("FUN_080dea00");

struct VidBuf {
    virtual int AddRef();
    virtual int Release();
    unsigned char *data;
    unsigned size;
    unsigned char *pos;
    unsigned len;
    unsigned tlo;
    int thi;
    int t2[2];
    int x36;
    void *ref;
    int x44;
    void *owner;
    int refs;
    VidBuf *next;
    int mutex[2];
};

int VidBuf::AddRef()
{
    pthread_mutex_lock(mutex);
    int n = ++refs;
    pthread_mutex_unlock(mutex);
    return n;
}

int VidBuf::Release()
{
    pthread_mutex_lock(mutex);
    int n = --refs;
    pthread_mutex_unlock(mutex);
    if (n == 0) {
        pthread_mutex_destroy(mutex);
        free(this);
    }
    return n;
}

struct CFileVideo;

struct VidDemuxCb {
    virtual void d1();
    virtual void d0();
    virtual int Put(void *buf);
    virtual int PutDirect(void *buf);
    virtual int Started();
    virtual int Closed();
    virtual int Error(int err);
    CFileVideo *v;
};

struct VidMediaCb {
    virtual void d1();
    virtual void d0();
    virtual int Need();
    virtual int Error(int err);
    virtual int Eos();
    virtual int Extra();
    CFileVideo *v;
};

struct VidClockCb {
    virtual void d1();
    virtual void d0();
    virtual int c0();
    virtual int OnPtm(long long t);
    CFileVideo *v;
};

struct AvClock {
    volatile unsigned seq;
    int current;
    int last_video_pts;
    unsigned dropped;
    unsigned ms;
    unsigned updates;
    unsigned in_buf;
};

struct CFileVideo {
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

    int Configure(const char *url, int fmt, NvVReq *r);
    void Log(const char *fmt, int a = 0, int b = 0, int c = 0, int d = 0, int e = 0, int f = 0, int g = 0, int h = 0,
             int i = 0, int j = 0, int k = 0, int l = 0, int m = 0, int n = 0, int o = 0);
    long long Now();
    long long AvNow();
    long long HostNow();
    long long DspNow();
    long long PtmNow();
    long long Stamp(int *drop);
    void WantIdr();
    int Grow(unsigned n);
    void Emit(unsigned n);
    void Classify();
    void Feed(const unsigned char *p, unsigned n);
    void End();
    int Flush();
    void Drop();

    int refs;
    int running;
    int opened;
    float speed;
    float scale;
    unsigned puts;
    unsigned full;
    unsigned late;
    NvOwner *owner;
    NvClock *clock;
    NvDemux demux;
    NvHolder holder;
    VidDemuxCb dcb;
    VidMediaCb mcb;
    VidClockCb ccb;
    unsigned char *au;
    unsigned au_len;
    unsigned au_cap;
    unsigned zeros;
    unsigned nal_pos;
    unsigned nal_hdr;
    int pend;
    int vcl;
    int skip;
    int au_has_ts;
    long long au_ts;
    VidBuf *head;
    VidBuf *tail;
    unsigned aus;
    unsigned synth;
    int rate100;
    int scale_pm;
    int lat;
    int anchored;
    long long anchor;
    long long ts0;
    unsigned reanchors;
    unsigned pulls;
    unsigned skips;
    unsigned skipped;
    unsigned clock_bad;
    int skipping;
    int au_idr;
    long long last_pts;
    long long last_ts;
    long long ptm;
    long long ptm_ms;
    long long stat_ms;
    unsigned stat_aus;
    unsigned pushed;
    unsigned lates;
    int cfg_clock;
    int cfg_drop;
    int cfg_skip;
    int cfg_gap;
    int cfg_pull;
    int play_anchored;
    const AvClock *av;
    int cfg_queue;
    int cfg_buf;
    int cfg_nots;
    int cfg_aud;
    int cfg_latemax;
    int cfg_leadmax;
    int over;
    unsigned buf_waits;
    unsigned throttled;
    unsigned av_bad;
    int cfg_skipmax;
    long long skip_ms;
    long long t0_ms;
    int stopping;
    int raw;
    unsigned lat_k;
    unsigned put_ms;
    unsigned stat_full;
    int drain_lock[2];
    int drain_cond[2];
    unsigned need_gen;
};

struct NvTimespec {
    long sec;
    long nsec;
};

static const unsigned char aa_ts_uuid[16] = { 'A', 'A', 'D', 't', 's', 'M', 'M', 'I', '3', 'G', 'h', '2', '6', '4', '!', '!' };

static long long mono_ms()
{
    NvTimespec ts;
    clock_gettime(2, &ts);
    return (long long)ts.sec * 1000 + ts.nsec / 1000000;
}

static int read_tune(const char *path, int lo, int hi, int def)
{
    int fd = open(path, 0);
    if (fd < 0)
        return def;
    char b[16];
    int n = read(fd, b, sizeof(b) - 1);
    close(fd);
    if (n <= 0)
        return def;
    b[n] = 0;
    n = atoi(b);
    return n >= lo && n <= hi ? n : def;
}

long long CFileVideo::HostNow()
{
    if (!running)
        return 0;
    return (mono_ms() - t0_ms) * 90 * scale_pm / 1000;
}

long long CFileVideo::DspNow()
{
    return running ? clock->Time() : 0;
}

long long CFileVideo::PtmNow()
{
    if (!running || !ptm_ms)
        return HostNow();
    long long d = mono_ms() - ptm_ms;
    return ptm + (d > 200 ? 200 : d) * 90;
}

long long CFileVideo::AvNow()
{
    if (!av) {
        int fd = shm_open("/aa_avclock", 0, 0);
        if (fd < 0)
            return -1;
        void *p = mmap(0, sizeof(AvClock), 0x100, 1, fd, 0);
        close(fd);
        if (p == (void *)-1)
            return -1;
        av = (const AvClock *)p;
    }
    unsigned seq;
    int cur;
    unsigned at;
    int tries = 0;
    do {
        seq = av->seq;
        cur = av->current;
        at = av->ms;
    } while ((seq & 1 || seq != av->seq) && ++tries < 10);
    long long age = (long long)(unsigned)((unsigned)mono_ms() - at);
    if (age > 500)
        return -1;
    return cur + (age > 50 ? 50 : age) * 90;
}

long long CFileVideo::Now()
{
    if (!running)
        return 0;
    if (cfg_clock == 2)
        return PtmNow();
    if (cfg_clock == 3) {
        long long a = AvNow();
        if (a >= 0)
            return a;
        if (av_bad++ == 0)
            Log("vid no AVSync time from aad, using the media clock\n");
    }
    long long h = HostNow();
    if (cfg_clock == 0)
        return h;
    long long c = DspNow();
    if (c >= 0 && c <= h + 900000)
        return c;
    if (clock_bad++ == 0)
        Log("vid DSP clock %d vs host %d, using the host\n", (int)c, (int)h);
    return h;
}

long long CFileVideo::Stamp(int *drop)
{
    long long now = Now();
    long long pts;
    long long ms = mono_ms();
    if (!au_has_ts) {
        pts = (long long)synth++ * 9000000 / rate100;
    } else {
        pts = anchor + (au_ts - ts0) * 9 / 100;
        int gap = anchored && cfg_gap && au_ts - last_ts > cfg_gap * 1000LL;
        last_ts = au_ts;
        long long ahead = pts - now - lat;
        if (running && cfg_leadmax && ahead > cfg_leadmax * 90LL)
            over++;
        else
            over = 0;
        if (skipping && !au_idr && ms - skip_ms < cfg_skipmax) {
            *drop = 1;
            skipped++;
            WantIdr();
        } else if (!anchored || gap || skipping || pts > now + 90000 || (running && !play_anchored && ahead > 1800) ||
                   (running && cfg_latemax && ahead < -cfg_latemax * 90LL) || over >= 5) {
            over = 0;
            if (reanchors++ < 20 || skipping)
                Log("vid anchor au %u at %d (was %d) now %d gap %d skipped %u\n", aus, (int)(now + lat),
                    anchored ? (int)pts : -1, (int)now, gap, skipped);
            skipping = 0;
            if (running)
                play_anchored = 1;
            anchor = now + lat;
            ts0 = au_ts;
            anchored = 1;
            pts = anchor;
        } else if (running && cfg_drop && !au_idr && ahead > cfg_skip * 90LL) {
            if (skips++ < 50)
                Log("vid au %u leads by %d ms, skipping to an IDR\n", aus, (int)((pts - now) / 90));
            skipping = 1;
            skip_ms = ms;
            WantIdr();
            *drop = 1;
            skipped++;
        } else if (running && cfg_pull && ahead > 1800) {
            long long d = ahead / 2 < 900 ? ahead : ahead / 2;
            if (pulls++ == 0)
                Log("vid au %u leads by %d ms, pulling in\n", aus, (int)((pts - now) / 90));
            anchor -= d;
            pts -= d;
        } else if (running && pts < now) {
            lates++;
        }
        if (!*drop && pts <= last_pts)
            pts = last_pts + 90;
    }
    if (!*drop)
        last_pts = pts;
    if (running && ms - stat_ms >= 1000) {
        Log("vid stat now %d dsp %d av %d inbuf %d pts %d in %u/s out %u skip %u drop %u anchor %u latein %u "
            "thr %u bufw %u put %u ms full %u\n",
            (int)now, (int)DspNow(), (int)AvNow(), av ? (int)av->in_buf : -1, (int)last_pts, aus - stat_aus, pushed,
            skips, skipped, reanchors, lates, throttled, buf_waits, put_ms, full - stat_full);
        put_ms = 0;
        stat_full = full;
        stat_ms = ms;
        stat_aus = aus;
        pushed = 0;
    }
    return pts;
}

void CFileVideo::WantIdr()
{
    int fd = open("/fs/tmpfs/aa_want_idr", 0x301, 0666);
    if (fd >= 0)
        close(fd);
}

int CFileVideo::Grow(unsigned n)
{
    if (n <= au_cap)
        return 0;
    unsigned c = au_cap ? au_cap : 0x10000;
    while (c < n)
        c *= 2;
    unsigned char *p = (unsigned char *)realloc(au, c);
    if (!p)
        return -1;
    au = p;
    au_cap = c;
    return 0;
}

void CFileVideo::Emit(unsigned n)
{
    if (n == 0)
        return;
    unsigned tail_n = cfg_aud && raw ? 5 : 0;
    VidBuf *b = (VidBuf *)malloc(sizeof(VidBuf) + n + tail_n);
    if (b) {
        memset(b, 0, sizeof(VidBuf));
        new (b) VidBuf;
        pthread_mutex_init(b->mutex, 0);
        b->refs = 1;
        b->data = (unsigned char *)(b + 1);
        b->pos = b->data;
        b->size = n + tail_n;
        b->len = n + tail_n;
        memcpy(b->data, au, n);
        if (tail_n)
            memcpy(b->data + n, "\0\0\1\x09\xf0", 5);
        int drop = 0;
        long long pts = Stamp(&drop);
        if (drop) {
            b->Release();
        } else {
            b->tlo = cfg_nots && au_has_ts ? 0 : (unsigned)pts;
            b->thi = cfg_nots && au_has_ts ? (int)0x80000000 : (int)(pts >> 32);
            if (aus < 3)
                Log("vid au %u len %u pts %d aa %d idr %d\n", aus, n, (int)pts, au_has_ts, au_idr);
            if (tail)
                tail->next = b;
            else
                head = b;
            tail = b;
            pushed++;
        }
        aus++;
    }
    au_len -= n;
    memmove(au, au + n, au_len);
    vcl = 0;
    au_has_ts = 0;
    au_idr = 0;
}

void CFileVideo::Classify()
{
    unsigned char *h = au + nal_hdr;
    unsigned have = au_len - nal_hdr;
    int t = h[0] & 0x1f;
    pend = 0;
    if (t == 12) {
        if (vcl) {
            Emit(nal_pos);
            au_len = 0;
        } else {
            au_len = nal_pos;
        }
        skip = 1;
        zeros = 0;
        return;
    }
    int starts = (t >= 6 && t <= 9) || ((t == 1 || t == 5) && have > 1 && (h[1] & 0x80));
    if (starts && vcl) {
        Emit(nal_pos);
        nal_hdr -= nal_pos;
        nal_pos = 0;
        h = au + nal_hdr;
    }
    if (t == 1 || t == 5)
        vcl = 1;
    if (t == 5)
        au_idr = 1;
    if (t == 6 && have >= 27 && h[1] == 5 && h[2] == 24) {
        int i;
        for (i = 0; i < 16 && h[3 + i] == aa_ts_uuid[i]; i++)
            ;
        if (i == 16) {
            long long v = 0;
            for (i = 0; i < 8; i++)
                v = (v << 7) | (h[19 + i] & 0x7f);
            au_ts = v;
            au_has_ts = 1;
        }
    }
}

void CFileVideo::Feed(const unsigned char *p, unsigned n)
{
    for (unsigned i = 0; i < n; i++) {
        unsigned char c = p[i];
        if (skip) {
            if (c == 0) {
                zeros++;
                continue;
            }
            if (c == 1 && zeros >= 2) {
                if (Grow(au_len + 3) < 0)
                    return;
                au[au_len++] = 0;
                au[au_len++] = 0;
                au[au_len++] = 1;
                nal_pos = au_len - 3;
                nal_hdr = au_len;
                pend = 1;
                skip = 0;
            }
            zeros = 0;
            continue;
        }
        if (au_len >= 0x200000) {
            Emit(au_len);
            pend = 0;
        }
        if (Grow(au_len + 1) < 0)
            return;
        au[au_len++] = c;
        if (c == 0) {
            zeros++;
            continue;
        }
        if (c == 1 && zeros >= 2) {
            if (pend)
                Classify();
            if (!skip) {
                nal_pos = au_len - 1 - (zeros > 3 ? 3 : zeros);
                nal_hdr = au_len;
                pend = 1;
            }
            zeros = 0;
            continue;
        }
        zeros = 0;
        if (pend) {
            int t = au[nal_hdr] & 0x1f;
            unsigned need = t == 6 ? 27 : (t == 1 || t == 5) ? 2 : 1;
            if (au_len - nal_hdr >= need)
                Classify();
        }
    }
}

void CFileVideo::End()
{
    if (pend && au_len > nal_hdr)
        Classify();
    if (vcl)
        Emit(au_len);
    au_len = 0;
    pend = 0;
}

int CFileVideo::Flush()
{
    while (head) {
        if (raw && cfg_buf && running && AvNow() >= 0) {
            int waited = 0;
            while (!stopping && waited < 2000 && av->in_buf > (unsigned)cfg_buf) {
                delay(5);
                waited += 5;
            }
            if (waited)
                buf_waits++;
        }
        if (raw && cfg_queue && running && AvNow() >= 0 && av->last_video_pts) {
            long long pts = ((long long)head->thi << 32) | head->tlo;
            int waited = 0;
            while (!stopping && waited < 500 && pts - av->last_video_pts > cfg_queue * 90LL) {
                delay(5);
                waited += 5;
            }
            if (waited)
                throttled++;
        }
        unsigned len = head->len;
        int r = nv_holder_push(&holder, head);
        if (r == (int)0x80000012)
            return r;
        if (r < 0)
            Log("vid push au failed %x\n", r);
        else if (raw)
            aa_lat_push(lat_k++, len);
        VidBuf *b = head;
        head = b->next;
        if (!head)
            tail = 0;
        b->Release();
    }
    return 0;
}

void CFileVideo::Drop()
{
    while (head) {
        VidBuf *b = head;
        head = b->next;
        b->Release();
    }
    tail = 0;
    au_len = 0;
    pend = 0;
    skip = 0;
    vcl = 0;
    zeros = 0;
}

void CFileVideo::Log(const char *fmt, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k,
                     int l, int m, int n, int o)
{
    char buf[256];
    iom_dbg_line(buf, sprintf(buf, fmt, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o));
}

int CFileVideo::AddRef()
{
    return ++refs;
}

int CFileVideo::Release()
{
    int n = --refs;
    if (n == 0) {
        Drop();
        free(au);
        nv_holder_free(&holder);
        nv_demux_free(&demux);
        if (clock)
            clock->Release();
        if (av)
            munmap((void *)av, sizeof(AvClock));
        pthread_cond_destroy(drain_cond);
        pthread_mutex_destroy(drain_lock);
        free(this);
    }
    return n;
}

void CFileVideo::d1()
{
}

void CFileVideo::d0()
{
}

int CFileVideo::Open(NvOwner *o)
{
    int r = clock->Attach(&ccb);
    if (r < 0)
        return r;
    r = nv_demux_attach(&demux, &dcb);
    if (r < 0) {
        clock->Detach(&ccb);
        return r;
    }
    nv_holder_set(&holder, &mcb, clock);
    owner = o;
    opened = 1;
    running = 0;
    return 0;
}

int CFileVideo::Close()
{
    if (!opened)
        return 0;
    PlayStop();
    nv_demux_detach(&demux);
    nv_holder_close(&holder);
    clock->Detach(&ccb);
    opened = 0;
    owner = 0;
    Drop();
    Log("vid close puts %u aus %u full %u late %u anchors %u pulls %u skips %u dropped %u\n", puts, aus, full, late,
        reanchors, pulls, skips, skipped);
    return 0;
}

int CFileVideo::s6()
{
    return 0x8000000c;
}

int CFileVideo::s7()
{
    return 0x8000000c;
}

int CFileVideo::s8()
{
    return 0x8000000c;
}

int CFileVideo::s9()
{
    return 0x8000000c;
}

int CFileVideo::s12()
{
    return 0x8000000c;
}

int CFileVideo::s13()
{
    return 0x8000000c;
}

int CFileVideo::Configure(const char *url, int fmt, NvVReq *r)
{
    int ret = nv_demux_open(&demux, url, fmt);
    if (ret < 0) {
        Log("vid demux open %d failed %x\n", fmt, ret);
        return ret;
    }
    nv_vreq_init(r);
    ret = nv_demux_vinfo(&demux, r);
    if (ret != 0) {
        Log("vid no video track (%d, %x)\n", fmt, ret);
        return ret < 0 ? ret : 0x80000018;
    }
    if (fmt != 38) {
        char conf[256];
        memset(conf, 0, sizeof(conf));
        if (nv_demux_ainfo(&demux, conf) == 0) {
            Log("vid has audio, leave it to the audio player\n");
            return 1;
        }
    }
    Log("vid %.4s %dx%d profile %d level %d rate %d\n", (int)&r->fourcc, r->width, r->height, r->profile, r->level,
        (int)(r->rate * 100));
    if (fmt != 38 && r->width > 720) {
        Log("vid wider than 720 only as a cropped .264 stream\n");
        return 0x8000000a;
    }
    ret = nv_holder_configure(&holder, r);
    if (ret < 0) {
        Log("vid decoder configure failed %x\n", ret);
        return ret;
    }
    lat_k = 0;
    aa_lat_reset();
    scale_pm = read_tune("/fs/tmpfs/aa_vrate", 500, 4000, 1000);
    scale = scale_pm / 1000.0f;
    lat = read_tune("/fs/tmpfs/aa_vlat", -5000, 2000, 50) * 90;
    cfg_clock = read_tune("/fs/tmpfs/aa_vclock", 0, 3, 3);
    cfg_drop = read_tune("/fs/tmpfs/aa_vdrop", 0, 1, 0);
    cfg_skip = read_tune("/fs/tmpfs/aa_vskip", 50, 5000, 300);
    cfg_gap = read_tune("/fs/tmpfs/aa_vgap", 0, 5000, 200);
    cfg_skipmax = read_tune("/fs/tmpfs/aa_vskipmax", 100, 30000, 2000);
    cfg_leadmax = read_tune("/fs/tmpfs/aa_vleadmax", 0, 10000, 60);
    cfg_latemax = read_tune("/fs/tmpfs/aa_vlatemax", 0, 10000, 1000);
    cfg_nots = read_tune("/fs/tmpfs/aa_vnots", 0, 1, 0);
    cfg_aud = read_tune("/fs/tmpfs/aa_vaud", 0, 1, 0);
    cfg_buf = read_tune("/fs/tmpfs/aa_vbuf", 0, 1000000, 0);
    cfg_queue = read_tune("/fs/tmpfs/aa_vqueue", 0, 5000, 0);
    cfg_pull = read_tune("/fs/tmpfs/aa_vpull", 0, 1, 1);
    rate100 = (int)(r->rate * 100);
    if (rate100 < 100 || rate100 > 12000)
        rate100 = 3000;
    raw = fmt == 38;
    speed = 0.0f;
    clock->SetRate(0.0f);
    Log("vid configured, clock scale %d/1000 latency %d ms rate %d\n", scale_pm, lat / 90, rate100);
    Log("vid vclock %d vdrop %d vskip %d vskipmax %d vgap %d vpull %d vqueue %d vbuf %d vnots %d vaud %d\n", cfg_clock,
        cfg_drop, cfg_skip, cfg_skipmax, cfg_gap, cfg_pull, cfg_queue, cfg_buf, cfg_nots, cfg_aud);
    return 0;
}

int CFileVideo::PlayStart()
{
    PlayStop();
    stopping = 0;
    play_anchored = 0;
    t0_ms = mono_ms();
    clock->Start(0, 9000);
    int r = nv_demux_start(&demux);
    if (r < 0) {
        Log("vid demux start failed %x\n", r);
        return r;
    }
    running = 1;
    Log("vid play\n");
    return 0;
}

int CFileVideo::PlayStop()
{
    if (!running)
        return 0;
    pthread_mutex_lock(drain_lock);
    stopping = 1;
    pthread_cond_broadcast(drain_cond);
    pthread_mutex_unlock(drain_lock);
    clock->Stop();
    nv_demux_stop(&demux);
    running = 0;
    return 0;
}

int CFileVideo::SetSpeed(float s)
{
    if (s != 0.0f && s != 1.0f)
        return 1;
    speed = s;
    clock->SetRate(s * scale);
    return 0;
}

int CFileVideo::SetPosition(long long t)
{
    return t == 0 ? 0 : 1;
}

void VidDemuxCb::d1()
{
}

void VidDemuxCb::d0()
{
}

int VidDemuxCb::Put(void *buf)
{
    if (!v->raw) {
        int r = nv_holder_push(&v->holder, buf);
        if (r == (int)0x80000012)
            v->full++;
        else if (v->puts++ == 0)
            v->Log("vid first data %x\n", r);
        return r;
    }
    unsigned t = (unsigned)mono_ms();
    if (v->Flush() == (int)0x80000012) {
        v->full++;
        return 0x80000012;
    }
    VidBuf *b = (VidBuf *)buf;
    v->Feed(b->pos, b->len);
    v->Flush();
    t = (unsigned)mono_ms() - t;
    if (t > v->put_ms)
        v->put_ms = t;
    if (v->puts++ == 0)
        v->Log("vid first data %u\n", b->len);
    return 0;
}

int VidDemuxCb::PutDirect(void *buf)
{
    return 0;
}

int VidDemuxCb::Started()
{
    return 0;
}

int VidDemuxCb::Closed()
{
    v->Log("vid end of input after %u\n", v->puts);
    if (v->raw)
        v->End();
    long long end = mono_ms() + 10000;
    for (;;) {
        pthread_mutex_lock(v->drain_lock);
        unsigned gen = v->need_gen;
        int stop = v->stopping;
        pthread_mutex_unlock(v->drain_lock);
        if (stop || v->Flush() != (int)0x80000012)
            break;
        pthread_mutex_lock(v->drain_lock);
        while (!v->stopping && v->need_gen == gen) {
            long long rem = end - mono_ms();
            if (rem <= 0)
                break;
            unsigned long long ns = (unsigned long long)rem * 1000000ULL;
            TimerTimeout(2, 0x4000, 0, &ns, 0);
            if (pthread_cond_wait(v->drain_cond, v->drain_lock) == 260)
                break;
        }
        int done = v->stopping || mono_ms() >= end;
        pthread_mutex_unlock(v->drain_lock);
        if (done)
            break;
    }
    nv_holder_eos(&v->holder);
    return 0;
}

int VidDemuxCb::Error(int err)
{
    v->Log("vid demux error %x\n", err);
    if (v->owner)
        v->owner->OnError(err);
    return 0;
}

void VidMediaCb::d1()
{
}

void VidMediaCb::d0()
{
}

int VidMediaCb::Need()
{
    pthread_mutex_lock(v->drain_lock);
    v->need_gen++;
    pthread_cond_broadcast(v->drain_cond);
    pthread_mutex_unlock(v->drain_lock);
    return nv_demux_kick(&v->demux);
}

int VidMediaCb::Error(int err)
{
    if (err == (int)0x8000001f) {
        if (v->late++ % 100 == 0)
            v->Log("vid late %u\n", v->late);
        return 0;
    }
    v->Log("vid decoder error %x\n", err);
    if (v->owner)
        v->owner->OnError(err);
    return 0;
}

int VidMediaCb::Eos()
{
    v->Log("vid decoder end\n");
    if (v->owner)
        v->owner->OnEnd();
    return 0;
}

int VidMediaCb::Extra()
{
    return 0;
}

void VidClockCb::d1()
{
}

void VidClockCb::d0()
{
}

int VidClockCb::c0()
{
    return 0;
}

int VidClockCb::OnPtm(long long t)
{
    v->ptm = t;
    v->ptm_ms = mono_ms();
    if (v->owner)
        v->owner->OnPtm(t);
    return 0;
}

int nv_video_prepare(void *g, const char *url, int fmt, unsigned long long *dur)
{
    NvGraph *graph = (NvGraph *)g;
    CFileVideo *v = (CFileVideo *)malloc(sizeof(CFileVideo));
    if (!v)
        return 0x80000010;
    memset(v, 0, sizeof(*v));
    new (v) CFileVideo;
    new (&v->dcb) VidDemuxCb;
    new (&v->mcb) VidMediaCb;
    new (&v->ccb) VidClockCb;
    v->dcb.v = v;
    v->mcb.v = v;
    v->ccb.v = v;
    v->refs = 1;
    v->scale = 1.0f;
    pthread_mutex_init(v->drain_lock, 0);
    pthread_cond_init(v->drain_cond, 0);
    nv_demux_init(&v->demux);
    nv_holder_init(&v->holder);
    int r = nv_avsync_create(&v->clock);
    if (r >= 0)
        r = v->Open((NvOwner *)((char *)graph + 4));
    if (r < 0) {
        v->Log("vid open failed %x\n", r);
        v->Release();
        return r;
    }
    NvVReq *req = (NvVReq *)malloc(sizeof(NvVReq));
    r = req ? v->Configure(url, fmt, req) : 0x80000010;
    if (r != 0) {
        free(req);
        v->Close();
        v->Release();
        return r;
    }
    NvInfo info;
    if (nv_demux_info(&v->demux, &info) < 0 || !info.seekable || !info.duration)
        info.duration = 0x7fffffffULL * 90;
    graph->duration = info.duration;
    graph->width = req->width;
    graph->height = req->height;
    graph->aspect = req->aspect > 0.0f ? req->aspect : (float)req->width / req->height;
    graph->video = v;
    *dur = info.duration;
    free(req);
    return 0;
}
