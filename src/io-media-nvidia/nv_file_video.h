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
    virtual void OnEnd();
    virtual void OnDemuxEnd();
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
void nv_film_give_way(void);
void nv_film_return(void);
extern volatile int nv_raw_video_open;
extern volatile int nv_film_leaving;
void nv_film_mark(void);
void nv_decoder_lock(void);
int nv_decoder_trylock(void);
void nv_decoder_unlock(void);
int nv_dvd_open(void);
void nv_dvd_give_way(void);
void nv_dvd_return(void);
void *nv_untimed_buf(const unsigned char *data, unsigned n);
