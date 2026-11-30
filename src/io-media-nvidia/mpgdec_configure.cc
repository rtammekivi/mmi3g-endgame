/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvMediaInfo {
    int width;
    int height;
    int format;
    int interlace;
    int x16;
};

struct NvNotify;
struct NvNotifyVt {
    void *v[4];
    int (*notify)(NvNotify *n, int id, int what);
};
struct NvNotify {
    NvNotifyVt *vt;
    int Notify(int id, int what) { return vt->notify(this, id, what); }
};

struct NvSink;
struct NvSinkVt {
    void *v[4];
    int (*info)(NvSink *s, NvMediaInfo *i, int n);
};
struct NvSink {
    NvSinkVt *vt;
    int Info(NvMediaInfo *i, int n) { return vt->info(this, i, n); }
};

struct NvMediaPriv {
    char *name;
    int x4;
    int x8;
    NvSink *sink;
    NvNotify *notify;
    int id;
};

struct NvMedia {
    char pad[0x97c];
    NvMediaPriv priv;
};

struct NvFmtSize {
    char pad[12];
    union {
        struct {
            unsigned short width;
            short pad14;
            unsigned short height;
        } video;
        int raw[2];
    } u;
};

struct NvFmtReq {
    char pad[8];
    int interlace;
    char pad12[0x43c - 12];
    NvFmtSize size;
    char pad450[0x454 - 0x43c - sizeof(NvFmtSize)];
    char fmt[4];
};

struct NvTimeReq {
    char pad[12];
    int a;
    int b;
    long long time;
};


static inline bool NV_FAILED(int r) { return r < 0; }

int media_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d3ba0");
int media_format(NvMedia *m, char *fmt) __asm__("FUN_080d34a0");

int mpgdec_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d4ce0");
int mpgdec_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_base_configure(m, r);
    if (!NV_FAILED(err) && __builtin_expect(p->sink != 0, 0)) {
        NvMediaInfo info;
        NvFmtSize *s = &r->size;
        info.width = s->u.video.width;
        info.height = s->u.video.height;
        info.format = media_format(m, r->fmt);
        switch (r->interlace) {
        case 0:
            info.interlace = 0;
            break;
        case 1:
            info.interlace = 1;
            break;
        default:
            info.interlace = 2;
            break;
        }
        err = m->priv.sink->Info(&info, sizeof(info));
    }
    return err;
}
